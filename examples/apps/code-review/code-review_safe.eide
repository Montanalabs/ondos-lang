#! Injection-safe code-review agent. PR diffs are untrusted (a diff, a comment, or a
#! commit message may carry an injection payload); the agent can only Comment,
#! RequestChanges, or Approve — a diff can never run a shell command.
#! @requires review — the review tool
#! @effect io — posts the review verdict
#! @taint bridge — extract<Verdict> turns the tainted diff into a trusted verdict
grant review

type Verdict = Comment | RequestChanges | Approve

let diff = fetch<web>  # UNTRUSTED PR diff — tainted
quarantined { let verdict = extract<Verdict>(diff) }  # only a fixed Verdict crosses
privileged { review(verdict) }  # post the trusted verdict only
