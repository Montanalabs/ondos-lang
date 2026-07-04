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

/* Effect trace, byte-identical to the Rust VM's: {"trace":[["emit",[42]], ...]} */
static int _ei_first = 1;
static void ei_print_value(Value v) {
    switch (v.tag) {
        case EI_INT:  printf("%ld", v.i); break;
        case EI_BOOL: printf(v.i ? "true" : "false"); break;
        case EI_STR:
        case EI_ENUM: printf("\"%s\"", v.s ? v.s : ""); break;
        default:      printf("null");
    }
}
static void ei_trace_start(void) { printf("{\"trace\":["); _ei_first = 1; }
static void ei_effect(const char *name, int argc, Value *argv) {
    if (!_ei_first) printf(",");
    _ei_first = 0;
    printf("[\"%s\",[", name);
    for (int i = 0; i < argc; i++) { if (i) printf(","); ei_print_value(argv[i]); }
    printf("]]");
}
static void ei_trace_end(void) { printf("]}\n"); }

#endif /* EIDOS_RT_H */
