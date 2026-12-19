#include "judicial.hpp"

namespace nomgr {

const char* to_string(Verdict v) {
    switch (v) {
        case Verdict::NotDecided: return "not decided";
        case Verdict::Liable:     return "liable";
        case Verdict::NotLiable:  return "not liable";
    }
    return "unknown";
}

Judgment adjudicate(const Case& c,
                    const std::vector<LawRecord>& code,
                    const Threshold& civil_bar,
                    const Threshold& penal_bar,
                    std::vector<Judgment>& record,
                    i64 now) {
    Judgment j;
    j.case_id = c.id;
    j.accused_participant_id = c.accused_participant_id;
    j.law_id = c.law_id;
    j.decided_at = now;

    for (const Judgment& prior : record) {
        if (prior.case_id == c.id) {
            j.note = "this case has already been decided";
            return j;
        }
    }

    const LawRecord* law = nullptr;
    for (const LawRecord& l : code)
        if (l.id == c.law_id) { law = &l; break; }
    if (!law) {
        j.note = "no such law";
        return j;
    }
    if (!law->in_force_at(c.act_at)) {
        j.note = "that law was not in force when the act happened";
        return j;
    }

    j.classification = law->classification;
    const Threshold& bar = law->classification == CodeKind::Penal ? penal_bar : civil_bar;
    j.outcome = decide(c.ballot, bar);

    if (!j.outcome.tally.anyone_voted ||
        j.outcome.tally.heads_total < bar.minimum_heads) {
        // No valid vote, so no verdict either way; the case may be put again.
        j.note = j.outcome.reason;
        return j;
    }

    j.verdict = j.outcome.passed ? Verdict::Liable : Verdict::NotLiable;
    j.note = to_string(j.verdict);
    record.push_back(j);
    return j;
}

}  // namespace nomgr
