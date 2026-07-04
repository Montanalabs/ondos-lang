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

enum { EI_INT, EI_STR, EI_BOOL, EI_UNIT, EI_ENUM };
typedef struct { int tag; long i; const char *s; } Value;

static inline Value ei_int(long i)        { Value v = {EI_INT,  i, 0}; return v; }
static inline Value ei_str(const char *s) { Value v = {EI_STR,  0, s}; return v; }
static inline Value ei_bool(int b)        { Value v = {EI_BOOL, b, 0}; return v; }
static inline Value ei_unit(void)         { Value v = {EI_UNIT, 0, 0}; return v; }
static inline Value ei_enum(const char *tag) { Value v = {EI_ENUM, 0, tag}; return v; }

static void ei_die(const char *msg) { fprintf(stderr, "eidos: %s\n", msg); exit(3); }

/* Arithmetic mirrors the VM: int ops on ints; `+` falls back to string concat. */
static Value ei_add(Value a, Value b) {
    if (a.tag == EI_INT && b.tag == EI_INT) return ei_int(a.i + b.i);
    /* string-concat fallback (matches the VM's polymorphic `+`) */
    const char *l = a.tag == EI_STR ? a.s : "";
    const char *r = b.tag == EI_STR ? b.s : "";
    char *buf = (char *)malloc(strlen(l) + strlen(r) + 1);
    if (!buf) ei_die("out of memory");
    strcpy(buf, l); strcat(buf, r);
    return ei_str(buf);
}
static Value ei_sub(Value a, Value b) {
    if (a.tag == EI_INT && b.tag == EI_INT) return ei_int(a.i - b.i);
    ei_die("'-' requires int operands"); return ei_unit();
}
static Value ei_mul(Value a, Value b) {
    if (a.tag == EI_INT && b.tag == EI_INT) return ei_int(a.i * b.i);
    ei_die("'*' requires int operands"); return ei_unit();
}
static int ei_truthy(Value v) {
    return (v.tag == EI_BOOL) ? (int)v.i : (v.tag == EI_INT ? v.i != 0 : 1);
}

/* Comparisons mirror the VM: == / != on any value; ordering on two ints
 * (numeric) or two strings/enums (lexicographic). */
static int ei_val_eq(Value a, Value b) {
    if (a.tag != b.tag) return 0;
    switch (a.tag) {
        case EI_INT:
        case EI_BOOL: return a.i == b.i;
        case EI_STR:
        case EI_ENUM: return strcmp(a.s ? a.s : "", b.s ? b.s : "") == 0;
        case EI_UNIT: return 1;
        default:      return 0;
    }
}
static int ei_cmp(Value a, Value b) {
    if (a.tag == EI_INT && b.tag == EI_INT) return a.i < b.i ? -1 : (a.i > b.i ? 1 : 0);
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
        case EI_BOOL: _ei_puts(v.i ? "true" : "false"); break;
        case EI_STR:
        case EI_ENUM: _ei_put_str(v.s); break;
        default:      _ei_puts("null");
    }
}
static void ei_trace_start(void) { _ei_puts("{\"trace\":["); _ei_first = 1; }
static void ei_effect(const char *name, int argc, Value *argv) {
    if (!_ei_first) _ei_puts(",");
    _ei_first = 0;
    _ei_puts("["); _ei_put_str(name); _ei_puts(",[");
    for (int i = 0; i < argc; i++) { if (i) _ei_puts(","); _ei_put_value(argv[i]); }
    _ei_puts("]]");
}
static void ei_trace_end(void) { _ei_puts("]}"); fputs(_ei_buf, stdout); fputc('\n', stdout); }

#endif /* EIDOS_RT_H */
