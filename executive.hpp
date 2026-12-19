// executive.hpp -- the executive branch, as direct popular votes.
//
// There is no president, governor, cabinet or appointed administrator. Every
// executive act is a proposal put to the people, decided one person one vote,
// and carried out only if it passes. The record of what was done, and on what
// vote, is kept and never deleted.
//
// Three kinds of act:
//
//   Enforce    "shall law N be enforced against this matter?" -- refused if
//              law N is not in force, since the people's executive can only
//              carry out laws the people's legislature passed
//   Disburse   pay gold out of the government fund to a participant --
//              refused if the fund cannot cover it
//   Directive  any other instruction; recorded and nothing more

#ifndef NOMGR_EXECUTIVE_HPP
#define NOMGR_EXECUTIVE_HPP

#include "vote.hpp"

#include <string>
#include <vector>

namespace nomgr {

// The state's purse. Filled by taxes and payments to the state participant;
// emptied only by a disbursement the people voted for.
struct GovernmentFund {
    i64 gold_milligrams = 0;
    std::vector<i64> vouchers;
};

enum class ActionKind : int { Enforce = 0, Disburse = 1, Directive = 2 };

struct ExecutiveProposal {
    i64 id = 0;
    std::string title;
    ActionKind kind = ActionKind::Directive;
    i64 law_id = 0;                    // Enforce: the law being carried out
    i64 recipient_participant_id = 0;  // Disburse: who is paid
    i64 gold_milligrams = 0;           // Disburse: how much
    Ballot ballot;
};

struct ExecutiveRecord {
    i64 proposal_id = 0;
    std::string title;
    ActionKind kind = ActionKind::Directive;
    i64 law_id = 0;
    i64 recipient_participant_id = 0;
    i64 gold_milligrams = 0;
    i64 carried_out_at = 0;
    Tally tally;                       // the vote that authorised it
};

struct ExecutiveOutcome {
    bool carried_out = false;
    Outcome outcome;
    std::string note;
};

ExecutiveOutcome execute(const ExecutiveProposal& p,
                         const Threshold& t,
                         const std::vector<LawRecord>& code,
                         GovernmentFund& fund,
                         std::vector<ExecutiveRecord>& record,
                         i64 now);

}  // namespace nomgr

#endif
