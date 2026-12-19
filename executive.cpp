#include "executive.hpp"

namespace nomgr {

ExecutiveOutcome execute(const ExecutiveProposal& p,
                         const Threshold& t,
                         const std::vector<LawRecord>& code,
                         GovernmentFund& fund,
                         std::vector<ExecutiveRecord>& record,
                         i64 now) {
    ExecutiveOutcome r;
    r.outcome = decide(p.ballot, t);
    if (!r.outcome.passed) {
        r.note = "the people did not authorise it";
        return r;
    }

    switch (p.kind) {
        case ActionKind::Enforce: {
            bool in_force = false;
            for (const LawRecord& l : code)
                if (l.id == p.law_id && l.in_force_at(now)) { in_force = true; break; }
            if (!in_force) {
                r.note = "authorised, but that law is not in force -- nothing to enforce";
                return r;
            }
            break;
        }
        case ActionKind::Disburse: {
            if (p.gold_milligrams <= 0) {
                r.note = "authorised, but the amount is not positive";
                return r;
            }
            if (p.gold_milligrams > fund.gold_milligrams) {
                r.note = "authorised, but the fund cannot cover it";
                return r;
            }
            fund.gold_milligrams -= p.gold_milligrams;
            break;
        }
        case ActionKind::Directive:
            break;
    }

    ExecutiveRecord e;
    e.proposal_id = p.id;
    e.title = p.title;
    e.kind = p.kind;
    e.law_id = p.law_id;
    e.recipient_participant_id = p.recipient_participant_id;
    e.gold_milligrams = p.kind == ActionKind::Disburse ? p.gold_milligrams : 0;
    e.carried_out_at = now;
    e.tally = r.outcome.tally;
    record.push_back(e);

    r.carried_out = true;
    r.note = "carried out";
    return r;
}

}  // namespace nomgr
