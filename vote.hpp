// vote.hpp -- one person, one vote, for every decision the government makes.
//
// There are no elections of people in NOMGR, no representatives, and no
// appointed officials. No type in this codebase holds an office. Every law,
// every executive action and every court judgment is a question put directly
// to the people, and each human person answers it with exactly one vote.
//
// What a vote is worth does not depend on wealth. Nothing here reads a gold
// balance, a voucher holding or an account: a ballot is a count of people for
// and people against, and nothing else.
//
// WHO VOTES
//
// Only natural persons. Corporations, trusts, estates, partnerships, LLCs and
// the state are participants in the market but are not people, so they do not
// vote -- otherwise anyone could buy more votes by registering more entities.
// The Electorate is the roll of natural persons.
//
// EXACTLY ONE VOTE
//
// A BallotBox takes votes by person id and refuses:
//   * anyone not on the roll (including every non-person participant)
//   * a second vote from someone who has already voted on this question
// The roll is frozen when the box opens, so enrolling more people part-way
// through a vote cannot change who was eligible to decide it.

#ifndef NOMGR_VOTE_HPP
#define NOMGR_VOTE_HPP

#include <cstdint>
#include <map>
#include <set>
#include <string>
#include <vector>

namespace nomgr {

using i64 = std::int64_t;

// --- the roll ------------------------------------------------------------

class Electorate {
public:
    // Add a natural person. Returns false if they were already enrolled.
    bool enrol(i64 person_id);
    // Remove someone from the roll (e.g. on death). Returns false if absent.
    bool remove(i64 person_id);

    bool eligible(i64 person_id) const { return persons_.count(person_id) != 0; }
    i64 size() const { return static_cast<i64>(persons_.size()); }
    const std::set<i64>& persons() const { return persons_; }

private:
    std::set<i64> persons_;
};

// --- casting -------------------------------------------------------------

enum class Choice : int { For = 0, Against = 1 };

// Raw totals for one question: people for, people against.
struct Ballot {
    i64 heads_for = 0;
    i64 heads_against = 0;
    i64 eligible = 0;          // size of the roll when the vote opened; 0 if unknown
};

enum class CastResult : int {
    Counted = 0,
    NotEligible = 1,           // not a natural person on the roll
    AlreadyVoted = 2,          // one vote per person, no second ballot
};

const char* to_string(CastResult r);

class BallotBox {
public:
    explicit BallotBox(const Electorate& roll);

    CastResult cast(i64 person_id, Choice c);
    bool has_voted(i64 person_id) const { return votes_.count(person_id) != 0; }

    Ballot ballot() const;

private:
    std::set<i64> roll_;                 // frozen copy of the electorate
    std::map<i64, Choice> votes_;        // exactly one entry per person
};

// --- deciding ------------------------------------------------------------

struct Tally {
    double share_for = 0.0;    // people for / people who voted; 0.5 when nobody voted
    i64 heads_total = 0;
    double turnout = 0.0;      // heads_total / eligible, when eligible is known
    bool anyone_voted = false;
};

Tally tally(const Ballot& b);

// Thresholds are shares of the people who voted.
//   0.50  simple majority
//   0.667 two thirds, as Article V requires to propose
//   0.75  three quarters, as Article V requires to ratify
struct Threshold {
    double share = 0.5;
    i64 minimum_heads = 0;     // quorum: a vote nobody attended passes nothing
};

struct Outcome {
    bool passed = false;
    Tally tally;
    std::string reason;
};

Outcome decide(const Ballot& b, const Threshold& t);

// --- the legislative branch: the people pass laws directly ---------------

enum class CodeKind : int { Civil = 0, Penal = 1 };

struct LawRecord {
    i64 id = 0;
    std::string title;
    CodeKind classification = CodeKind::Civil;
    i64 valid_start = 0;
    i64 valid_end = 0;         // 0 means "still in force"

    bool in_force_at(i64 t) const {
        return valid_start <= t && (valid_end == 0 || t < valid_end);
    }
};

struct BillRecord {
    i64 id = 0;
    std::string title;
    CodeKind classification = CodeKind::Civil;
    bool repeal = false;       // repeals target_law_id instead of adding
    i64 target_law_id = 0;
    Ballot ballot;
};

// Apply a bill to a body of law, if the people pass it. Returns the outcome;
// `code` is modified in place only on passage.
Outcome enact(const BillRecord& bill, std::vector<LawRecord>& code,
              const Threshold& t, i64 now, i64& next_law_id);

// --- Article V ----------------------------------------------------------

struct ConventionOption {
    i64 id = 0;
    std::string title;
    Ballot ballot;
};

struct ConventionResult {
    bool convention_called = false;   // did the convention itself clear its bar
    bool any_option_passed = false;
    i64 winning_option_id = 0;
    Outcome convention_outcome;
    std::vector<Outcome> option_outcomes;
};

// The convention is itself a popular vote, not a gathering of delegates. It
// has to clear its own threshold before any of its options count: two thirds
// to call it, three quarters to ratify.
ConventionResult hold_convention(const Ballot& convention_ballot,
                                 const std::vector<ConventionOption>& options,
                                 const Threshold& to_call,
                                 const Threshold& to_ratify);

}  // namespace nomgr

#endif
