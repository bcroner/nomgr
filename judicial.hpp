// judicial.hpp -- the judicial branch, as direct popular votes.
//
// There are no judges, magistrates or juries selected from the public. A case
// is a question put to the whole people -- "did this participant violate law
// N by the act at time T?" -- and every enrolled natural person answers it
// with one vote, exactly as they do for laws and executive acts.
//
// What the code still enforces, because it is about the law rather than about
// who decides:
//
//   * The law must exist and must have been in force when the act happened.
//     A law passed after the act cannot be used against it.
//   * Penal and civil cases can carry different bars (for example a simple
//     majority for civil liability and two thirds for a penal conviction).
//     Both are parameters; the people set them through legislation.
//   * A case is decided once. The same case id cannot be put to a second vote
//     after a judgment, so an acquittal cannot be re-run until it turns out
//     the other way.

#ifndef NOMGR_JUDICIAL_HPP
#define NOMGR_JUDICIAL_HPP

#include "vote.hpp"

#include <string>
#include <vector>

namespace nomgr {

struct Case {
    i64 id = 0;
    std::string title;
    i64 accused_participant_id = 0;
    i64 law_id = 0;            // the law the accused is said to have broken
    i64 act_at = 0;            // when the act happened
    Ballot ballot;             // "for" means: yes, the law was violated
};

enum class Verdict : int {
    NotDecided = 0,            // the case could not be put (bad law, repeat case)
    Liable = 1,                // violation found
    NotLiable = 2,             // violation not found
};

const char* to_string(Verdict v);

struct Judgment {
    i64 case_id = 0;
    i64 accused_participant_id = 0;
    i64 law_id = 0;
    CodeKind classification = CodeKind::Civil;
    Verdict verdict = Verdict::NotDecided;
    i64 decided_at = 0;
    Outcome outcome;
    std::string note;
};

// Decide a case. Judgments that reach a verdict are appended to `record`.
Judgment adjudicate(const Case& c,
                    const std::vector<LawRecord>& code,
                    const Threshold& civil_bar,
                    const Threshold& penal_bar,
                    std::vector<Judgment>& record,
                    i64 now);

}  // namespace nomgr

#endif
