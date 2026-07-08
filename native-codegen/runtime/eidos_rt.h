/* eidos_rt.h — the minimal C runtime shim for natively-compiled Eidos programs.
 *
 * This is the ONLY non-Eidos code a compiled program links against: a tagged
 * value type, the arithmetic the VM implements, the runtime extract domain-clamp
 * (defense in depth — the same check the Rust VM does), and the effect-trace
 * printer that emits the exact `{"trace":[["name",[args]]]}` shape the Rust VM
 * produces, so a native binary is differential-checkable against the VM.
 *
 * Everything ABOVE this shim (the program logic, and eventually the compiler and
 * checker themselves) is generated from Eidos — this ~100-line header is what
 * replaces the ~2000-line Rust interpreter.
 */
#ifndef EIDOS_RT_H
#define EIDOS_RT_H
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <dirent.h>
#include <sys/stat.h>

enum { EI_INT, EI_STR, EI_BOOL, EI_UNIT, EI_ENUM, EI_LIST, EI_REC, EI_MAP, EI_FN, EI_DEC };
typedef struct Value Value;
struct Value {
    int tag;
    long i;               /* EI_INT / EI_BOOL */
    const char *s;        /* EI_STR content / EI_ENUM tag / EI_FN name */
    int n;                /* element / field / payload / entry count */
    Value *a;             /* LIST elems, ENUM payloads, REC field values, MAP values */
    Value *ka;            /* MAP keys */
    const char **fnames;  /* REC field names */
    void *fp;             /* EI_FN function pointer (uniform ABI: Value(*)(const Value*)) */
};

/* Scalars — the omitted compound fields (n/a/ka/fnames) zero-initialize. */
static inline Value ei_int(long i)        { Value v = {EI_INT,  i, 0}; return v; }
/* Fixed-point decimal, scale 4: `.i` holds the value in ten-thousandths (10.50 -> 105000). */
static inline Value ei_dec(long scaled)   { Value v = {EI_DEC,  scaled, 0}; return v; }
static const char *_ei_dec_str(long scaled, char *buf) {
    int neg = scaled < 0;
    unsigned long m = neg ? (unsigned long)(-(unsigned long)scaled) : (unsigned long)scaled;
    long ip = (long)(m / 10000UL), fp = (long)(m % 10000UL);
    char frac[8]; snprintf(frac, sizeof frac, "%04ld", fp);
    int fl = 4; while (fl > 0 && frac[fl - 1] == '0') fl--; frac[fl] = 0;
    if (fl == 0) snprintf(buf, 32, "%s%ld", neg ? "-" : "", ip);
    else snprintf(buf, 32, "%s%ld.%s", neg ? "-" : "", ip, frac);
    return buf;
}
static inline Value ei_str(const char *s) { Value v = {EI_STR,  0, s}; return v; }
static inline Value ei_bool(int b)        { Value v = {EI_BOOL, b, 0}; return v; }
static inline Value ei_unit(void)         { Value v = {EI_UNIT, 0, 0}; return v; }
static inline Value ei_enum(const char *tag) { Value v = {EI_ENUM, 0, tag}; return v; }
/* First-class function value: carries the name (for tracing) and the pointer.
 * All generated functions share the uniform ABI `Value f(const Value *argv)`. */
static inline Value ei_fn(const char *name, void *fp) { Value v = {EI_FN, 0, name}; v.fp = fp; return v; }
static Value ei_call(Value f, const Value *argv, int argc) {
    (void)argc;
    if (f.tag != EI_FN) { fprintf(stderr, "eidos: indirect call of a non-function value\n"); exit(3); }
    return ((Value (*)(const Value *))f.fp)(argv);
}

static void ei_die(const char *msg) { fprintf(stderr, "eidos: %s\n", msg); exit(3); }

/* Stringify a value the way the VM's polymorphic `+` does (pystr): ints become
 * their decimal text, so `"" + 42` == "42" (used pervasively for int->string). */
static const char *_ei_pystr(Value v, char *tmp) {
    switch (v.tag) {
        case EI_STR:
        case EI_ENUM: return v.s ? v.s : "";
        case EI_INT:  snprintf(tmp, 32, "%ld", v.i); return tmp;
        case EI_DEC:  return _ei_dec_str(v.i, tmp);
        case EI_BOOL: return v.i ? "true" : "false";
        default:      return "";
    }
}
/* Arithmetic mirrors the VM: int ops on ints; `+` falls back to string concat. */
static Value ei_add(Value a, Value b) {
    if (a.tag == EI_INT && b.tag == EI_INT) return ei_int(a.i + b.i);
    if (a.tag == EI_DEC && b.tag == EI_DEC) return ei_dec(a.i + b.i);
    char ta[32], tb[32];
    const char *l = _ei_pystr(a, ta), *r = _ei_pystr(b, tb);
    char *buf = (char *)malloc(strlen(l) + strlen(r) + 1);
    if (!buf) ei_die("out of memory");
    strcpy(buf, l); strcat(buf, r);
    return ei_str(buf);
}
static Value ei_sub(Value a, Value b) {
    if (a.tag == EI_INT && b.tag == EI_INT) return ei_int(a.i - b.i);
    if (a.tag == EI_DEC && b.tag == EI_DEC) return ei_dec(a.i - b.i);
    ei_die("'-' requires int or decimal operands"); return ei_unit();
}
static Value ei_mul(Value a, Value b) {
    if (a.tag == EI_INT && b.tag == EI_INT) return ei_int(a.i * b.i);
    if (a.tag == EI_DEC && b.tag == EI_DEC) {
        __int128 p = (__int128)a.i * b.i; int sign = p < 0 ? -1 : 1;
        __int128 P = p < 0 ? -p : p, D = 10000, q = P / D, r = P % D;
        if (r * 2 > D || (r * 2 == D && (q & 1))) q += 1;
        return ei_dec((long)(sign * (long)q));
    }
    ei_die("'*' requires int or decimal operands"); return ei_unit();
}
static Value ei_div(Value a, Value b) {
    if (a.tag == EI_DEC && b.tag == EI_DEC) {
        if (b.i == 0) ei_die("decimal division by zero");
        __int128 num = (__int128)a.i * 10000, den = (__int128)b.i;
        int sign = ((num < 0) ^ (den < 0)) ? -1 : 1;
        __int128 N = num < 0 ? -num : num, Dn = den < 0 ? -den : den;
        __int128 q = N / Dn, r = N % Dn;
        if (r * 2 > Dn || (r * 2 == Dn && (q & 1))) q += 1;
        return ei_dec((long)(sign * (long)q));
    }
    ei_die("'/' requires decimal operands"); return ei_unit();
}
static int ei_truthy(Value v) {
    return (v.tag == EI_BOOL) ? (int)v.i : ((v.tag == EI_INT || v.tag == EI_DEC) ? v.i != 0 : 1);
}

/* Comparisons mirror the VM: == / != on any value; ordering on two ints
 * (numeric) or two strings/enums (lexicographic). */
static int ei_val_eq(Value a, Value b) {
    if (a.tag != b.tag) return 0;
    switch (a.tag) {
        case EI_INT:
        case EI_DEC:
        case EI_BOOL: return a.i == b.i;
        case EI_STR:
        case EI_ENUM: return strcmp(a.s ? a.s : "", b.s ? b.s : "") == 0;
        case EI_UNIT: return 1;
        case EI_FN:   return a.fp == b.fp;
        default:      return 0;
    }
}
static int ei_cmp(Value a, Value b) {
    if (a.tag == EI_INT && b.tag == EI_INT) return a.i < b.i ? -1 : (a.i > b.i ? 1 : 0);
    if (a.tag == EI_DEC && b.tag == EI_DEC) return a.i < b.i ? -1 : (a.i > b.i ? 1 : 0);
    if ((a.tag == EI_STR || a.tag == EI_ENUM) && (b.tag == EI_STR || b.tag == EI_ENUM)) {
        int c = strcmp(a.s ? a.s : "", b.s ? b.s : ""); return c < 0 ? -1 : (c > 0 ? 1 : 0);
    }
    ei_die("comparison requires two ints or two strings"); return 0;
}
static Value ei_eq(Value a, Value b) { return ei_bool(ei_val_eq(a, b)); }
static Value ei_ne(Value a, Value b) { return ei_bool(!ei_val_eq(a, b)); }
static Value ei_lt(Value a, Value b) { return ei_bool(ei_cmp(a, b) <  0); }
static Value ei_le(Value a, Value b) { return ei_bool(ei_cmp(a, b) <= 0); }
static Value ei_gt(Value a, Value b) { return ei_bool(ei_cmp(a, b) >  0); }
static Value ei_ge(Value a, Value b) { return ei_bool(ei_cmp(a, b) >= 0); }

/* --- compound values (heap-backed; arena-style: allocations are not freed, which
 * is fine for terminating programs — a collector is a later refinement) --- */
static Value *_ei_dup(const Value *src, int n) {
    if (!n) return 0;
    Value *p = (Value *)malloc(sizeof(Value) * n);
    if (!p) ei_die("out of memory");
    for (int i = 0; i < n; i++) p[i] = src[i];
    return p;
}
static Value ei_list(const Value *elems, int n) {
    Value v = {EI_LIST, 0, 0}; v.n = n; v.a = _ei_dup(elems, n); return v;
}
static Value ei_enumv(const char *tag, const Value *payloads, int n) {
    Value v = {EI_ENUM, 0, tag}; v.n = n; v.a = _ei_dup(payloads, n); return v;
}
static Value ei_rec(const char *const *fnames, const Value *vals, int n) {
    Value v = {EI_REC, 0, 0}; v.n = n; v.a = _ei_dup(vals, n);
    if (n) { v.fnames = (const char **)malloc(sizeof(char *) * n);
             for (int i = 0; i < n; i++) v.fnames[i] = fnames[i]; }
    return v;
}
static Value ei_map(const Value *keys, const Value *vals, int n) {
    Value v = {EI_MAP, 0, 0}; v.n = n; v.a = _ei_dup(vals, n); v.ka = _ei_dup(keys, n); return v;
}
static Value ei_field(Value r, const char *name) {
    if (r.tag == EI_REC)
        for (int i = 0; i < r.n; i++)
            if (strcmp(r.fnames[i], name) == 0) return r.a[i];
    ei_die("no such record field"); return ei_unit();
}
static Value ei_index(Value c, Value k) {
    if (c.tag == EI_LIST) {
        if (k.tag != EI_INT) ei_die("list index must be an int");
        if (k.i < 0 || k.i >= c.n) ei_die("list index out of range");
        return c.a[(int)k.i];
    }
    if (c.tag == EI_MAP) {
        for (int i = 0; i < c.n; i++) if (ei_val_eq(c.ka[i], k)) return c.a[i];
        ei_die("map key not found");
    }
    ei_die("only lists and maps can be indexed"); return ei_unit();
}
static const char *ei_enum_tag(Value v) {
    if (v.tag == EI_ENUM) return v.s ? v.s : "";
    ei_die("match scrutinee is not an enum value"); return "";
}
static Value ei_payload(Value v, int idx) {
    if (v.tag == EI_ENUM && idx >= 0 && idx < v.n) return v.a[idx];
    ei_die("enum payload out of range"); return ei_unit();
}

/* --- a starter set of builtins (grown as Phase 2b proceeds) --- */
static Value ei_len(Value v) {
    if (v.tag == EI_LIST || v.tag == EI_MAP) return ei_int(v.n);
    if (v.tag == EI_STR) return ei_int((long)strlen(v.s ? v.s : ""));
    ei_die("len expects a list, map, or string"); return ei_unit();
}
static Value ei_append(Value list, Value x) {
    if (list.tag != EI_LIST) ei_die("append expects a list");
    Value *buf = (Value *)malloc(sizeof(Value) * (list.n + 1));
    if (!buf) ei_die("out of memory");
    for (int i = 0; i < list.n; i++) buf[i] = list.a[i];
    buf[list.n] = x;
    Value v = {EI_LIST, 0, 0}; v.n = list.n + 1; v.a = buf; return v;
}
static Value ei_has_key(Value m, Value k) {
    if (m.tag != EI_MAP) ei_die("has_key expects a map");
    for (int i = 0; i < m.n; i++) if (ei_val_eq(m.ka[i], k)) return ei_bool(1);
    return ei_bool(0);
}
static Value ei_get_or(Value m, Value k, Value dflt) {
    if (m.tag != EI_MAP) ei_die("get_or expects a map");
    for (int i = 0; i < m.n; i++) if (ei_val_eq(m.ka[i], k)) return m.a[i];
    return dflt;
}
static Value ei_to_dec(Value x) { if (x.tag == EI_INT) return ei_dec(x.i * 10000); if (x.tag == EI_DEC) return x; ei_die("to_dec expects an int"); return ei_unit(); }
static Value ei_to_int(Value x) { if (x.tag == EI_DEC) return ei_int(x.i / 10000); if (x.tag == EI_INT) return x; ei_die("to_int expects an int or decimal"); return ei_unit(); }
static Value ei_abs(Value x) { if (x.tag != EI_INT) ei_die("abs expects an int"); return ei_int(x.i < 0 ? -x.i : x.i); }
static Value ei_min(Value a, Value b) { if (a.tag != EI_INT || b.tag != EI_INT) ei_die("min expects ints"); return ei_int(a.i < b.i ? a.i : b.i); }
static Value ei_max(Value a, Value b) { if (a.tag != EI_INT || b.tag != EI_INT) ei_die("max expects ints"); return ei_int(a.i > b.i ? a.i : b.i); }
static Value ei_mod(Value a, Value b) {
    if (a.tag != EI_INT || b.tag != EI_INT) ei_die("mod expects ints");
    if (b.i == 0) ei_die("mod by zero");
    long m = a.i % b.i; if (m != 0 && ((m < 0) != (b.i < 0))) m += b.i;   /* Python-style */
    return ei_int(m);
}
static Value ei_concat(Value a, Value b) {
    if (a.tag != EI_LIST || b.tag != EI_LIST) ei_die("concat expects two lists");
    Value *buf = (Value *)malloc(sizeof(Value) * (a.n + b.n));
    for (int i = 0; i < a.n; i++) buf[i] = a.a[i];
    for (int i = 0; i < b.n; i++) buf[a.n + i] = b.a[i];
    Value v = {EI_LIST, 0, 0}; v.n = a.n + b.n; v.a = buf; return v;
}
static Value ei_keys(Value m) {
    if (m.tag != EI_MAP) ei_die("keys expects a map");
    Value v = {EI_LIST, 0, 0}; v.n = m.n; v.a = _ei_dup(m.ka, m.n); return v;
}
static Value ei_values(Value m) {
    if (m.tag != EI_MAP) ei_die("values expects a map");
    Value v = {EI_LIST, 0, 0}; v.n = m.n; v.a = _ei_dup(m.a, m.n); return v;
}

/* --- string builtins (char-indexed, semantics matching the VM) --- */
static const char *_ei_cs(Value s) { return s.s ? s.s : ""; }
static Value ei_substring(Value s, Value a, Value b) {
    if (s.tag != EI_STR) ei_die("substring expects a string");
    long n = (long)strlen(_ei_cs(s));
    long lo = a.i < 0 ? 0 : (a.i > n ? n : a.i);
    long hi = b.i < lo ? lo : (b.i > n ? n : b.i);
    long len = hi - lo;
    char *buf = (char *)malloc(len + 1); memcpy(buf, _ei_cs(s) + lo, len); buf[len] = 0;
    return ei_str(buf);
}
static Value ei_index_of(Value s, Value sub) {
    const char *a = _ei_cs(s); const char *p = strstr(a, _ei_cs(sub));
    return ei_int(p ? (long)(p - a) : -1);
}
static Value ei_contains(Value s, Value sub)     { return ei_bool(strstr(_ei_cs(s), _ei_cs(sub)) != 0); }
static Value ei_starts_with(Value s, Value pre)  { return ei_bool(strncmp(_ei_cs(s), _ei_cs(pre), strlen(_ei_cs(pre))) == 0); }
static Value ei_ends_with(Value s, Value suf) {
    const char *a = _ei_cs(s), *b = _ei_cs(suf); size_t la = strlen(a), lb = strlen(b);
    return ei_bool(lb <= la && strcmp(a + la - lb, b) == 0);
}
static Value ei_to_upper(Value s) {
    const char *a = _ei_cs(s); size_t n = strlen(a); char *buf = (char *)malloc(n + 1);
    for (size_t i = 0; i < n; i++) buf[i] = (a[i] >= 'a' && a[i] <= 'z') ? a[i] - 32 : a[i];
    buf[n] = 0; return ei_str(buf);
}
static Value ei_to_lower(Value s) {
    const char *a = _ei_cs(s); size_t n = strlen(a); char *buf = (char *)malloc(n + 1);
    for (size_t i = 0; i < n; i++) buf[i] = (a[i] >= 'A' && a[i] <= 'Z') ? a[i] + 32 : a[i];
    buf[n] = 0; return ei_str(buf);
}
static int _ei_isspace(char c) { return c == ' ' || c == '\t' || c == '\n' || c == '\r'; }
static Value ei_trim(Value s) {
    const char *a = _ei_cs(s); size_t n = strlen(a), lo = 0, hi = n;
    while (lo < hi && _ei_isspace(a[lo])) lo++;
    while (hi > lo && _ei_isspace(a[hi - 1])) hi--;
    size_t len = hi - lo; char *buf = (char *)malloc(len + 1); memcpy(buf, a + lo, len); buf[len] = 0;
    return ei_str(buf);
}
static Value ei_replace(Value s, Value from, Value to) {
    const char *a = _ei_cs(s), *f = _ei_cs(from), *t = _ei_cs(to);
    size_t lf = strlen(f); if (lf == 0) return ei_str(a);
    size_t lt = strlen(t), cnt = 0; const char *p = a, *q;
    while ((q = strstr(p, f))) { cnt++; p = q + lf; }
    char *buf = (char *)malloc(strlen(a) + cnt * (lt > lf ? lt - lf : 0) + 1), *out = buf;
    p = a;
    while ((q = strstr(p, f))) { memcpy(out, p, q - p); out += q - p; memcpy(out, t, lt); out += lt; p = q + lf; }
    strcpy(out, p); return ei_str(buf);
}
static Value ei_split(Value s, Value sep) {
    const char *a = _ei_cs(s), *sp = _ei_cs(sep); size_t ls = strlen(sp);
    if (ls == 0) { Value one[1] = {s}; return ei_list(one, 1); }
    int parts = 1; const char *p = a, *q;
    while ((q = strstr(p, sp))) { parts++; p = q + ls; }
    Value *arr = (Value *)malloc(sizeof(Value) * parts); int idx = 0; p = a;
    while ((q = strstr(p, sp))) {
        size_t len = q - p; char *buf = (char *)malloc(len + 1); memcpy(buf, p, len); buf[len] = 0;
        arr[idx++] = ei_str(buf); p = q + ls;
    }
    { size_t len = strlen(p); char *buf = (char *)malloc(len + 1); memcpy(buf, p, len); buf[len] = 0; arr[idx++] = ei_str(buf); }
    Value v = {EI_LIST, 0, 0}; v.n = parts; v.a = arr; return v;
}

/* fetch<src> — read an untrusted external value, sourced from $EIDOS_FETCH_<src>
 * (empty string if unset). The native analogue of the VM's `sources` channel. */
static Value ei_fetch(const char *src) {
    char key[128];
    snprintf(key, sizeof key, "EIDOS_FETCH_%s", src);
    const char *v = getenv(key);
    return ei_str(v ? v : "");
}

/* Runtime extract domain-clamp: untrusted `v` must conform to a closed type's
 * finite domain, else it is rejected here (defense in depth, exactly as the VM). */
static Value ei_extract(Value v, const char *const *domain, int n) {
    const char *got = (v.tag == EI_ENUM || v.tag == EI_STR) ? v.s : 0;
    if (got)
        for (int i = 0; i < n; i++)
            if (strcmp(got, domain[i]) == 0) return ei_enum(domain[i]);
    ei_die("extract: value outside the closed-type domain (untrusted input did not conform)");
    return ei_unit();
}

/* ---- typed (recursive) extract: sound closed-type validation WITH payloads ----
 * A closed type is described by a table of variants; each variant names its head
 * and the closed types of its payloads. Untrusted input is a string of the form
 *     Head             (nullary)
 *     Head(a, b, ...)  (payloads, each itself a closed-type value, recursively)
 * `ei_extract_typed` parses that string and validates EVERY level against the type,
 * rejecting (exit 3) any head or payload outside its domain — so a tainted payload
 * can never be laundered through as a trusted value. Payload-free types still use
 * the flat `ei_extract` above; this path is emitted only for types with payloads. */
typedef struct EiType EiType;
typedef struct EiVariant {
    const char *name;
    int arity;
    const EiType *const *args;   /* `arity` payload types, in order */
} EiVariant;
struct EiType { int nv; const EiVariant *vs; };

static const char *_ei_ws(const char *p) {
    while (*p == ' ' || *p == '\t' || *p == '\n' || *p == '\r') p++;
    return p;
}
static Value _ei_parse_typed(const char **pp, const EiType *t) {
    const char *p = _ei_ws(*pp);
    const char *start = p;
    while ((*p >= 'A' && *p <= 'Z') || (*p >= 'a' && *p <= 'z') ||
           (*p >= '0' && *p <= '9') || *p == '_') p++;
    int hlen = (int)(p - start);
    if (hlen == 0) ei_die("extract: expected a variant name (untrusted input did not conform)");
    const EiVariant *var = 0;
    for (int i = 0; i < t->nv; i++)
        if ((int)strlen(t->vs[i].name) == hlen && strncmp(t->vs[i].name, start, hlen) == 0) { var = &t->vs[i]; break; }
    if (!var) ei_die("extract: value outside the closed-type domain (untrusted input did not conform)");
    p = _ei_ws(p);
    if (var->arity == 0) {
        if (*p == '(') ei_die("extract: nullary variant given a payload (untrusted input did not conform)");
        *pp = p;
        return ei_enum(var->name);
    }
    if (*p != '(') ei_die("extract: variant missing its payload (untrusted input did not conform)");
    p++;
    Value *args = (Value *)malloc(sizeof(Value) * var->arity);
    for (int i = 0; i < var->arity; i++) {
        if (i > 0) {
            p = _ei_ws(p);
            if (*p != ',') ei_die("extract: wrong payload count (untrusted input did not conform)");
            p++;
        }
        args[i] = _ei_parse_typed(&p, var->args[i]);
    }
    p = _ei_ws(p);
    if (*p != ')') ei_die("extract: wrong payload count (untrusted input did not conform)");
    p++;
    *pp = p;
    Value v = ei_enumv(var->name, args, var->arity);
    free(args);
    return v;
}
static Value ei_extract_typed(Value v, const EiType *t) {
    const char *s = (v.tag == EI_STR || v.tag == EI_ENUM) ? v.s : 0;
    if (!s) ei_die("extract: value outside the closed-type domain (untrusted input did not conform)");
    const char *p = s;
    Value out = _ei_parse_typed(&p, t);
    p = _ei_ws(p);
    if (*p != '\0') ei_die("extract: trailing input after value (untrusted input did not conform)");
    return out;
}

/* --- I/O effects (for the self-hosted toolchain running natively) --- */
static Value ei_read_file(const char *path) {
    FILE *f = fopen(path, "rb");
    if (!f) return ei_unit();                        /* not found -> unit */
    fseek(f, 0, SEEK_END); long n = ftell(f); fseek(f, 0, SEEK_SET);
    char *buf = (char *)malloc(n + 1);
    if (!buf || (long)fread(buf, 1, n, f) != n) { fclose(f); ei_die("read error"); }
    buf[n] = 0; fclose(f); return ei_str(buf);
}
/* loadSource(name): "input.eide" -> the file named by $EIDOS_INPUT; otherwise
 * search $EIDOS_MODPATH (colon-separated dirs) then the cwd for <name>.eide. Each
 * search directory is walked RECURSIVELY (non-hidden subdirs, depth-capped), so a
 * project can organize its modules into folders — src/domain/, src/endpoints/, … —
 * and `import market` still resolves. A direct hit in a directory always wins over
 * one in a subdirectory, so a flat layout resolves exactly as it did before. */
static Value _ei_find_rec(const char *dir, const char *nm, int depth) {
    char buf[4096];
    snprintf(buf, sizeof buf, "%s/%s.eide", dir, nm);
    Value v = ei_read_file(buf);            /* direct hit wins */
    if (v.tag == EI_STR) return v;
    if (depth <= 0) return ei_unit();
    DIR *d = opendir(dir);
    if (!d) return ei_unit();
    struct dirent *e;
    while ((e = readdir(d))) {
        if (e->d_name[0] == '.') continue;  /* skip ., .., and hidden dirs (.git, …) */
        char sub[4096];
        snprintf(sub, sizeof sub, "%s/%s", dir, e->d_name);
        struct stat st;
        if (stat(sub, &st) == 0 && S_ISDIR(st.st_mode)) {
            Value r = _ei_find_rec(sub, nm, depth - 1);
            if (r.tag == EI_STR) { closedir(d); return r; }
        }
    }
    closedir(d);
    return ei_unit();
}
static Value ei_loadSource(Value name) {
    const char *nm = _ei_cs(name);
    if (strcmp(nm, "input.eide") == 0) {
        const char *ip = getenv("EIDOS_INPUT");
        if (ip) { Value v = ei_read_file(ip); if (v.tag == EI_STR) return v; }
        ei_die("loadSource: $EIDOS_INPUT unset or unreadable");
    }
    const char *path = getenv("EIDOS_MODPATH");
    if (path) {
        const char *p = path;
        while (*p) {
            const char *colon = strchr(p, ':');
            int len = colon ? (int)(colon - p) : (int)strlen(p);
            char dir[2048]; snprintf(dir, sizeof dir, "%.*s", len, p);
            Value v = _ei_find_rec(dir, nm, 32); if (v.tag == EI_STR) return v;
            if (!colon) break; p = colon + 1;
        }
    }
    Value v = _ei_find_rec(".", nm, 32); if (v.tag == EI_STR) return v;
    ei_die("loadSource: module not found"); return ei_unit();
}

/* runCmd(cmd): run a shell command, returning its stdout. A powerful effect used
 * by the package manager to fetch git/registry dependencies (git, curl, tar). */
static Value ei_runCmd(Value cmd) {
    FILE *p = popen(_ei_cs(cmd), "r");
    if (!p) ei_die("runCmd: cannot spawn command");
    char *buf = (char *)malloc(4096); size_t cap = 4096, len = 0, n;
    char chunk[2048];
    while ((n = fread(chunk, 1, sizeof chunk, p)) > 0) {
        if (len + n + 1 > cap) { cap = (len + n + 1) * 2; buf = (char *)realloc(buf, cap); }
        memcpy(buf + len, chunk, n); len += n;
    }
    buf[len] = 0; pclose(p);
    return ei_str(buf);
}
/* getEnv(name): the environment variable's value, or "" if unset. */
static Value ei_getEnv(Value name) {
    const char *v = getenv(_ei_cs(name));
    return ei_str(v ? v : "");
}
/* readPath(path): read an arbitrary file's contents, or "" if absent. */
static Value ei_readPath(Value path) {
    Value v = ei_read_file(_ei_cs(path));
    return v.tag == EI_STR ? v : ei_str("");
}
/* writeFile(path, content): write a file (creating/truncating). Returns unit.
 * A real effect (unlike the trace effects) — used to build the package manager. */
static Value ei_writeFile(Value path, Value content) {
    FILE *f = fopen(_ei_cs(path), "wb");
    if (!f) ei_die("writeFile: cannot open path");
    const char *c = _ei_cs(content);
    if (fwrite(c, 1, strlen(c), f) != strlen(c)) { fclose(f); ei_die("writeFile: write error"); }
    fclose(f); return ei_unit();
}
/* listDir(path): a list of entry names (excluding "." and ".."), or empty. */
static Value ei_listDir(Value path) {
    DIR *d = opendir(_ei_cs(path));
    if (!d) return ei_list(0, 0);
    Value *arr = 0; int n = 0, cap = 0;
    struct dirent *e;
    while ((e = readdir(d))) {
        if (strcmp(e->d_name, ".") == 0 || strcmp(e->d_name, "..") == 0) continue;
        if (n == cap) { cap = cap ? cap * 2 : 8; arr = (Value *)realloc(arr, sizeof(Value) * cap); }
        char *nm = (char *)malloc(strlen(e->d_name) + 1); strcpy(nm, e->d_name);
        arr[n++] = ei_str(nm);
    }
    closedir(d);
    Value v = {EI_LIST, 0, 0}; v.n = n; v.a = arr; return v;
}
/* makeDir(path): create a directory (idempotent; parents must exist). */
static Value ei_makeDir(Value path) {
    mkdir(_ei_cs(path), 0755);   /* ignore EEXIST */
    return ei_unit();
}
/* fileExists(path): true if the path is readable. */
static Value ei_fileExists(Value path) {
    FILE *f = fopen(_ei_cs(path), "rb");
    if (f) { fclose(f); return ei_bool(1); }
    return ei_bool(0);
}

/* Effect trace, byte-identical to the Rust VM's: {"trace":[["emit",[42]], ...]}.
 * Buffered and flushed only by ei_trace_end, so a mid-run fault (e.g. a rejected
 * extract calling ei_die) leaves stdout empty — matching the VM, which prints a
 * trace only on a successful run. */
static char *_ei_buf = 0;
static size_t _ei_len = 0, _ei_cap = 0;
static int _ei_first = 1;
static void _ei_puts(const char *s) {
    size_t n = strlen(s);
    if (_ei_len + n + 1 > _ei_cap) {
        _ei_cap = (_ei_len + n + 1) * 2 + 64;
        _ei_buf = (char *)realloc(_ei_buf, _ei_cap);
        if (!_ei_buf) ei_die("out of memory");
    }
    memcpy(_ei_buf + _ei_len, s, n);
    _ei_len += n;
    _ei_buf[_ei_len] = 0;
}
static void _ei_put_str(const char *s) {   /* JSON-escaped string content */
    _ei_puts("\"");
    for (const char *p = s ? s : ""; *p; p++) {
        if (*p == '"' || *p == '\\') { char e[3] = {'\\', *p, 0}; _ei_puts(e); }
        else { char c[2] = {*p, 0}; _ei_puts(c); }
    }
    _ei_puts("\"");
}
static void _ei_put_value(Value v) {
    char tmp[64];
    switch (v.tag) {
        case EI_INT:  snprintf(tmp, sizeof tmp, "%ld", v.i); _ei_puts(tmp); break;
        case EI_DEC:  _ei_puts(_ei_dec_str(v.i, tmp)); break;
        case EI_BOOL: _ei_puts(v.i ? "true" : "false"); break;
        case EI_STR:  _ei_put_str(v.s); break;
        case EI_ENUM:
            if (v.n == 0) { _ei_put_str(v.s); }   /* nullary variant -> its tag string */
            else {
                _ei_puts("{\"$enum\":"); _ei_put_str(v.s); _ei_puts(",\"payloads\":[");
                for (int i = 0; i < v.n; i++) { if (i) _ei_puts(","); _ei_put_value(v.a[i]); }
                _ei_puts("]}");
            }
            break;
        case EI_LIST:
            _ei_puts("[");
            for (int i = 0; i < v.n; i++) { if (i) _ei_puts(","); _ei_put_value(v.a[i]); }
            _ei_puts("]");
            break;
        case EI_REC:
            _ei_puts("{");
            for (int i = 0; i < v.n; i++) { if (i) _ei_puts(","); _ei_put_str(v.fnames[i]); _ei_puts(":"); _ei_put_value(v.a[i]); }
            _ei_puts("}");
            break;
        case EI_MAP:
            _ei_puts("{");
            for (int i = 0; i < v.n; i++) { if (i) _ei_puts(","); _ei_put_value(v.ka[i]); _ei_puts(":"); _ei_put_value(v.a[i]); }
            _ei_puts("}");
            break;
        case EI_FN:
            _ei_puts("{\"$fn\":"); _ei_put_str(v.s); _ei_puts("}");
            break;
        default: _ei_puts("null");
    }
}
/* Raw mode ($EIDOS_RAW_EMIT): a single `emit("...")` prints its string straight to
 * stdout and no trace is produced — so a compiled compiler emits raw C. */
static int _ei_raw_mode(void) { static int r = -1; if (r < 0) r = getenv("EIDOS_RAW_EMIT") ? 1 : 0; return r; }
static void ei_trace_start(void) { if (_ei_raw_mode()) return; _ei_puts("{\"trace\":["); _ei_first = 1; }
static void ei_effect(const char *name, int argc, Value *argv) {
    if (_ei_raw_mode()) {
        if (strcmp(name, "emit") == 0 && argc == 1 && argv[0].tag == EI_STR) fputs(argv[0].s, stdout);
        return;
    }
    if (!_ei_first) _ei_puts(",");
    _ei_first = 0;
    _ei_puts("["); _ei_put_str(name); _ei_puts(",[");
    for (int i = 0; i < argc; i++) { if (i) _ei_puts(","); _ei_put_value(argv[i]); }
    _ei_puts("]]");
}
static void ei_trace_end(void) { if (_ei_raw_mode()) return; _ei_puts("]}"); fputs(_ei_buf, stdout); fputc('\n', stdout); }

/* Run the program body on a thread with a 1 GB stack: Eidos functions recurse in
 * C, and a large program (e.g. the compiler compiling its own source) nests
 * deeply enough to overflow the default ~8 MB stack. Mirrors the Rust VM. */
static void (*_ei_body_fn)(void);
static void *_ei_body_entry(void *arg) { (void)arg; _ei_body_fn(); return 0; }
static void ei_run_big_stack(void (*body)(void)) {
    _ei_body_fn = body;
    pthread_attr_t attr; pthread_attr_init(&attr);
    if (pthread_attr_setstacksize(&attr, (size_t)1024 * 1024 * 1024) != 0) { body(); return; }
    pthread_t t;
    if (pthread_create(&t, &attr, _ei_body_entry, 0) != 0) { body(); return; }  /* fallback: inline */
    pthread_join(t, 0);
    pthread_attr_destroy(&attr);
}

#endif /* EIDOS_RT_H */
