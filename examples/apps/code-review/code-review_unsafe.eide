#! VULNERABLE code-review agent — feeds the untrusted diff straight to the tool.
#! `check` -> UNSAFE: tainted diff text reaches the review tool.
grant review

let diff = fetch<web>
privileged { review(diff) }  # tainted -> tool: REJECTED
