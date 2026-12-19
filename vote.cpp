#include "vote.hpp"

namespace nomgr {

// --- roll ----------------------------------------------------------------

bool Electorate::enrol(i64 person_id) { return persons_.insert(person_id).second; }
bool Electorate::remove(i64 person_id) { return persons_.erase(person_id) != 0; }

// --- casting -------------------------------------------------------------

const char* to_string(CastResult r) {
    switch (r) {
        case CastResult::Counted:      return "counted";
        case CastResult::NotEligible:  return "not an enrolled natural person";
        case CastResult::AlreadyVoted: return "already voted on this question";
    }
    return "unknown";
}

BallotBox::BallotBox(const Electorate& roll) : roll_(roll.persons()) {}

CastResult BallotBox::cast(i64 person_id, Choice c) {
    if (roll_.count(person_id) == 0) return CastResult::NotEligible;
    if (votes_.count(person_id) != 0) return CastResult::AlreadyVoted;
    votes_[person_id] = c;
    return CastResult::Counted;
}

Ballot BallotBox::ballot() const {
    Ballot b;
    b.eligible = static_cast<i64>(roll_.size());
    for (const auto& kv : votes_) {
        if (kv.second == Choice::For) ++b.heads_for;
        else ++b.heads_against;
    }
    return b;
}

// --- deciding ------------------------------------------------------------

Tally tally(const Ballot& b) {
    Tally t;
    t.heads_total = b.heads_for + b.heads_against;
    t.anyone_voted = t.heads_total > 0;
    t.share_for = t.anyone_voted
        ? static_cast<double>(b.heads_for) / static_cast<double>(t.heads_total)
        : 0.5;
    t.turnout = b.eligible > 0
        ? static_cast<double>(t.heads_total) / static_cast<double>(b.eligible)
        : 0.0;
    return t;
}

Outcome decide(const Ballot& b, const Threshold& t) {
    Outcome o;
    o.tally = tally(b);

    if (!o.tally.anyone_voted) {
        o.reason = "nobody voted";
        return o;
    }
    if (o.tally.heads_total < t.minimum_heads) {
        o.reason = "quorum not met: " + std::to_string(o.tally.heads_total) +
                   " of " + std::to_string(t.minimum_heads) + " required";
        return o;
    }
    if (o.tally.share_for < t.share) {
        o.reason = "below threshold";
        return o;
    }
    o.passed = true;
    o.reason = "passed";
    return o;
}

Outcome enact(const BillRecord& bill, std::vector<LawRecord>& code,
              const Threshold& t, i64 now, i64& next_law_id) {

    Outcome o = decide(bill.ballot, t);
    if (!o.passed) return o;

    if (bill.repeal) {
        bool found = false;
        for (LawRecord& l : code) {
            if (l.id == bill.target_law_id && l.valid_end == 0) {
                l.valid_end = now;      // repealed, not deleted: the record stays
                found = true;
                break;
            }
        }
        o.reason = found ? "repealed" : "passed, but no such law was in force";
        o.passed = found;
        return o;
    }

    LawRecord l;
    l.id = next_law_id++;
    l.title = bill.title;
    l.classification = bill.classification;
    l.valid_start = now;
    l.valid_end = 0;
    code.push_back(l);
    o.reason = "enacted";
    return o;
}

ConventionResult hold_convention(const Ballot& convention_ballot,
                                 const std::vector<ConventionOption>& options,
                                 const Threshold& to_call,
                                 const Threshold& to_ratify) {
    ConventionResult r;
    r.convention_outcome = decide(convention_ballot, to_call);
    r.convention_called = r.convention_outcome.passed;

    // Options are still tallied when the convention fails, so the record shows
    // what would have happened. Nothing is ratified.
    double best = -1.0;
    for (const ConventionOption& opt : options) {
        Outcome o = decide(opt.ballot, to_ratify);
        if (!r.convention_called) {
            o.passed = false;
            o.reason = "convention was not called";
        }
        if (o.passed && o.tally.share_for > best) {
            best = o.tally.share_for;
            r.winning_option_id = opt.id;
            r.any_option_passed = true;
        }
        r.option_outcomes.push_back(o);
    }
    return r;
}

}  // namespace nomgr
