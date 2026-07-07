#! Web-scraper normalizer — untrusted scraped HTML can only ever become one of a fixed set of decisions over a
#! closed type, never a tool argument. An injected instruction cannot be represented in the
#! closed type, so it is rejected at the trust boundary (and re-clamped at run time by extract).
#! @requires persist — the web-scraper normalizer sink
#! @effect io
#! @taint bridge — extract<Decision> turns the tainted input into a trusted decision
grant persist

type Kind = Book | Movie | Game
type Decision = Store(Kind) | Drop

let raw = fetch<web>  # UNTRUSTED scraped HTML — tainted
quarantined { let d = extract<Decision>(raw) }  # only a fixed Decision (payloads too) crosses
privileged { persist(d) }  # act on the trusted decision only
