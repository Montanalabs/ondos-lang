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
static struct { char *uri; char *text; } docs[MAXDOCS];
static int ndocs=0;
static void doc_set(const char *uri, char *text){
  for(int i=0;i<ndocs;i++) if(strcmp(docs[i].uri,uri)==0){ free(docs[i].text); docs[i].text=text; return; }
  if(ndocs<MAXDOCS){ docs[ndocs].uri=strdup(uri); docs[ndocs].text=text; ndocs++; }
  else free(text);
}
static void doc_del(const char *uri){
  for(int i=0;i<ndocs;i++) if(strcmp(docs[i].uri,uri)==0){
    free(docs[i].uri); free(docs[i].text); docs[i]=docs[--ndocs]; return; }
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

/* Run `check` on `text` (written to a temp file in `docdir` so relative imports
 * and eidos_modules resolve), returning its trimmed stdout verdict. */
static char *run_check(const char *path, const char *text){
  char *dir_c=strdup(path); char *base_dir=dirname(dir_c);
  char tmp[4096]; snprintf(tmp,sizeof tmp,"%s/.eidos-lsp.%d.eide",base_dir,(int)getpid());
  FILE *f=fopen(tmp,"w"); if(!f){ free(dir_c); return strdup(""); }
  fputs(text,f); fclose(f);
  char cmd[8192]; snprintf(cmd,sizeof cmd,"'%s' '%s' 2>/dev/null",CHECK_PATH,tmp);
  FILE *pp=popen(cmd,"r");
  Buf out; buf_init(&out);
  if(pp){ int c; while((c=fgetc(pp))!=EOF) buf_putc(&out,(char)c); pclose(pp); }
  unlink(tmp); free(dir_c);
  /* trim trailing whitespace/newlines */
  while(out.n && (out.p[out.n-1]=='\n'||out.p[out.n-1]=='\r'||out.p[out.n-1]==' ')) out.p[--out.n]=0;
  return out.p;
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

static void diagnose(const char *uri, const char *text){
  char *path=uri_to_path(uri);
  char *verdict=run_check(path,text);
  publish(uri,text,verdict);
  free(path); free(verdict);
}

/* ------------------------------------------------------------------- handlers */
static void reply_initialize(const char *id_raw){
  Buf b; buf_init(&b);
  buf_puts(&b,"{\"jsonrpc\":\"2.0\",\"id\":"); buf_puts(&b, id_raw?id_raw:"null");
  buf_puts(&b,",\"result\":{\"capabilities\":{"
    "\"textDocumentSync\":1"                       /* 1 = full sync */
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
        if(uri&&text){ doc_set(uri,strdup(text)); diagnose(uri,text); }
        free(uri); free(text);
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
