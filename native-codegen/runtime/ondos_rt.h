/* ondos_rt.h — the minimal C runtime shim for natively-compiled Ondos programs.
 *
 * This is the ONLY non-Ondos code a compiled program links against: a tagged
 * value type, the arithmetic the VM implements, the runtime extract domain-clamp
 * (defense in depth — the same check the Rust VM does), and the effect-trace
 * printer that emits the exact `{"trace":[["name",[args]]]}` shape the Rust VM
 * produces, so a native binary is differential-checkable against the VM.
 *
 * Everything ABOVE this shim (the program logic, and eventually the compiler and
 * checker themselves) is generated from Ondos — this ~100-line header is what
 * replaces the ~2000-line Rust interpreter.
 */
#ifndef ONDOS_RT_H
#define ONDOS_RT_H
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <dirent.h>
#include <sys/stat.h>

enum { ON_INT, ON_STR, ON_BOOL, ON_UNIT, ON_ENUM, ON_LIST, ON_REC, ON_MAP, ON_FN, ON_DEC };
typedef struct Value Value;
struct Value {
    int tag;
    long i;               /* ON_INT / ON_BOOL */
    const char *s;        /* ON_STR content / ON_ENUM tag / ON_FN name */
    int n;                /* element / field / payload / entry count */
    Value *a;             /* LIST elems, ENUM payloads, REC field values, MAP values */
    Value *ka;            /* MAP keys */
    const char **fnames;  /* REC field names */
    void *fp;             /* ON_FN function pointer (uniform ABI: Value(*)(const Value*)) */
};

/* Scalars — the omitted compound fields (n/a/ka/fnames) zero-initialize. */
static inline Value on_int(long i)        { Value v = {ON_INT,  i, 0}; return v; }
/* Fixed-point decimal, scale 4: `.i` holds the value in ten-thousandths (10.50 -> 105000). */
static inline Value on_dec(long scaled)   { Value v = {ON_DEC,  scaled, 0}; return v; }
static const char *_on_dec_str(long scaled, char *buf) {
    int neg = scaled < 0;
    unsigned long m = neg ? (unsigned long)(-(unsigned long)scaled) : (unsigned long)scaled;
    long ip = (long)(m / 10000UL), fp = (long)(m % 10000UL);
    char frac[8]; snprintf(frac, sizeof frac, "%04ld", fp);
    int fl = 4; while (fl > 0 && frac[fl - 1] == '0') fl--; frac[fl] = 0;
    if (fl == 0) snprintf(buf, 32, "%s%ld", neg ? "-" : "", ip);
    else snprintf(buf, 32, "%s%ld.%s", neg ? "-" : "", ip, frac);
    return buf;
}
static inline Value on_str(const char *s) { Value v = {ON_STR,  0, s}; return v; }
static inline Value on_bool(int b)        { Value v = {ON_BOOL, b, 0}; return v; }
static inline Value on_unit(void)         { Value v = {ON_UNIT, 0, 0}; return v; }
static inline Value on_enum(const char *tag) { Value v = {ON_ENUM, 0, tag}; return v; }
/* First-class function value: carries the name (for tracing) and the pointer.
 * All generated functions share the uniform ABI `Value f(const Value *argv)`. */
static inline Value on_fn(const char *name, void *fp) { Value v = {ON_FN, 0, name}; v.fp = fp; return v; }
static Value on_call(Value f, const Value *argv, int argc) {
    (void)argc;
    if (f.tag != ON_FN) { fprintf(stderr, "ondos: indirect call of a non-function value\n"); exit(3); }
    return ((Value (*)(const Value *))f.fp)(argv);
}

static void on_die(const char *msg) { fprintf(stderr, "ondos: %s\n", msg); exit(3); }

/* Stringify a value the way the VM's polymorphic `+` does (pystr): ints become
 * their decimal text, so `"" + 42` == "42" (used pervasively for int->string). */
static const char *_on_pystr(Value v, char *tmp) {
    switch (v.tag) {
        case ON_STR:
        case ON_ENUM: return v.s ? v.s : "";
        case ON_INT:  snprintf(tmp, 32, "%ld", v.i); return tmp;
        case ON_DEC:  return _on_dec_str(v.i, tmp);
        case ON_BOOL: return v.i ? "true" : "false";
        default:      return "";
    }
}
/* Arithmetic mirrors the VM: int ops on ints; `+` falls back to string concat. */
static Value on_add(Value a, Value b) {
    if (a.tag == ON_INT && b.tag == ON_INT) return on_int(a.i + b.i);
    if (a.tag == ON_DEC && b.tag == ON_DEC) return on_dec(a.i + b.i);
    char ta[32], tb[32];
    const char *l = _on_pystr(a, ta), *r = _on_pystr(b, tb);
    char *buf = (char *)malloc(strlen(l) + strlen(r) + 1);
    if (!buf) on_die("out of memory");
    strcpy(buf, l); strcat(buf, r);
    return on_str(buf);
}
static Value on_sub(Value a, Value b) {
    if (a.tag == ON_INT && b.tag == ON_INT) return on_int(a.i - b.i);
    if (a.tag == ON_DEC && b.tag == ON_DEC) return on_dec(a.i - b.i);
    on_die("'-' requires int or decimal operands"); return on_unit();
}
static Value on_mul(Value a, Value b) {
    if (a.tag == ON_INT && b.tag == ON_INT) return on_int(a.i * b.i);
    if (a.tag == ON_DEC && b.tag == ON_DEC) {
        __int128 p = (__int128)a.i * b.i; int sign = p < 0 ? -1 : 1;
        __int128 P = p < 0 ? -p : p, D = 10000, q = P / D, r = P % D;
        if (r * 2 > D || (r * 2 == D && (q & 1))) q += 1;
        return on_dec((long)(sign * (long)q));
    }
    on_die("'*' requires int or decimal operands"); return on_unit();
}
static Value on_div(Value a, Value b) {
    if (a.tag == ON_DEC && b.tag == ON_DEC) {
        if (b.i == 0) on_die("decimal division by zero");
        __int128 num = (__int128)a.i * 10000, den = (__int128)b.i;
        int sign = ((num < 0) ^ (den < 0)) ? -1 : 1;
        __int128 N = num < 0 ? -num : num, Dn = den < 0 ? -den : den;
        __int128 q = N / Dn, r = N % Dn;
        if (r * 2 > Dn || (r * 2 == Dn && (q & 1))) q += 1;
        return on_dec((long)(sign * (long)q));
    }
    on_die("'/' requires decimal operands"); return on_unit();
}
static int on_truthy(Value v) {
    return (v.tag == ON_BOOL) ? (int)v.i : ((v.tag == ON_INT || v.tag == ON_DEC) ? v.i != 0 : 1);
}

/* Comparisons mirror the VM: == / != on any value; ordering on two ints
 * (numeric) or two strings/enums (lexicographic). */
static int on_val_eq(Value a, Value b) {
    if (a.tag != b.tag) return 0;
    switch (a.tag) {
        case ON_INT:
        case ON_DEC:
        case ON_BOOL: return a.i == b.i;
        case ON_STR:
        case ON_ENUM: return strcmp(a.s ? a.s : "", b.s ? b.s : "") == 0;
        case ON_UNIT: return 1;
        case ON_FN:   return a.fp == b.fp;
        default:      return 0;
    }
}
static int on_cmp(Value a, Value b) {
    if (a.tag == ON_INT && b.tag == ON_INT) return a.i < b.i ? -1 : (a.i > b.i ? 1 : 0);
    if (a.tag == ON_DEC && b.tag == ON_DEC) return a.i < b.i ? -1 : (a.i > b.i ? 1 : 0);
    if ((a.tag == ON_STR || a.tag == ON_ENUM) && (b.tag == ON_STR || b.tag == ON_ENUM)) {
        int c = strcmp(a.s ? a.s : "", b.s ? b.s : ""); return c < 0 ? -1 : (c > 0 ? 1 : 0);
    }
    on_die("comparison requires two ints or two strings"); return 0;
}
static Value on_eq(Value a, Value b) { return on_bool(on_val_eq(a, b)); }
static Value on_ne(Value a, Value b) { return on_bool(!on_val_eq(a, b)); }
static Value on_lt(Value a, Value b) { return on_bool(on_cmp(a, b) <  0); }
static Value on_le(Value a, Value b) { return on_bool(on_cmp(a, b) <= 0); }
static Value on_gt(Value a, Value b) { return on_bool(on_cmp(a, b) >  0); }
static Value on_ge(Value a, Value b) { return on_bool(on_cmp(a, b) >= 0); }

/* --- compound values (heap-backed; arena-style: allocations are not freed, which
 * is fine for terminating programs — a collector is a later refinement) --- */
static Value *_on_dup(const Value *src, int n) {
    if (!n) return 0;
    Value *p = (Value *)malloc(sizeof(Value) * n);
    if (!p) on_die("out of memory");
    for (int i = 0; i < n; i++) p[i] = src[i];
    return p;
}
static Value on_list(const Value *elems, int n) {
    Value v = {ON_LIST, 0, 0}; v.n = n; v.a = _on_dup(elems, n); return v;
}
static Value on_enumv(const char *tag, const Value *payloads, int n) {
    Value v = {ON_ENUM, 0, tag}; v.n = n; v.a = _on_dup(payloads, n); return v;
}
static Value on_rec(const char *const *fnames, const Value *vals, int n) {
    Value v = {ON_REC, 0, 0}; v.n = n; v.a = _on_dup(vals, n);
    if (n) { v.fnames = (const char **)malloc(sizeof(char *) * n);
             for (int i = 0; i < n; i++) v.fnames[i] = fnames[i]; }
    return v;
}
static Value on_map(const Value *keys, const Value *vals, int n) {
    Value v = {ON_MAP, 0, 0}; v.n = n; v.a = _on_dup(vals, n); v.ka = _on_dup(keys, n); return v;
}
static Value on_field(Value r, const char *name) {
    if (r.tag == ON_REC)
        for (int i = 0; i < r.n; i++)
            if (strcmp(r.fnames[i], name) == 0) return r.a[i];
    on_die("no such record field"); return on_unit();
}
static Value on_index(Value c, Value k) {
    if (c.tag == ON_LIST) {
        if (k.tag != ON_INT) on_die("list index must be an int");
        if (k.i < 0 || k.i >= c.n) on_die("list index out of range");
        return c.a[(int)k.i];
    }
    if (c.tag == ON_MAP) {
        for (int i = 0; i < c.n; i++) if (on_val_eq(c.ka[i], k)) return c.a[i];
        on_die("map key not found");
    }
    on_die("only lists and maps can be indexed"); return on_unit();
}
static const char *on_enum_tag(Value v) {
    if (v.tag == ON_ENUM) return v.s ? v.s : "";
    on_die("match scrutinee is not an enum value"); return "";
}
static Value on_payload(Value v, int idx) {
    if (v.tag == ON_ENUM && idx >= 0 && idx < v.n) return v.a[idx];
    on_die("enum payload out of range"); return on_unit();
}

/* --- a starter set of builtins (grown as Phase 2b proceeds) --- */
static Value on_len(Value v) {
    if (v.tag == ON_LIST || v.tag == ON_MAP) return on_int(v.n);
    if (v.tag == ON_STR) return on_int((long)strlen(v.s ? v.s : ""));
    on_die("len expects a list, map, or string"); return on_unit();
}
/* A GROWABLE list buffer carries a [cap][used] header just before its element data;
 * `used` is the shared high-water mark across every Value that shares the buffer.
 * `list.i == 1` flags such a buffer; plain buffers (from on_list/concat/keys/…) are
 * `i == 0` and header-less (treated as immutable). */
static Value *_lbuf(long cap, long used) {
    char *base = (char *)malloc(2 * sizeof(long) + (size_t)cap * sizeof(Value));
    if (!base) on_die("out of memory");
    long *h = (long *)base; h[0] = cap; h[1] = used;
    return (Value *)(base + 2 * sizeof(long));
}
#define _LCAP(a)  (((long *)(a))[-2])
#define _LUSED(a) (((long *)(a))[-1])
/* Amortized-O(1) append. If `list` is the TIP of a growable buffer with room
 * (its length equals the buffer's high-water mark), extend in place. Otherwise —
 * a plain buffer, a STALE alias (someone else already appended past us), or full —
 * copy into a fresh growable buffer. The high-water mark keeps aliased appends
 * correct: `a = append(xs,1); b = append(xs,2)` gives a=[…,1], b=[…,2], never a shared
 * clobber. This turns building a list of N from O(N^2) allocation down to O(N). */
static Value on_append(Value list, Value x) {
    if (list.tag != ON_LIST) on_die("append expects a list");
    if (list.i == 1) {
        long cap = _LCAP(list.a), used = _LUSED(list.a);
        if ((long)list.n == used && used < cap) {
            list.a[used] = x; _LUSED(list.a) = used + 1;
            list.n = (int)(used + 1); return list;
        }
    }
    long ncap = list.n < 4 ? 8 : (long)list.n * 2;
    Value *buf = _lbuf(ncap, (long)list.n + 1);
    for (int i = 0; i < list.n; i++) buf[i] = list.a[i];
    buf[list.n] = x;
    Value v = {ON_LIST, 1, 0}; v.n = list.n + 1; v.a = buf; return v;
}
static Value on_has_key(Value m, Value k) {
    if (m.tag != ON_MAP) on_die("has_key expects a map");
    for (int i = 0; i < m.n; i++) if (on_val_eq(m.ka[i], k)) return on_bool(1);
    return on_bool(0);
}
static Value on_get_or(Value m, Value k, Value dflt) {
    if (m.tag != ON_MAP) on_die("get_or expects a map");
    for (int i = 0; i < m.n; i++) if (on_val_eq(m.ka[i], k)) return m.a[i];
    return dflt;
}
static Value on_to_dec(Value x) { if (x.tag == ON_INT) return on_dec(x.i * 10000); if (x.tag == ON_DEC) return x; on_die("to_dec expects an int"); return on_unit(); }
static Value on_to_int(Value x) { if (x.tag == ON_DEC) return on_int(x.i / 10000); if (x.tag == ON_INT) return x; on_die("to_int expects an int or decimal"); return on_unit(); }
static Value on_abs(Value x) { if (x.tag != ON_INT) on_die("abs expects an int"); return on_int(x.i < 0 ? -x.i : x.i); }
static Value on_min(Value a, Value b) { if (a.tag != ON_INT || b.tag != ON_INT) on_die("min expects ints"); return on_int(a.i < b.i ? a.i : b.i); }
static Value on_max(Value a, Value b) { if (a.tag != ON_INT || b.tag != ON_INT) on_die("max expects ints"); return on_int(a.i > b.i ? a.i : b.i); }
static Value on_mod(Value a, Value b) {
    if (a.tag != ON_INT || b.tag != ON_INT) on_die("mod expects ints");
    if (b.i == 0) on_die("mod by zero");
    long m = a.i % b.i; if (m != 0 && ((m < 0) != (b.i < 0))) m += b.i;   /* Python-style */
    return on_int(m);
}
static Value on_concat(Value a, Value b) {
    if (a.tag != ON_LIST || b.tag != ON_LIST) on_die("concat expects two lists");
    Value *buf = (Value *)malloc(sizeof(Value) * (a.n + b.n));
    for (int i = 0; i < a.n; i++) buf[i] = a.a[i];
    for (int i = 0; i < b.n; i++) buf[a.n + i] = b.a[i];
    Value v = {ON_LIST, 0, 0}; v.n = a.n + b.n; v.a = buf; return v;
}
static Value on_keys(Value m) {
    if (m.tag != ON_MAP) on_die("keys expects a map");
    Value v = {ON_LIST, 0, 0}; v.n = m.n; v.a = _on_dup(m.ka, m.n); return v;
}
static Value on_values(Value m) {
    if (m.tag != ON_MAP) on_die("values expects a map");
    Value v = {ON_LIST, 0, 0}; v.n = m.n; v.a = _on_dup(m.a, m.n); return v;
}

/* --- string builtins (char-indexed, semantics matching the VM) --- */
static const char *_on_cs(Value s) { return s.s ? s.s : ""; }
static Value on_substring(Value s, Value a, Value b) {
    if (s.tag != ON_STR) on_die("substring expects a string");
    long n = (long)strlen(_on_cs(s));
    long lo = a.i < 0 ? 0 : (a.i > n ? n : a.i);
    long hi = b.i < lo ? lo : (b.i > n ? n : b.i);
    long len = hi - lo;
    char *buf = (char *)malloc(len + 1); memcpy(buf, _on_cs(s) + lo, len); buf[len] = 0;
    return on_str(buf);
}
static Value on_index_of(Value s, Value sub) {
    const char *a = _on_cs(s); const char *p = strstr(a, _on_cs(sub));
    return on_int(p ? (long)(p - a) : -1);
}
static Value on_contains(Value s, Value sub)     { return on_bool(strstr(_on_cs(s), _on_cs(sub)) != 0); }
static Value on_starts_with(Value s, Value pre)  { return on_bool(strncmp(_on_cs(s), _on_cs(pre), strlen(_on_cs(pre))) == 0); }
static Value on_ends_with(Value s, Value suf) {
    const char *a = _on_cs(s), *b = _on_cs(suf); size_t la = strlen(a), lb = strlen(b);
    return on_bool(lb <= la && strcmp(a + la - lb, b) == 0);
}
static Value on_to_upper(Value s) {
    const char *a = _on_cs(s); size_t n = strlen(a); char *buf = (char *)malloc(n + 1);
    for (size_t i = 0; i < n; i++) buf[i] = (a[i] >= 'a' && a[i] <= 'z') ? a[i] - 32 : a[i];
    buf[n] = 0; return on_str(buf);
}
static Value on_to_lower(Value s) {
    const char *a = _on_cs(s); size_t n = strlen(a); char *buf = (char *)malloc(n + 1);
    for (size_t i = 0; i < n; i++) buf[i] = (a[i] >= 'A' && a[i] <= 'Z') ? a[i] + 32 : a[i];
    buf[n] = 0; return on_str(buf);
}
static int _on_isspace(char c) { return c == ' ' || c == '\t' || c == '\n' || c == '\r'; }
static Value on_trim(Value s) {
    const char *a = _on_cs(s); size_t n = strlen(a), lo = 0, hi = n;
    while (lo < hi && _on_isspace(a[lo])) lo++;
    while (hi > lo && _on_isspace(a[hi - 1])) hi--;
    size_t len = hi - lo; char *buf = (char *)malloc(len + 1); memcpy(buf, a + lo, len); buf[len] = 0;
    return on_str(buf);
}
static Value on_replace(Value s, Value from, Value to) {
    const char *a = _on_cs(s), *f = _on_cs(from), *t = _on_cs(to);
    size_t lf = strlen(f); if (lf == 0) return on_str(a);
    size_t lt = strlen(t), cnt = 0; const char *p = a, *q;
    while ((q = strstr(p, f))) { cnt++; p = q + lf; }
    char *buf = (char *)malloc(strlen(a) + cnt * (lt > lf ? lt - lf : 0) + 1), *out = buf;
    p = a;
    while ((q = strstr(p, f))) { memcpy(out, p, q - p); out += q - p; memcpy(out, t, lt); out += lt; p = q + lf; }
    strcpy(out, p); return on_str(buf);
}
static Value on_split(Value s, Value sep) {
    const char *a = _on_cs(s), *sp = _on_cs(sep); size_t ls = strlen(sp);
    if (ls == 0) { Value one[1] = {s}; return on_list(one, 1); }
    int parts = 1; const char *p = a, *q;
    while ((q = strstr(p, sp))) { parts++; p = q + ls; }
    Value *arr = (Value *)malloc(sizeof(Value) * parts); int idx = 0; p = a;
    while ((q = strstr(p, sp))) {
        size_t len = q - p; char *buf = (char *)malloc(len + 1); memcpy(buf, p, len); buf[len] = 0;
        arr[idx++] = on_str(buf); p = q + ls;
    }
    { size_t len = strlen(p); char *buf = (char *)malloc(len + 1); memcpy(buf, p, len); buf[len] = 0; arr[idx++] = on_str(buf); }
    Value v = {ON_LIST, 0, 0}; v.n = parts; v.a = arr; return v;
}

/* fetch<src> — read an untrusted external value, sourced from $ONDOS_FETCH_<src>
 * (empty string if unset). The native analogue of the VM's `sources` channel. */
static Value on_fetch(const char *src) {
    char key[128];
    snprintf(key, sizeof key, "ONDOS_FETCH_%s", src);
    const char *v = getenv(key);
    return on_str(v ? v : "");
}

/* Runtime extract domain-clamp: untrusted `v` must conform to a closed type's
 * finite domain, else it is rejected here (defense in depth, exactly as the VM). */
static Value on_extract(Value v, const char *const *domain, int n) {
    const char *got = (v.tag == ON_ENUM || v.tag == ON_STR) ? v.s : 0;
    if (got)
        for (int i = 0; i < n; i++)
            if (strcmp(got, domain[i]) == 0) return on_enum(domain[i]);
    on_die("extract: value outside the closed-type domain (untrusted input did not conform)");
    return on_unit();
}

/* ---- typed (recursive) extract: sound closed-type validation WITH payloads ----
 * A closed type is described by a table of variants; each variant names its head
 * and the closed types of its payloads. Untrusted input is a string of the form
 *     Head             (nullary)
 *     Head(a, b, ...)  (payloads, each itself a closed-type value, recursively)
 * `on_extract_typed` parses that string and validates EVERY level against the type,
 * rejecting (exit 3) any head or payload outside its domain — so a tainted payload
 * can never be laundered through as a trusted value. Payload-free types still use
 * the flat `on_extract` above; this path is emitted only for types with payloads. */
typedef struct OnType OnType;
typedef struct OnVariant {
    const char *name;
    int arity;
    const OnType *const *args;   /* `arity` payload types, in order */
} OnVariant;
struct OnType { int nv; const OnVariant *vs; };

static const char *_on_ws(const char *p) {
    while (*p == ' ' || *p == '\t' || *p == '\n' || *p == '\r') p++;
    return p;
}
static Value _on_parse_typed(const char **pp, const OnType *t) {
    const char *p = _on_ws(*pp);
    const char *start = p;
    while ((*p >= 'A' && *p <= 'Z') || (*p >= 'a' && *p <= 'z') ||
           (*p >= '0' && *p <= '9') || *p == '_') p++;
    int hlen = (int)(p - start);
    if (hlen == 0) on_die("extract: expected a variant name (untrusted input did not conform)");
    const OnVariant *var = 0;
    for (int i = 0; i < t->nv; i++)
        if ((int)strlen(t->vs[i].name) == hlen && strncmp(t->vs[i].name, start, hlen) == 0) { var = &t->vs[i]; break; }
    if (!var) on_die("extract: value outside the closed-type domain (untrusted input did not conform)");
    p = _on_ws(p);
    if (var->arity == 0) {
        if (*p == '(') on_die("extract: nullary variant given a payload (untrusted input did not conform)");
        *pp = p;
        return on_enum(var->name);
    }
    if (*p != '(') on_die("extract: variant missing its payload (untrusted input did not conform)");
    p++;
    Value *args = (Value *)malloc(sizeof(Value) * var->arity);
    for (int i = 0; i < var->arity; i++) {
        if (i > 0) {
            p = _on_ws(p);
            if (*p != ',') on_die("extract: wrong payload count (untrusted input did not conform)");
            p++;
        }
        args[i] = _on_parse_typed(&p, var->args[i]);
    }
    p = _on_ws(p);
    if (*p != ')') on_die("extract: wrong payload count (untrusted input did not conform)");
    p++;
    *pp = p;
    Value v = on_enumv(var->name, args, var->arity);
    free(args);
    return v;
}
static Value on_extract_typed(Value v, const OnType *t) {
    const char *s = (v.tag == ON_STR || v.tag == ON_ENUM) ? v.s : 0;
    if (!s) on_die("extract: value outside the closed-type domain (untrusted input did not conform)");
    const char *p = s;
    Value out = _on_parse_typed(&p, t);
    p = _on_ws(p);
    if (*p != '\0') on_die("extract: trailing input after value (untrusted input did not conform)");
    return out;
}

/* --- I/O effects (for the self-hosted toolchain running natively) --- */
static Value on_read_file(const char *path) {
    FILE *f = fopen(path, "rb");
    if (!f) return on_unit();                        /* not found -> unit */
    fseek(f, 0, SEEK_END); long n = ftell(f); fseek(f, 0, SEEK_SET);
    char *buf = (char *)malloc(n + 1);
    if (!buf || (long)fread(buf, 1, n, f) != n) { fclose(f); on_die("read error"); }
    buf[n] = 0; fclose(f); return on_str(buf);
}
/* loadSource(name): "input.wave" -> the file named by $ONDOS_INPUT; otherwise
 * search $ONDOS_MODPATH (colon-separated dirs) then the cwd for <name>.wave. `name`
 * may be a slash PATH (e.g. "domain/market"), which locates <dir>/domain/market.wave
 * within each search directory — so a project can nest its modules in folders while
 * imports name them by path. */
static Value on_try_ext(const char *dir, int dlen, const char *nm) {
    char buf[4096];
    snprintf(buf, sizeof buf, "%.*s/%s.wave", dlen, dir, nm);
    return on_read_file(buf);   /* ON_STR on hit, ON_UNIT on miss */
}
static Value on_loadSource(Value name) {
    const char *nm = _on_cs(name);
    if (strcmp(nm, "input.wave") == 0) {
        const char *ip = getenv("ONDOS_INPUT");
        if (ip) { Value v = on_read_file(ip); if (v.tag == ON_STR) return v; }
        on_die("loadSource: $ONDOS_INPUT unset or unreadable");
    }
    const char *path = getenv("ONDOS_MODPATH");
    if (path) {
        const char *p = path;
        while (*p) {
            const char *colon = strchr(p, ':');
            int len = colon ? (int)(colon - p) : (int)strlen(p);
            Value v = on_try_ext(p, len, nm); if (v.tag == ON_STR) return v;
            if (!colon) break; p = colon + 1;
        }
    }
    Value v = on_try_ext(".", 1, nm); if (v.tag == ON_STR) return v;
    on_die("loadSource: module not found"); return on_unit();
}

/* runCmd(cmd): run a shell command, returning its stdout. A powerful effect used
 * by the package manager to fetch git/registry dependencies (git, curl, tar). */
static Value on_runCmd(Value cmd) {
    FILE *p = popen(_on_cs(cmd), "r");
    if (!p) on_die("runCmd: cannot spawn command");
    char *buf = (char *)malloc(4096); size_t cap = 4096, len = 0, n;
    char chunk[2048];
    while ((n = fread(chunk, 1, sizeof chunk, p)) > 0) {
        if (len + n + 1 > cap) { cap = (len + n + 1) * 2; buf = (char *)realloc(buf, cap); }
        memcpy(buf + len, chunk, n); len += n;
    }
    buf[len] = 0; pclose(p);
    return on_str(buf);
}
/* getEnv(name): the environment variable's value, or "" if unset. */
static Value on_getEnv(Value name) {
    const char *v = getenv(_on_cs(name));
    return on_str(v ? v : "");
}
/* readPath(path): read an arbitrary file's contents, or "" if absent. */
static Value on_readPath(Value path) {
    Value v = on_read_file(_on_cs(path));
    return v.tag == ON_STR ? v : on_str("");
}
/* writeFile(path, content): write a file (creating/truncating). Returns unit.
 * A real effect (unlike the trace effects) — used to build the package manager. */
static Value on_writeFile(Value path, Value content) {
    FILE *f = fopen(_on_cs(path), "wb");
    if (!f) on_die("writeFile: cannot open path");
    const char *c = _on_cs(content);
    if (fwrite(c, 1, strlen(c), f) != strlen(c)) { fclose(f); on_die("writeFile: write error"); }
    fclose(f); return on_unit();
}
/* listDir(path): a list of entry names (excluding "." and ".."), or empty. */
static Value on_listDir(Value path) {
    DIR *d = opendir(_on_cs(path));
    if (!d) return on_list(0, 0);
    Value *arr = 0; int n = 0, cap = 0;
    struct dirent *e;
    while ((e = readdir(d))) {
        if (strcmp(e->d_name, ".") == 0 || strcmp(e->d_name, "..") == 0) continue;
        if (n == cap) { cap = cap ? cap * 2 : 8; arr = (Value *)realloc(arr, sizeof(Value) * cap); }
        char *nm = (char *)malloc(strlen(e->d_name) + 1); strcpy(nm, e->d_name);
        arr[n++] = on_str(nm);
    }
    closedir(d);
    Value v = {ON_LIST, 0, 0}; v.n = n; v.a = arr; return v;
}
/* makeDir(path): create a directory (idempotent; parents must exist). */
static Value on_makeDir(Value path) {
    mkdir(_on_cs(path), 0755);   /* ignore EEXIST */
    return on_unit();
}
/* fileExists(path): true if the path is readable. */
static Value on_fileExists(Value path) {
    FILE *f = fopen(_on_cs(path), "rb");
    if (f) { fclose(f); return on_bool(1); }
    return on_bool(0);
}

/* Effect trace, byte-identical to the Rust VM's: {"trace":[["emit",[42]], ...]}.
 * Buffered and flushed only by on_trace_end, so a mid-run fault (e.g. a rejected
 * extract calling on_die) leaves stdout empty — matching the VM, which prints a
 * trace only on a successful run. */
static char *_on_buf = 0;
static size_t _on_len = 0, _on_cap = 0;
static int _on_first = 1;
static void _on_puts(const char *s) {
    size_t n = strlen(s);
    if (_on_len + n + 1 > _on_cap) {
        _on_cap = (_on_len + n + 1) * 2 + 64;
        _on_buf = (char *)realloc(_on_buf, _on_cap);
        if (!_on_buf) on_die("out of memory");
    }
    memcpy(_on_buf + _on_len, s, n);
    _on_len += n;
    _on_buf[_on_len] = 0;
}
static void _on_put_str(const char *s) {   /* JSON-escaped string content */
    _on_puts("\"");
    for (const char *p = s ? s : ""; *p; p++) {
        if (*p == '"' || *p == '\\') { char e[3] = {'\\', *p, 0}; _on_puts(e); }
        else { char c[2] = {*p, 0}; _on_puts(c); }
    }
    _on_puts("\"");
}
static void _on_put_value(Value v) {
    char tmp[64];
    switch (v.tag) {
        case ON_INT:  snprintf(tmp, sizeof tmp, "%ld", v.i); _on_puts(tmp); break;
        case ON_DEC:  _on_puts(_on_dec_str(v.i, tmp)); break;
        case ON_BOOL: _on_puts(v.i ? "true" : "false"); break;
        case ON_STR:  _on_put_str(v.s); break;
        case ON_ENUM:
            if (v.n == 0) { _on_put_str(v.s); }   /* nullary variant -> its tag string */
            else {
                _on_puts("{\"$enum\":"); _on_put_str(v.s); _on_puts(",\"payloads\":[");
                for (int i = 0; i < v.n; i++) { if (i) _on_puts(","); _on_put_value(v.a[i]); }
                _on_puts("]}");
            }
            break;
        case ON_LIST:
            _on_puts("[");
            for (int i = 0; i < v.n; i++) { if (i) _on_puts(","); _on_put_value(v.a[i]); }
            _on_puts("]");
            break;
        case ON_REC:
            _on_puts("{");
            for (int i = 0; i < v.n; i++) { if (i) _on_puts(","); _on_put_str(v.fnames[i]); _on_puts(":"); _on_put_value(v.a[i]); }
            _on_puts("}");
            break;
        case ON_MAP:
            _on_puts("{");
            for (int i = 0; i < v.n; i++) { if (i) _on_puts(","); _on_put_value(v.ka[i]); _on_puts(":"); _on_put_value(v.a[i]); }
            _on_puts("}");
            break;
        case ON_FN:
            _on_puts("{\"$fn\":"); _on_put_str(v.s); _on_puts("}");
            break;
        default: _on_puts("null");
    }
}
/* Raw mode ($ONDOS_RAW_EMIT): a single `emit("...")` prints its string straight to
 * stdout and no trace is produced — so a compiled compiler emits raw C. */
static int _on_raw_mode(void) { static int r = -1; if (r < 0) r = getenv("ONDOS_RAW_EMIT") ? 1 : 0; return r; }
static void on_trace_start(void) { if (_on_raw_mode()) return; _on_puts("{\"trace\":["); _on_first = 1; }
static void on_effect(const char *name, int argc, Value *argv) {
    if (_on_raw_mode()) {
        if (strcmp(name, "emit") == 0 && argc == 1 && argv[0].tag == ON_STR) fputs(argv[0].s, stdout);
        return;
    }
    if (!_on_first) _on_puts(",");
    _on_first = 0;
    _on_puts("["); _on_put_str(name); _on_puts(",[");
    for (int i = 0; i < argc; i++) { if (i) _on_puts(","); _on_put_value(argv[i]); }
    _on_puts("]]");
}
static void on_trace_end(void) { if (_on_raw_mode()) return; _on_puts("]}"); fputs(_on_buf, stdout); fputc('\n', stdout); }

/* Run the program body on a thread with a 1 GB stack: Ondos functions recurse in
 * C, and a large program (e.g. the compiler compiling its own source) nests
 * deeply enough to overflow the default ~8 MB stack. Mirrors the Rust VM. */
static void (*_on_body_fn)(void);
static void *_on_body_entry(void *arg) { (void)arg; _on_body_fn(); return 0; }
static void on_run_big_stack(void (*body)(void)) {
    _on_body_fn = body;
    pthread_attr_t attr; pthread_attr_init(&attr);
    if (pthread_attr_setstacksize(&attr, (size_t)1024 * 1024 * 1024) != 0) { body(); return; }
    pthread_t t;
    if (pthread_create(&t, &attr, _on_body_entry, 0) != 0) { body(); return; }  /* fallback: inline */
    pthread_join(t, 0);
    pthread_attr_destroy(&attr);
}

#endif /* ONDOS_RT_H */
