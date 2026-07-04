# Language completeness roadmap

Eidos is deliberately a *small* language whose differentiator is that trust
(taint), capabilities, and consequences are first-class in the type system. The
features below are **not yet implemented** — and each is a genuine multi-week
effort, not a single sitting, because every one must preserve THE INVARIANT:

> Tainted data must cross the `extract<ClosedType>` boundary (inside
> `quarantined`) before it can reach a sink/effect, drive control flow, or be
> treated as trusted. Letting tainted data through as trusted is the one
> unacceptable bug.

A language feature that quietly opens a laundering path is worse than not having
the feature. So the ordering below is driven by *safety analyzability*, not
convenience. (This is why they were deferred rather than bolted on.)

## Status of the enforcement machinery (done)

For context, the *type system* is complete on its enforcement axes: trust, cost,
reversibility, confidence, effect-taxonomy/`allow` policy, capability
attenuation (`using`), closed-type extraction (compile-time **and** runtime
domain-clamp). The self-hosted checker is fuzz-validated (0 laundering holes over
~10⁴ programs). The features below extend the *expressiveness* of the language on
top of that machinery.

---

## 1. Per-function effect signatures / `pure`  — *smallest, do first*

**What:** annotate a function with the effects it may perform, e.g.
`pure fn f(x)` (no effects) or `fn f(x) : {net, log}`; the checker verifies the
body stays within the annotation, and callers get a documented, checkable
contract instead of the current whole-body re-analysis.

**Why safe / analyzable:** it only *restricts* — a signature is an upper bound
the body must respect. It also makes the interprocedural analysis (which the
self-hosted checker does by re-walking bodies) cheaper and modular.

**Effort:** small–medium. Parser: an optional signature clause on `fn`. Checker:
verify body effects ⊆ signature; use the signature at call sites instead of a
body walk. No new taint interactions.

**Prereq:** none. **Unlocks:** faster/modular interprocedural checking; a natural
place to hang purity for the container/HOF work below.

## 2. First-class capability tokens

**What:** pass a capability as a value (`let c = cap send; using-token c { ... }`)
and invoke it indirectly, so libraries can be handed *exactly* the authority they
need (ocap style), beyond the lexical `using` block already implemented.

**Why it's delicate:** authority becomes data-flow, so the checker must track
which token a value holds and forbid *widening* — a token can only ever be
attenuated, never amplified, and a tainted value must never select a token
(that would be attacker-controlled authority, the same hazard as branching on
tainted data). `using` (lexical attenuation) is the prerequisite and is done;
this generalizes it to values.

**Effort:** medium. New `CAP` type carrying a capability-name set; checker rules
mirroring `using` but on values; forbid capability values in tainted positions
and as tainted-indexed container elements.

**Prereq:** `using` (done), effect signatures (#1) help. **Unlocks:** real
library sandboxing.

## 3. Functions in containers, with taint-aware selection

**What:** allow function values inside lists/records/maps (currently rejected).

**Why it was deferred (the crux):** a function pulled out of a container by a
**tainted index** is attacker-controlled dispatch — the same implicit-flow
hazard that `if`/`match` on tainted data already forbid. So the rule must be:
selecting a function from a container is only allowed when the *selector* (index
/ key) is trusted, and the resulting call is checked as the *join* over all
functions the container could hold.

**Effort:** medium. Lift the current "no function elements" restriction; add the
trusted-selector rule to `Index`/`Field`; union the `fn_targets` of possible
elements at the indirect call (the union machinery already exists for
branch-valued function values).

**Prereq:** first-class function values (done), #1/#2 help.

## 4. Closures (environment capture)

**What:** functions that capture their defining environment
(`let n = 1  fn add(x) { return x + n }`). Today functions see only their params
and the top-level function table — deliberately, because that makes authority
*exactly* the call site's ambient context (a passed function cannot smuggle a
wider capability).

**Why it's a real design fork:** capture reintroduces that smuggling risk, and
the checker must propagate the **taint and confidence of captured variables**
into every call site, and decide whether captured *capabilities* travel with the
closure (they must not widen authority). This interacts with #2 and with the
interprocedural analysis.

**Effort:** large. AST/runtime: capture environment. Checker: a closure's type
carries the trust/confidence of its captures; a call joins captured-trust with
arg-trust; captured authority is attenuated, never amplified. Extensive
red-teaming required (this is a prime laundering surface).

**Prereq:** #1, #2, #3. **This is where the "no closures = safer" invariant is
most at risk — do not ship without a full adversarial pass.**

## 5. Anonymous functions / lambdas

**What:** `map(fn(x) { x + 1 }, xs)` without a named top-level `fn`.

**Why after closures:** a lambda that captures is a closure; a lambda that
doesn't is sugar over a hoisted top-level function. So the safety work is
subsumed by #4 — lambdas are mostly parser/desugaring once closures are sound.

**Effort:** small–medium *given #4*. Parser: expression-position `fn(...)`;
desugar non-capturing lambdas to hoisted functions; capturing lambdas reuse the
closure machinery.

**Prereq:** #4 (for capturing lambdas).

## 6. Generics + type inference  — *a whole stage (Stage 5), largest*

**What:** parametric polymorphism (`fn id<T>(x: T) -> T`) and Hindley–Milner-ish
inference so annotations are mostly optional, with the **trust/consequence lattice
threaded through unification** (a type variable carries a trust variable; unifying
resolves both).

**Why it's genuinely a stage, not a task:** inference over a product lattice
(base type × trust × confidence × cost × …) with the existing SCC recursion
fixpoint is a research-grade effort. It touches every checker rule, the
self-hosted checker would need the same, and it must be proven to preserve the
invariant under polymorphic instantiation (a generic function must not become a
laundering path when instantiated at a tainted type).

**Effort:** large / multi-week. Design a constraint solver over the product
lattice; integrate with the SCC demand fixpoint; extensive property-testing that
monomorphized instances match hand-written monomorphic checks (differential, like
the self-hosting fuzzer).

**Prereq:** effect signatures (#1) give the annotation surface; everything else is
new. **Recommend a written design spec + prototype in the Python checker first,
differential-fuzzed, before self-hosting.**

---

## Ordering summary

```
#1 pure/effect-signatures  → #2 capability tokens ─┐
                            → #3 fns-in-containers ─┼→ #4 closures → #5 lambdas
                                                    ┘
#6 generics + inference  (parallel track; largest; spec-first)
```

Each step is gated on an adversarial/fuzz pass against the invariant before it
ships — the same discipline (red-team battery + differential fuzzer + self-hosting
fixpoint) that got the enforcement core to zero laundering holes. None is a
single-session change; #4 and #6 are the ones most likely to introduce a hole and
must not be rushed.
