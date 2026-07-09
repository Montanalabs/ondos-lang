/* eidos_lsp.c — a minimal Language Server for Eidos.
 *
 * Speaks LSP (JSON-RPC 2.0 over stdio, Content-Length framed). It is deliberately
 * thin: it owns no analysis of its own — it shells out to the native `check`
 * wrapper (checker3 compiled by eidosc) for every open/changed document and turns
 * the verdict into editor diagnostics. Because it only *surfaces* the checker's
 * verdict, it cannot affect the soundness guarantee.
 *
 * Verdicts parsed (see native-codegen/check):
 *   SAFE                         -> no diagnostics
 *   UNSAFE                       -> one whole-file Error (no position yet)
 *   ILL-FORMED: [line N: ]msg    -> Error at line N (or file scope)
 *   PARSE ERROR: [line N: ]msg   -> Error at line N (or file scope)
 *   (anything else / empty)      -> a checker-error Warning at file scope
 *
 * Build:  cc -O2 -o eidos-lsp eidos_lsp.c
 * The server locates the `check` wrapper next to its own binary (argv[0] dir),
 * overridable with $EIDOS_CHECK.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <libgen.h>
#include <ctype.h>

/* ------------------------------------------------------------------ buffers */
typedef struct { char *p; size_t n, cap; } Buf;
static void buf_init(Buf *b){ b->cap=256; b->n=0; b->p=malloc(b->cap); b->p[0]=0; }
static void buf_reserve(Buf *b, size_t extra){
  if (b->n+extra+1 > b->cap){ while(b->n+extra+1>b->cap) b->cap*=2; b->p=realloc(b->p,b->cap); }
}
static void buf_putc(Buf *b, char c){ buf_reserve(b,1); b->p[b->n++]=c; b->p[b->n]=0; }
static void buf_puts(Buf *b, const char *s){ size_t k=strlen(s); buf_reserve(b,k); memcpy(b->p+b->n,s,k); b->n+=k; b->p[b->n]=0; }
/* append `s` as a JSON string BODY (no surrounding quotes), escaped. */
static void buf_json_str(Buf *b, const char *s){
  for (const unsigned char *p=(const unsigned char*)s; *p; p++){
    switch(*p){
      case '"':  buf_puts(b,"\\\""); break;
      case '\\': buf_puts(b,"\\\\"); break;
      case '\n': buf_puts(b,"\\n");  break;
      case '\r': buf_puts(b,"\\r");  break;
      case '\t': buf_puts(b,"\\t");  break;
      default:
        if (*p < 0x20){ char t[8]; snprintf(t,sizeof t,"\\u%04x",*p); buf_puts(b,t); }
        else buf_putc(b,(char)*p);
    }
  }
}

/* --------------------------------------------------------- tiny JSON reader */
/* These are intentionally minimal: LSP messages are shallow and we only need a
 * handful of fields. Scanning respects string/escape state so a key never
 * matches inside a string value (e.g. Eidos source that literally contains
 * `"text":`). */

/* Skip a JSON string starting at *pp (which points AT the opening quote).
 * Advances *pp to just past the closing quote. */
static void skip_string(const char **pp){
  const char *p=*pp+1;
  while(*p){ if(*p=='\\'&&p[1]){ p+=2; continue; } if(*p=='"'){ p++; break; } p++; }
  *pp=p;
}

/* Find the value position for top-level-ish key "key". Returns pointer to the
 * first char of the value (after the colon + whitespace), or NULL. Scans the
 * whole buffer respecting strings, so it finds `"key"` only as an actual key. */
static const char *find_key(const char *json, const char *key){
  size_t klen=strlen(key);
  const char *p=json;
  while(*p){
    if(*p=='"'){
      const char *q=p; skip_string(&q);
      /* is this the key we want, immediately followed by ':' ? */
      if((size_t)(q-p)==klen+2 && strncmp(p+1,key,klen)==0){
        const char *r=q; while(*r==' '||*r=='\t'||*r=='\n'||*r=='\r') r++;
        if(*r==':'){ r++; while(*r==' '||*r=='\t'||*r=='\n'||*r=='\r') r++; return r; }
      }
      p=q; continue;
    }
    p++;
  }
  return NULL;
}

/* If `val` points at a JSON string, unescape it into a fresh malloc'd C string. */
static char *parse_string(const char *val){
  if(!val || *val!='"') return NULL;
  Buf b; buf_init(&b);
  const char *p=val+1;
  while(*p){
    if(*p=='\\'){
      p++;
      switch(*p){
        case 'n': buf_putc(&b,'\n'); break;
        case 't': buf_putc(&b,'\t'); break;
        case 'r': buf_putc(&b,'\r'); break;
        case 'b': buf_putc(&b,'\b'); break;
        case 'f': buf_putc(&b,'\f'); break;
        case '/': buf_putc(&b,'/');  break;
        case '"': buf_putc(&b,'"');  break;
        case '\\':buf_putc(&b,'\\'); break;
        case 'u': {
          if(strlen(p)>=5){
            char h[5]={p[1],p[2],p[3],p[4],0}; unsigned cp=(unsigned)strtol(h,0,16);
            /* minimal UTF-8 encode (BMP only) */
            if(cp<0x80) buf_putc(&b,(char)cp);
            else if(cp<0x800){ buf_putc(&b,(char)(0xC0|(cp>>6))); buf_putc(&b,(char)(0x80|(cp&0x3F))); }
            else { buf_putc(&b,(char)(0xE0|(cp>>12))); buf_putc(&b,(char)(0x80|((cp>>6)&0x3F))); buf_putc(&b,(char)(0x80|(cp&0x3F))); }
            p+=4;
          }
          break;
        }
        default: buf_putc(&b,*p);
      }
      if(*p) p++;
    } else if(*p=='"'){ break; }
    else buf_putc(&b,*p++);
  }
  return b.p;
}

/* The `id` of a request: could be a number or a string. Return the raw token
 * (e.g. "7" or "\"abc\"") as a fresh string for echoing back verbatim. */
static char *parse_id_raw(const char *val){
  if(!val) return NULL;
  Buf b; buf_init(&b);
  if(*val=='"'){ const char *q=val; skip_string(&q); for(const char *r=val;r<q;r++) buf_putc(&b,*r); }
  else { const char *r=val; while(*r&&(isdigit((unsigned char)*r)||*r=='-')) buf_putc(&b,*r++); }
  return b.p;
}

/* ------------------------------------------------------------ transport out */
static void send_raw(const char *json){
  printf("Content-Length: %zu\r\n\r\n%s", strlen(json), json);
  fflush(stdout);
}

/* ------------------------------------------------------------------ uri -> path */
static char *uri_to_path(const char *uri){
  const char *p=uri;
  if(strncmp(p,"file://",7)==0) p+=7;
  Buf b; buf_init(&b);
  while(*p){
    if(*p=='%'&&isxdigit((unsigned char)p[1])&&isxdigit((unsigned char)p[2])){
      char h[3]={p[1],p[2],0}; buf_putc(&b,(char)strtol(h,0,16)); p+=3;
    } else buf_putc(&b,*p++);
  }
  return b.p;
}

/* ------------------------------------------------------------- document store */
#define MAXDOCS 256
static struct { char *uri; char *text; char *facts; } docs[MAXDOCS];
static int ndocs=0;
static int doc_index(const char *uri){ for(int i=0;i<ndocs;i++) if(strcmp(docs[i].uri,uri)==0) return i; return -1; }
static void doc_set(const char *uri, char *text){
  int i=doc_index(uri);
  if(i>=0){ free(docs[i].text); docs[i].text=text; return; }
  if(ndocs<MAXDOCS){ docs[ndocs].uri=strdup(uri); docs[ndocs].text=text; docs[ndocs].facts=0; ndocs++; }
  else free(text);
}
static void doc_set_facts(const char *uri, char *facts){
  int i=doc_index(uri); if(i<0){ free(facts); return; } free(docs[i].facts); docs[i].facts=facts;
}
static const char *doc_text(const char *uri){ int i=doc_index(uri); return i<0?0:docs[i].text; }
static const char *doc_facts(const char *uri){ int i=doc_index(uri); return i<0?0:docs[i].facts; }
static void doc_del(const char *uri){
  int i=doc_index(uri); if(i<0) return;
  free(docs[i].uri); free(docs[i].text); free(docs[i].facts); docs[i]=docs[--ndocs];
}

/* line length (bytes) of line `ln` (0-based) in `text`, for the squiggle range */
static int line_len(const char *text, int ln){
  const char *p=text; int cur=0;
  while(*p&&cur<ln){ if(*p=='\n') cur++; p++; }
  int n=0; while(p[n]&&p[n]!='\n') n++;
  return n;
}

/* -------------------------------------------------------------- run the checker */
static const char *CHECK_PATH="check";
static const char *INFO_PATH="eidos-info";

/* Run `check` on `text` (written to a temp file in `docdir` so relative imports
 * and eidos_modules resolve), returning its trimmed stdout verdict. */
static char *run_tool_path(const char *tool, const char *filepath){
  char cmd[8192]; snprintf(cmd,sizeof cmd,"'%s' '%s' 2>/dev/null",tool,filepath);
  FILE *pp=popen(cmd,"r");
  Buf out; buf_init(&out);
  if(pp){ int c; while((c=fgetc(pp))!=EOF) buf_putc(&out,(char)c); pclose(pp); }
  while(out.n && (out.p[out.n-1]=='\n'||out.p[out.n-1]=='\r'||out.p[out.n-1]==' ')) out.p[--out.n]=0;
  return out.p;
}
static char *run_tool(const char *tool, const char *path, const char *text){
  char *dir_c=strdup(path); char *base_dir=dirname(dir_c);
  char tmp[4096]; snprintf(tmp,sizeof tmp,"%s/.eidos-lsp.%d.eide",base_dir,(int)getpid());
  FILE *f=fopen(tmp,"w"); if(!f){ free(dir_c); return strdup(""); }
  fputs(text,f); fclose(f);
  char *out=run_tool_path(tool,tmp);
  unlink(tmp); free(dir_c);
  return out;
}

/* Parse "PREFIX: [line N: ]message" -> *line (0-based, -1 if none), returns msg ptr */
static const char *split_verdict(const char *rest, int *line){
  *line=-1;
  if(strncmp(rest,"line ",5)==0){
    int n=atoi(rest+5); const char *colon=strchr(rest,':');
    if(n>0 && colon){ *line=n-1; const char *m=colon+1; while(*m==' ')m++; return m; }
  }
  return rest;
}

/* Send an empty diagnostics set for `uri` (clears all squiggles). */
static void publish_clear(const char *uri){
  Buf b; buf_init(&b);
  buf_puts(&b,"{\"jsonrpc\":\"2.0\",\"method\":\"textDocument/publishDiagnostics\",\"params\":{\"uri\":\"");
  buf_json_str(&b,uri);
  buf_puts(&b,"\",\"diagnostics\":[]}}");
  send_raw(b.p); free(b.p);
}

/* Emit textDocument/publishDiagnostics for `uri` given the checker verdict. */
static void publish(const char *uri, const char *text, const char *verdict){
  Buf b; buf_init(&b);
  buf_puts(&b,"{\"jsonrpc\":\"2.0\",\"method\":\"textDocument/publishDiagnostics\",\"params\":{\"uri\":\"");
  buf_json_str(&b,uri);
  buf_puts(&b,"\",\"diagnostics\":[");

  int line=-1; const char *msg=NULL; int severity=1; const char *src="eidos";
  if(strcmp(verdict,"SAFE")==0){
    /* none */
  } else if(strncmp(verdict,"UNSAFE",6)==0){
    severity=1;
    if(verdict[6]==':'){ const char *r=verdict+7; while(*r==' ')r++; msg=split_verdict(r,&line); if(line<0) line=0; }
    else { line=0;
      msg="UNSAFE — a tainted value can reach a sink or drive control flow. "
          "Route it through extract<ClosedType> inside a quarantined block first."; }
  } else if(strncmp(verdict,"ILL-FORMED:",11)==0){
    const char *r=verdict+11; while(*r==' ')r++; msg=split_verdict(r,&line);
    if(line<0) line=0; severity=1;
  } else if(strncmp(verdict,"PARSE ERROR:",12)==0){
    const char *r=verdict+12; while(*r==' ')r++; msg=split_verdict(r,&line);
    if(line<0) line=0; severity=1;
  } else {
    line=0; severity=2; msg = (verdict[0]? verdict : "eidos checker produced no verdict");
  }

  if(msg){
    int endc=line_len(text,line); if(endc<1) endc=1;
    Buf d; buf_init(&d);
    buf_puts(&d,"{\"range\":{\"start\":{\"line\":");
    char num[32]; snprintf(num,sizeof num,"%d",line); buf_puts(&d,num);
    buf_puts(&d,",\"character\":0},\"end\":{\"line\":"); buf_puts(&d,num);
    buf_puts(&d,",\"character\":"); snprintf(num,sizeof num,"%d",endc); buf_puts(&d,num);
    buf_puts(&d,"}},\"severity\":"); snprintf(num,sizeof num,"%d",severity); buf_puts(&d,num);
    buf_puts(&d,",\"source\":\""); buf_json_str(&d,src);
    buf_puts(&d,"\",\"message\":\""); buf_json_str(&d,msg); buf_puts(&d,"\"}");
    buf_puts(&b,d.p); free(d.p);
  }
  buf_puts(&b,"]}}");
  send_raw(b.p); free(b.p);
}

/* ---------------------------------------------------------------------- hover */
static int is_ident(int c){ return (c>='A'&&c<='Z')||(c>='a'&&c<='z')||(c>='0'&&c<='9')||c=='_'; }

/* The identifier under (line, ch) in `text` (0-based), or NULL. Bytes ~ UTF-16 for
 * ASCII identifiers, which is all Eidos names are. */
static char *ident_at(const char *text, int line, int ch){
  const char *p=text; int cur=0;
  while(*p && cur<line){ if(*p=='\n') cur++; p++; }
  int i=0; while(p[i] && p[i]!='\n' && i<ch) i++;
  int b=i, e=i;
  while(b>0 && is_ident((unsigned char)p[b-1])) b--;
  while(p[e] && is_ident((unsigned char)p[e])) e++;
  if(e<=b) return 0;
  char *id=(char*)malloc(e-b+1); memcpy(id,p+b,e-b); id[e-b]=0; return id;
}

/* Look `id` up in the eidos-info fact table (KIND\tNAME\tINFO lines); return
 * hover markdown or NULL. Prefer a TYPE over a GRANT over a VARIANT. */
/* Parse one fact line "KIND\tNAME\tINFO\tLINE" in place (mutates `buf`). */
static int fact_parse(char *buf, char **kind, char **name, char **info, int *lineno, char **file){
  *kind=buf; *name=(char*)""; *info=(char*)""; *lineno=-1; *file=(char*)"";
  char *t=strchr(buf,'\t'); if(!t) return 0; *t=0; *name=t+1;
  t=strchr(*name,'\t'); if(!t) return 1; *t=0; *info=t+1;
  t=strchr(*info,'\t'); if(!t) return 1; *t=0;
  char *rest=t+1; char *t2=strchr(rest,'\t'); if(t2){ *t2=0; *file=t2+1; }
  *lineno=atoi(rest);
  return 1;
}
/* Preference order when a name has several facts: type, then grant, then fn, then variant. */
static int fact_rank(const char *kind){
  return strcmp(kind,"TYPE")==0?0 : strcmp(kind,"GRANT")==0?1 : (strcmp(kind,"FN")==0?2 : (strcmp(kind,"VARIANT")==0?3:99));
}
/* Look `id` up; return hover markdown or NULL. */
static char *lookup_fact(const char *facts, const char *id){
  if(!facts||!id||!*id) return 0;
  char *best=0; int best_rank=99;
  const char *p=facts;
  while(*p){
    const char *nl=strchr(p,'\n'); size_t len=nl?(size_t)(nl-p):strlen(p);
    char row[4096]; if(len>=sizeof row) len=sizeof row-1; memcpy(row,p,len); row[len]=0;
    char *kind,*name,*info,*file; int no;
    if(fact_parse(row,&kind,&name,&info,&no,&file) && strcmp(name,id)==0){
      int rank=fact_rank(kind);
      if(rank<best_rank){
        free(best);
        Buf mb; buf_init(&mb);
        if(rank==0){ buf_puts(&mb,"**type "); buf_puts(&mb,name); buf_puts(&mb,"**\n\n```eide\n"); buf_puts(&mb,name); buf_puts(&mb," = "); buf_puts(&mb,info); buf_puts(&mb,"\n```\n\nA closed type is the only valid `extract<T>` target — extraction confines untrusted input to this finite domain."); }
        else if(rank==1){ buf_puts(&mb,"**capability `"); buf_puts(&mb,name); buf_puts(&mb,"`**\n\n"); if(*info){ buf_puts(&mb,"Modifiers: `"); buf_puts(&mb,info); buf_puts(&mb,"`"); } else buf_puts(&mb,"No modifiers — a plain effect."); buf_puts(&mb,"\n\nCallable only inside a `privileged` (or `commit`) block."); }
        else if(rank==2){ buf_puts(&mb,"**function** `"); buf_puts(&mb,info); buf_puts(&mb,"`"); }
        else { buf_puts(&mb,"**`"); buf_puts(&mb,name); buf_puts(&mb,"`** — variant of type `"); buf_puts(&mb,info); buf_puts(&mb,"`"); }
        best=mb.p; best_rank=rank;
      }
    }
    p = nl? nl+1 : p+len;
  }
  if(best){                          /* append the `##` doc block, if any */
    Buf doc; buf_init(&doc); int any=0;
    const char *q=facts;
    while(*q){
      const char *nl=strchr(q,'\n'); size_t len=nl?(size_t)(nl-q):strlen(q);
      char row[4096]; if(len>=sizeof row) len=sizeof row-1; memcpy(row,q,len); row[len]=0;
      char *k,*nm,*inf,*fl; int no;
      if(fact_parse(row,&k,&nm,&inf,&no,&fl) && strcmp(k,"DOC")==0 && strcmp(nm,id)==0){
        if(any) buf_putc(&doc,'\n'); buf_puts(&doc,inf); any=1;
      }
      q = nl? nl+1 : q+len;
    }
    if(any){ Buf full; buf_init(&full); buf_puts(&full,best); buf_puts(&full,"\n\n---\n\n"); buf_puts(&full,doc.p); free(best); best=full.p; }
    free(doc.p);
  }
  return best;
}
/* Look `id` up; return its 0-based declaration line, or -1. */
static int lookup_def(const char *facts, const char *id, char *filebuf, size_t filecap){
  if(!facts||!id||!*id) return -1;
  int best=-1, best_rank=99; if(filecap) filebuf[0]=0;
  const char *p=facts;
  while(*p){
    const char *nl=strchr(p,'\n'); size_t len=nl?(size_t)(nl-p):strlen(p);
    char row[4096]; if(len>=sizeof row) len=sizeof row-1; memcpy(row,p,len); row[len]=0;
    char *kind,*name,*info,*file; int no;
    if(fact_parse(row,&kind,&name,&info,&no,&file) && strcmp(name,id)==0 && no>0){
      int rank=fact_rank(kind);
      if(rank<best_rank){ best=no-1; best_rank=rank; if(filecap){ strncpy(filebuf,file,filecap-1); filebuf[filecap-1]=0; } }
    }
    p = nl? nl+1 : p+len;
  }
  return best;
}

static char EROOT[4096]="";

/* file:// URI for a filesystem path (space-encoded — enough for typical paths). */
static char *path_to_uri(const char *path){
  Buf b; buf_init(&b); buf_puts(&b,"file://");
  for(const char *p=path;*p;p++){ if(*p==' ') buf_puts(&b,"%20"); else buf_putc(&b,(char)*p); }
  return b.p;
}
/* Resolve `import mod` to a file: the doc's dir, its eidos_modules, then the
 * toolchain examples/ and stdlib/. Mirrors the check wrapper's module path. */
static char *resolve_module(const char *docpath, const char *mod){
  char *dc=strdup(docpath); char *ddir=dirname(dc);
  /* project root = nearest ancestor with an eidos.toml (fallback: the doc's dir), so a
   * nested module's imports resolve from the root like the CLI does. `mod` may be a slash
   * path (domain/market), which just extends any of these roots. */
  char root[5000]; snprintf(root,sizeof root,"%s",ddir);
  { char cur[5000]; snprintf(cur,sizeof cur,"%s",ddir);
    for(int up=0; up<32; up++){
      char toml[5200]; snprintf(toml,sizeof toml,"%s/eidos.toml",cur);
      if(access(toml,R_OK)==0){ snprintf(root,sizeof root,"%s",cur); break; }
      char *cc=strdup(cur); char *par=dirname(cc);
      if(strcmp(par,cur)==0){ free(cc); break; }
      snprintf(cur,sizeof cur,"%s",par); free(cc);
    }
  }
  char c[7][5200];
  snprintf(c[0],sizeof c[0],"%s/%s.eide",root,mod);
  snprintf(c[1],sizeof c[1],"%s/src/%s.eide",root,mod);
  snprintf(c[2],sizeof c[2],"%s/eidos_modules/%s.eide",root,mod);
  snprintf(c[3],sizeof c[3],"%s/%s.eide",ddir,mod);
  snprintf(c[4],sizeof c[4],"%s/src/%s.eide",ddir,mod);
  snprintf(c[5],sizeof c[5],"%s/examples/%s.eide",EROOT,mod);
  snprintf(c[6],sizeof c[6],"%s/stdlib/%s.eide",EROOT,mod);
  char *found=0;
  for(int i=0;i<7;i++) if(access(c[i],R_OK)==0){ found=strdup(c[i]); break; }
  free(dc); return found;
}
/* Cache eidos-info output per module path (module files don't change mid-session). */
#define MAXMODS 128
static struct { char *path; char *facts; } modcache[MAXMODS]; static int nmods=0;
static const char *module_facts(const char *path){
  for(int i=0;i<nmods;i++) if(strcmp(modcache[i].path,path)==0) return modcache[i].facts;
  char *fx=run_tool_path(INFO_PATH,path);
  if(nmods<MAXMODS){ modcache[nmods].path=strdup(path); modcache[nmods].facts=fx; return modcache[nmods++].facts; }
  return fx;   /* cache full: uncached (rare) */
}
/* Append each non-IMPORT fact line of `raw` to `out`, tagged with its source `file`. */
static void augment(Buf *out, const char *raw, const char *file){
  const char *p=raw;
  while(*p){
    const char *nl=strchr(p,'\n'); size_t len=nl?(size_t)(nl-p):strlen(p);
    if(len>0 && strncmp(p,"IMPORT\t",7)!=0){
      for(size_t i=0;i<len;i++) buf_putc(out,p[i]);
      buf_putc(out,'\t'); buf_puts(out,file); buf_putc(out,'\n');
    }
    p = nl? nl+1 : p+len;
  }
}
#define MAXWORK 256
static int visited_has(char **v, int n, const char *p){ for(int i=0;i<n;i++) if(strcmp(v[i],p)==0) return 1; return 0; }
/* For each `IMPORT` line in `info`, resolve the module relative to `base` and, if
 * new, push it onto the work queue (and mark visited). */
static void add_imports(const char *info, const char *base, char **work, int *nwork, char **visited, int *nvis){
  const char *p=info;
  while(*p){
    const char *nl=strchr(p,'\n'); size_t len=nl?(size_t)(nl-p):strlen(p);
    if(strncmp(p,"IMPORT\t",7)==0){
      const char *m=p+7; const char *mt=(const char*)memchr(m,'\t',len-7);
      size_t mlen=mt?(size_t)(mt-m):(len-7);
      char mod[256]; if(mlen>=sizeof mod) mlen=sizeof mod-1; memcpy(mod,m,mlen); mod[mlen]=0;
      char *mpath=resolve_module(base,mod);
      if(mpath){
        if(!visited_has(visited,*nvis,mpath) && *nwork<MAXWORK && *nvis<MAXWORK){
          visited[(*nvis)++]=strdup(mpath); work[(*nwork)++]=mpath;   /* work owns mpath */
        } else free(mpath);
      }
    }
    p = nl? nl+1 : p+len;
  }
}
/* Recompute the fact table for `uri`: the buffer's own declarations plus those of
 * every module reachable through imports (TRANSITIVELY), each fact tagged with the
 * file it came from. The visited set guards against import cycles. */
static void refresh_facts(const char *uri, const char *text){
  char *path=uri_to_path(uri);
  char *local=run_tool(INFO_PATH, path, text);
  Buf tab; buf_init(&tab);
  augment(&tab, local, path);
  char *work[MAXWORK]; int nwork=0;
  char *visited[MAXWORK]; int nvis=0;
  visited[nvis++]=strdup(path);                 /* never revisit the doc itself */
  add_imports(local, path, work, &nwork, visited, &nvis);
  free(local);
  for(int wi=0; wi<nwork; wi++){
    const char *mf=module_facts(work[wi]);      /* cached; do not free */
    augment(&tab, mf, work[wi]);
    add_imports(mf, work[wi], work, &nwork, visited, &nvis);
  }
  doc_set_facts(uri, tab.p);
  for(int i=0;i<nwork;i++) free(work[i]);
  for(int i=0;i<nvis;i++) free(visited[i]);
  free(path);
}

/* All declared symbols (types, grants, functions, variants) as completion items;
 * the editor filters by prefix. Deduplicated by label. */
static void reply_completion(const char *id_raw, const char *uri){
  const char *facts=doc_facts(uri);
  Buf b; buf_init(&b);
  buf_puts(&b,"{\"jsonrpc\":\"2.0\",\"id\":"); buf_puts(&b,id_raw?id_raw:"null");
  buf_puts(&b,",\"result\":{\"isIncomplete\":false,\"items\":[");
  int n=0; char *seen[2048]; int nseen=0;
  const char *p=facts?facts:"";
  while(*p){
    const char *nl=strchr(p,'\n'); size_t len=nl?(size_t)(nl-p):strlen(p);
    char row[4096]; if(len>=sizeof row) len=sizeof row-1; memcpy(row,p,len); row[len]=0;
    char *k,*nm,*inf,*fl; int no;
    if(fact_parse(row,&k,&nm,&inf,&no,&fl)){
      int kind = strcmp(k,"TYPE")==0?7 : strcmp(k,"FN")==0?3 : strcmp(k,"GRANT")==0?23 : (strcmp(k,"VARIANT")==0?20:0);
      if(kind){
        int dup=0; for(int i=0;i<nseen;i++) if(strcmp(seen[i],nm)==0){ dup=1; break; }
        if(!dup && nseen<2048){
          seen[nseen++]=strdup(nm);
          if(n) buf_putc(&b,','); n++;
          buf_puts(&b,"{\"label\":\""); buf_json_str(&b,nm);
          char num[8]; snprintf(num,sizeof num,"%d",kind);
          buf_puts(&b,"\",\"kind\":"); buf_puts(&b,num);
          if(*inf){ buf_puts(&b,",\"detail\":\""); buf_json_str(&b,inf); buf_puts(&b,"\""); }
          buf_puts(&b,"}");
        }
      }
    }
    p = nl? nl+1 : p+len;
  }
  buf_puts(&b,"]}}");
  send_raw(b.p); free(b.p);
  for(int i=0;i<nseen;i++) free(seen[i]);
}

static void reply_hover(const char *id_raw, const char *uri, int line, int ch){
  char *md=0;
  const char *text=doc_text(uri);
  if(text){ char *id=ident_at(text,line,ch); if(id){ md=lookup_fact(doc_facts(uri),id); free(id); } }
  Buf b; buf_init(&b);
  buf_puts(&b,"{\"jsonrpc\":\"2.0\",\"id\":"); buf_puts(&b,id_raw?id_raw:"null");
  if(md){ buf_puts(&b,",\"result\":{\"contents\":{\"kind\":\"markdown\",\"value\":\""); buf_json_str(&b,md); buf_puts(&b,"\"}}}"); free(md); }
  else { buf_puts(&b,",\"result\":null}"); }
  send_raw(b.p); free(b.p);
}

/* If the cursor's line is `import <path>`, resolve that module to its file (so you
 * can click an import and jump into it). Accepts dot or slash separators. */
static char *import_target(const char *text, int line, const char *docpath){
  const char *p=text; int cur=0;
  while(*p && cur<line){ if(*p=='\n') cur++; p++; }
  char buf[1024]; int n=0; while(p[n] && p[n]!='\n' && n<(int)sizeof buf-1){ buf[n]=p[n]; n++; } buf[n]=0;
  char *q=buf; while(*q==' '||*q=='\t') q++;
  if(strncmp(q,"import",6)!=0 || (q[6]!=' ' && q[6]!='\t')) return 0;
  q+=6; while(*q==' '||*q=='\t') q++;
  char mod[512]; int mi=0;
  while(*q && mi<(int)sizeof mod-1 && (is_ident((unsigned char)*q) || *q=='.' || *q=='/')){
    mod[mi++] = (*q=='.') ? '/' : *q;   /* dotted path -> slash path for resolution */
    q++;
  }
  mod[mi]=0;
  if(mi==0) return 0;
  return resolve_module(docpath, mod);
}
static void reply_definition(const char *id_raw, const char *uri, int line, int ch){
  int defline=-1; char deffile[5000]=""; const char *text=doc_text(uri);
  if(text){
    char *dp=uri_to_path(uri); char *tgt=import_target(text,line,dp);
    if(tgt){
      char *turi=path_to_uri(tgt);
      Buf ib; buf_init(&ib);
      buf_puts(&ib,"{\"jsonrpc\":\"2.0\",\"id\":"); buf_puts(&ib,id_raw?id_raw:"null");
      buf_puts(&ib,",\"result\":{\"uri\":\""); buf_json_str(&ib,turi);
      buf_puts(&ib,"\",\"range\":{\"start\":{\"line\":0,\"character\":0},\"end\":{\"line\":0,\"character\":0}}}}");
      send_raw(ib.p); free(ib.p); free(turi); free(tgt); free(dp); return;
    }
    free(dp);
  }
  if(text){ char *id=ident_at(text,line,ch); if(id){ defline=lookup_def(doc_facts(uri),id,deffile,sizeof deffile); free(id); } }
  Buf b; buf_init(&b);
  buf_puts(&b,"{\"jsonrpc\":\"2.0\",\"id\":"); buf_puts(&b,id_raw?id_raw:"null");
  if(defline>=0){
    char *docpath=uri_to_path(uri);
    int local = deffile[0] && strcmp(deffile,docpath)==0;
    char *turi = deffile[0] ? path_to_uri(deffile) : strdup(uri);
    int endc = (local && text) ? line_len(text,defline) : 0; if(local && endc<1) endc=1;
    char num[32];
    buf_puts(&b,",\"result\":{\"uri\":\""); buf_json_str(&b,turi);
    buf_puts(&b,"\",\"range\":{\"start\":{\"line\":"); snprintf(num,sizeof num,"%d",defline); buf_puts(&b,num);
    buf_puts(&b,",\"character\":0},\"end\":{\"line\":"); buf_puts(&b,num);
    buf_puts(&b,",\"character\":"); snprintf(num,sizeof num,"%d",endc); buf_puts(&b,num);
    buf_puts(&b,"}}}}");
    free(turi); free(docpath);
  } else { buf_puts(&b,",\"result\":null}"); }
  send_raw(b.p); free(b.p);
}

static void diagnose(const char *uri, const char *text){
  char *path=uri_to_path(uri);
  char *verdict=run_tool(CHECK_PATH,path,text);
  publish(uri,text,verdict);
  free(path); free(verdict);
}

/* ------------------------------------------------------------------- handlers */
static void reply_initialize(const char *id_raw){
  Buf b; buf_init(&b);
  buf_puts(&b,"{\"jsonrpc\":\"2.0\",\"id\":"); buf_puts(&b, id_raw?id_raw:"null");
  buf_puts(&b,",\"result\":{\"capabilities\":{"
    "\"textDocumentSync\":1,"                      /* 1 = full sync */
    "\"hoverProvider\":true,"
    "\"definitionProvider\":true,"
    "\"completionProvider\":{}"
    "},\"serverInfo\":{\"name\":\"eidos-lsp\",\"version\":\"0.1.0\"}}}");
  send_raw(b.p); free(b.p);
}
static void reply_null(const char *id_raw){
  Buf b; buf_init(&b);
  buf_puts(&b,"{\"jsonrpc\":\"2.0\",\"id\":"); buf_puts(&b,id_raw?id_raw:"null");
  buf_puts(&b,",\"result\":null}");
  send_raw(b.p); free(b.p);
}

/* Extract `params.textDocument.text` or `params.contentChanges[..].text`.
 * Both reduce to "the last "text" string in the message" for full-sync. */
static char *msg_text(const char *json){
  /* find the LAST "text" key (didChange puts document text after uri/version) */
  const char *p=json, *last=NULL;
  while((p=find_key(p,"text"))){ last=p; }
  return last? parse_string(last) : NULL;
}
static char *msg_uri(const char *json){ const char *v=find_key(json,"uri"); return v?parse_string(v):NULL; }

int main(int argc, char **argv){
  (void)argc;
  /* locate the `check` wrapper: $EIDOS_CHECK, else next to argv[0], else PATH */
  const char *envc=getenv("EIDOS_CHECK");
  static char cbuf[4096];
  if(envc&&*envc){ CHECK_PATH=envc; }
  else if(argv[0]&&strchr(argv[0],'/')){
    char *d=strdup(argv[0]); snprintf(cbuf,sizeof cbuf,"%s/check",dirname(d)); CHECK_PATH=cbuf; free(d);
  }
  const char *envi=getenv("EIDOS_INFO");
  static char ibuf[4096];
  if(envi&&*envi){ INFO_PATH=envi; }
  else if(argv[0]&&strchr(argv[0],'/')){ char *d=strdup(argv[0]); snprintf(ibuf,sizeof ibuf,"%s/eidos-info",dirname(d)); INFO_PATH=ibuf; free(d); }
  { const char *er=getenv("EIDOS_ROOT");
    if(er&&*er){ snprintf(EROOT,sizeof EROOT,"%s",er); }
    else { char *d=strdup(INFO_PATH); char *nd=dirname(d); char *d2=strdup(nd); snprintf(EROOT,sizeof EROOT,"%s",dirname(d2)); free(d); free(d2); } }

  /* read/dispatch loop */
  for(;;){
    /* read headers */
    long clen=-1; char line[8192];
    while(fgets(line,sizeof line,stdin)){
      if(line[0]=='\r'||line[0]=='\n') break;             /* blank line ends headers */
      if(strncasecmp(line,"Content-Length:",15)==0) clen=atol(line+15);
    }
    if(clen<0) break;                                     /* EOF */
    char *body=malloc(clen+1);
    long got=0; while(got<clen){ size_t r=fread(body+got,1,clen-got,stdin); if(r==0) break; got+=r; }
    body[got]=0;

    const char *mv=find_key(body,"method");
    char *method=mv?parse_string(mv):NULL;
    const char *idv=find_key(body,"id");
    char *id=idv?parse_id_raw(idv):NULL;

    if(method){
      if(strcmp(method,"initialize")==0){ reply_initialize(id); }
      else if(strcmp(method,"shutdown")==0){ reply_null(id); }
      else if(strcmp(method,"exit")==0){ free(method); free(id); free(body); break; }
      else if(strcmp(method,"textDocument/didOpen")==0 ||
              strcmp(method,"textDocument/didChange")==0){
        char *uri=msg_uri(body); char *text=msg_text(body);
        if(uri&&text){ doc_set(uri,strdup(text)); refresh_facts(uri,text); diagnose(uri,text); }
        free(uri); free(text);
      }
      else if(strcmp(method,"textDocument/completion")==0){
        char *uri=msg_uri(body);
        if(uri) reply_completion(id, uri); else reply_null(id);
        free(uri);
      }
      else if(strcmp(method,"textDocument/hover")==0 ||
              strcmp(method,"textDocument/definition")==0){
        char *uri=msg_uri(body);
        const char *lv=find_key(body,"line"); const char *cv=find_key(body,"character");
        long line=lv?atol(lv):0, ch=cv?atol(cv):0;
        if(!uri) reply_null(id);
        else if(method[strlen("textDocument/")]=='h') reply_hover(id, uri, (int)line, (int)ch);
        else reply_definition(id, uri, (int)line, (int)ch);
        free(uri);
      }
      else if(strcmp(method,"textDocument/didSave")==0){
        char *uri=msg_uri(body);
        if(uri){ for(int i=0;i<ndocs;i++) if(strcmp(docs[i].uri,uri)==0){ diagnose(uri,docs[i].text); break; } }
        free(uri);
      }
      else if(strcmp(method,"textDocument/didClose")==0){
        char *uri=msg_uri(body);
        if(uri){ doc_del(uri); publish_clear(uri); }
        free(uri);
      }
      /* notifications with no reply are ignored; unknown requests get null */
      else if(id){ reply_null(id); }
    }
    free(method); free(id); free(body);
  }
  return 0;
}
