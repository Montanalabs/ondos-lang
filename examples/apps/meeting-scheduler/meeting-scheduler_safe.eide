#! Meeting-scheduler agent — untrusted an email thread can only ever become one of a fixed set of decisions over a
#! closed type, never a tool argument. An injected instruction cannot be represented in the
#! closed type, so it is rejected at the trust boundary (and re-clamped at run time by extract).
#! @requires scheduleMeeting — the meeting-scheduler agent sink
#! @effect io
#! @taint bridge — extract<Decision> turns the tainted input into a trusted decision
grant scheduleMeeting

type MeetSlot = MorningM | AfternoonM | EveningM
type Decision = Book(MeetSlot) | Propose | DeclineMeet

let raw = fetch<web>  # UNTRUSTED an email thread — tainted
quarantined { let d = extract<Decision>(raw) }  # only a fixed Decision (payloads too) crosses
privileged { scheduleMeeting(d) }  # act on the trusted decision only
