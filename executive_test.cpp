#include "executive.hpp"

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
    std::printf("\nEXECUTIVE BRANCH -- THE PEOPLE, VOTING DIRECTLY\n");
    std::printf("----------------------------------------------------------------\n");

    std::vector<LawRecord> code;
    LawRecord road; road.id = 1; road.title = "Road safety act"; road.valid_start = 100;
    LawRecord old;  old.id = 2;  old.title = "Repealed act";     old.valid_start = 100; old.valid_end = 200;
    code.push_back(road);
    code.push_back(old);

    GovernmentFund fund;
    fund.gold_milligrams = 10000;
    std::vector<ExecutiveRecord> record;
    const Threshold majority{0.5, 0};

    {
        ExecutiveProposal p; p.id = 1; p.kind = ActionKind::Enforce; p.law_id = 1;
        p.title = "Enforce the road safety act"; p.ballot = heads(60, 40);
        ExecutiveOutcome o = execute(p, majority, code, fund, record, 500);
        check("the people can order a law in force enforced", o.carried_out);
        check("the act is recorded with the vote behind it",
              record.size() == 1 && record[0].tally.heads_total == 100);
    }
    {
        ExecutiveProposal p; p.id = 2; p.kind = ActionKind::Enforce; p.law_id = 2;
        p.ballot = heads(90, 10);
        ExecutiveOutcome o = execute(p, majority, code, fund, record, 500);
        check("a repealed law cannot be enforced, however popular the order", !o.carried_out);
        check("and says why", o.note.find("not in force") != std::string::npos);
    }
    {
        ExecutiveProposal p; p.id = 3; p.kind = ActionKind::Disburse;
        p.recipient_participant_id = 7; p.gold_milligrams = 4000; p.ballot = heads(51, 49);
        ExecutiveOutcome o = execute(p, majority, code, fund, record, 600);
        check("a disbursement the people pass is paid", o.carried_out);
        check("it comes out of the fund", fund.gold_milligrams == 6000);
    }
    {
        ExecutiveProposal p; p.id = 4; p.kind = ActionKind::Disburse;
        p.gold_milligrams = 4000; p.ballot = heads(49, 51);
        ExecutiveOutcome o = execute(p, majority, code, fund, record, 700);
        check("a disbursement the people reject is not paid", !o.carried_out);
        check("the fund is untouched", fund.gold_milligrams == 6000);
    }
    {
        ExecutiveProposal p; p.id = 5; p.kind = ActionKind::Disburse;
        p.gold_milligrams = 999999; p.ballot = heads(99, 1);
        ExecutiveOutcome o = execute(p, majority, code, fund, record, 800);
        check("the fund cannot be overdrawn by a vote", !o.carried_out && fund.gold_milligrams == 6000);
    }
    {
        ExecutiveProposal p; p.id = 6; p.kind = ActionKind::Directive;
        p.title = "Publish the vault audit"; p.ballot = heads(70, 30);
        check("a general directive is recorded", execute(p, majority, code, fund, record, 900).carried_out);
        check("only acts that were carried out are on the record", record.size() == 3);
    }

    std::printf("----------------------------------------------------------------\n");
    std::printf("  %d passed, %d failed\n\n", passed, failed);
    return failed ? 1 : 0;
}
