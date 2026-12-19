#include "judicial.hpp"

#include <cstdio>
#include <string>

using namespace nomgr;

static int passed = 0, failed = 0;
static void check(const std::string& l, bool c) {
    if (c) { ++passed; std::printf("  PASS  %s\n", l.c_str()); }
    else { ++failed; std::printf("  FAIL  %s\n", l.c_str()); }
}

static Ballot heads(i64 f, i64 a) { Ballot b; b.heads_for = f; b.heads_against = a; return b; }

int main() {
    std::printf("\nJUDICIAL BRANCH -- THE PEOPLE, VOTING DIRECTLY\n");
    std::printf("----------------------------------------------------------------\n");

    std::vector<LawRecord> code;
    LawRecord contract; contract.id = 1; contract.title = "Contracts act";
    contract.classification = CodeKind::Civil; contract.valid_start = 100;
    LawRecord theft; theft.id = 2; theft.title = "Theft act";
    theft.classification = CodeKind::Penal; theft.valid_start = 500;
    code.push_back(contract);
    code.push_back(theft);

    const Threshold civil{0.5, 0};
    const Threshold penal{0.667, 0};
    std::vector<Judgment> record;

    {
        Case c; c.id = 1; c.accused_participant_id = 9; c.law_id = 1; c.act_at = 200;
        c.ballot = heads(55, 45);
        Judgment j = adjudicate(c, code, civil, penal, record, 1000);
        check("a civil case is decided by simple majority", j.verdict == Verdict::Liable);
        check("the judgment is on the record", record.size() == 1);
    }
    {
        Case c; c.id = 2; c.accused_participant_id = 9; c.law_id = 2; c.act_at = 600;
        c.ballot = heads(60, 40);
        Judgment j = adjudicate(c, code, civil, penal, record, 1000);
        check("60% does not convict under a two-thirds penal bar", j.verdict == Verdict::NotLiable);
        check("an acquittal is a verdict and is recorded", record.size() == 2);
    }
    {
        Case c; c.id = 2; c.accused_participant_id = 9; c.law_id = 2; c.act_at = 600;
        c.ballot = heads(95, 5);
        Judgment j = adjudicate(c, code, civil, penal, record, 2000);
        check("the same case cannot be put to a second vote", j.verdict == Verdict::NotDecided);
        check("and says why", j.note.find("already") != std::string::npos);
    }
    {
        Case c; c.id = 3; c.accused_participant_id = 9; c.law_id = 2; c.act_at = 300;
        c.ballot = heads(100, 0);
        Judgment j = adjudicate(c, code, civil, penal, record, 2000);
        check("no one is liable under a law passed after the act", j.verdict == Verdict::NotDecided);
        check("and says why", j.note.find("not in force") != std::string::npos);
    }
    {
        Case c; c.id = 4; c.law_id = 42; c.ballot = heads(100, 0);
        check("a case under a law that does not exist is not decided",
              adjudicate(c, code, civil, penal, record, 2000).verdict == Verdict::NotDecided);
    }
    {
        Case c; c.id = 5; c.law_id = 1; c.act_at = 200;
        Judgment j = adjudicate(c, code, civil, penal, record, 2000);
        check("a case nobody voted on reaches no verdict", j.verdict == Verdict::NotDecided);
        c.ballot = heads(30, 70);
        check("and can be put again once people vote",
              adjudicate(c, code, civil, penal, record, 2100).verdict == Verdict::NotLiable);
    }

    std::printf("----------------------------------------------------------------\n");
    std::printf("  %d passed, %d failed\n\n", passed, failed);
    return failed ? 1 : 0;
}
