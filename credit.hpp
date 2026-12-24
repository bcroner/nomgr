// credit.hpp -- how far can an insurer be trusted to pay?
//
// There is no rating agency and nobody is appointed to give an opinion. A rating
// is arithmetic on what NOMGR has on record, so anyone who runs it on the same
// record gets the same answer. Three questions, and the WORST answer is the rating:
//
//   backing     how much of what it has promised is covered by gold it has pledged?
//   paying      how often were claims late, or refused and then upheld by the people?
//   experience  how many different people has it actually paid?
//
// Taking the worst stops a strength from hiding a weakness: a mountain of gold does
// not excuse not paying, and a fine history does not excuse an empty vault.
//
// An insurer that is past the deadline on a claim right now is in default: D.
//
// The bars below are starting points for the people to vote on, not findings.
// Header only, so programs that build NOMGR.cpp need no extra source file.

#ifndef NOMGR_CREDIT_HPP
#define NOMGR_CREDIT_HPP

#include <algorithm>
#include <cstdint>
#include <string>

namespace nomgr {

enum class Grade : int { D = 0, CCC = 1, B = 2, BB = 3, BBB = 4, A = 5, AA = 6, AAA = 7 };

inline const char* to_string(Grade g) {
    static const char* const names[] = {"D", "CCC", "B", "BB", "BBB", "A", "AA", "AAA"};
    const int i = static_cast<int>(g);
    return i >= 0 && i <= 7 ? names[i] : "unknown";
}

struct InsurerRecord {
    std::int64_t pledged = 0;       // gold milligrams set aside and still in the vault
    std::int64_t promised = 0;      // most it could have to pay: live policies and unpaid claims
    std::int64_t overdue = 0;       // claims past the deadline now
    std::int64_t paid_well = 0;     // claims paid on time and without a fight
    std::int64_t paid_badly = 0;    // claims paid late, or refused and then upheld
    std::int64_t people_paid = 0;   // different natural persons paid
};

struct CreditRules {
    // Times are in the same units as policy dates. These defaults are Unix seconds.
    std::int64_t claim_deadline = 21LL * 86400;        // to pay or refuse a claim
    std::int64_t look_back = 3LL * 365 * 86400;        // older claims are forgotten
    // Bars for B, BB, BBB, A, AA, AAA. Below the first is CCC.
    double backing_percent[6] = {15, 25, 35, 50, 75, 100};       // at least
    double paid_badly_percent[6] = {20, 10, 5, 3, 1, 0};         // at most
    std::int64_t people_for[3] = {10, 20, 50};                   // for A, AA, AAA; fewer is BBB
    std::int64_t few_claims = 10;   // one bad claim out of two is not yet a habit
};

struct CreditRating {
    Grade grade = Grade::CCC;
    Grade backing = Grade::CCC;
    Grade paying = Grade::CCC;
    Grade experience = Grade::BBB;
    std::string reason;
};

inline CreditRating rate_insurer(const InsurerRecord& r, const CreditRules& rules = CreditRules()) {
    CreditRating out;

    // Nothing pledged proves nothing, even with nothing promised yet.
    if (r.pledged > 0) {
        const double percent = r.promised > 0 ? 100.0 * r.pledged / r.promised : 100.0;
        for (int i = 0; i < 6; i++)
            if (percent >= rules.backing_percent[i]) out.backing = static_cast<Grade>(i + 2);
    }

    const std::int64_t total = std::max(r.paid_well + r.paid_badly, std::max<std::int64_t>(1, rules.few_claims));
    const double bad = 100.0 * r.paid_badly / total;
    for (int i = 0; i < 6; i++)
        if (bad <= rules.paid_badly_percent[i]) out.paying = static_cast<Grade>(i + 2);

    for (int i = 0; i < 3; i++)
        if (r.people_paid >= rules.people_for[i]) out.experience = static_cast<Grade>(i + 5);

    if (r.overdue > 0) {
        out.paying = out.grade = Grade::D;
        out.reason = "in default: a claim is past its deadline";
        return out;
    }
    out.grade = std::min(out.backing, std::min(out.paying, out.experience));
    out.reason = out.grade == Grade::AAA ? "strong on every count"
               : out.backing == out.grade ? "limited by the gold pledged against its promises"
               : out.paying == out.grade ? "limited by claims paid late or wrongly refused"
               : "limited by how few people it has paid so far";
    return out;
}

}  // namespace nomgr

#endif
