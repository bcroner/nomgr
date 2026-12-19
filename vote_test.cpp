#include "vote.hpp"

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
    std::printf("\nONE PERSON, ONE VOTE\n----------------------------------------------------------------\n");

    // The roll.
    {
        Electorate roll;
        check("a person can be enrolled", roll.enrol(1));
        check("enrolling the same person twice does nothing", !roll.enrol(1) && roll.size() == 1);
        roll.enrol(2);
        check("removal takes someone off the roll", roll.remove(2) && !roll.eligible(2));
    }

    // Exactly one vote each.
    {
        Electorate roll;
        for (i64 id = 1; id <= 5; ++id) roll.enrol(id);
        BallotBox box(roll);

        check("an enrolled person's vote is counted", box.cast(1, Choice::For) == CastResult::Counted);
        check("a second vote from the same person is refused",
              box.cast(1, Choice::For) == CastResult::AlreadyVoted);
        check("changing sides with a second ballot is refused too",
              box.cast(1, Choice::Against) == CastResult::AlreadyVoted);
        check("someone not on the roll cannot vote",
              box.cast(99, Choice::Against) == CastResult::NotEligible);

        // Enrolling after the box opened does not let them into this vote.
        roll.enrol(6);
        check("the roll is frozen when the vote opens",
              box.cast(6, Choice::For) == CastResult::NotEligible);

        box.cast(2, Choice::Against);
        box.cast(3, Choice::Against);
        Ballot b = box.ballot();
        check("the ballot counts people, once each",
              b.heads_for == 1 && b.heads_against == 2 && b.eligible == 5);
        Tally t = tally(b);
        check("turnout is people voting over people eligible", t.turnout > 0.59 && t.turnout < 0.61);
        check("the majority of people decides", !decide(b, Threshold{0.5, 0}).passed);
    }

    // Nothing about a ballot can carry wealth. The scenario the old dial was
    // built around -- 100 ordinary voters for, 5 very wealthy voters against
    // -- now has exactly one answer.
    {
        Outcome o = decide(heads(100, 5), Threshold{0.5, 0});
        check("100 people outvote 5 people, whatever the 5 hold", o.passed);
        check("share for is 100/105", o.tally.share_for > 0.952 && o.tally.share_for < 0.953);
    }

    // Empty ballots, quorum and supermajorities.
    {
        check("an empty ballot passes nothing", !decide(Ballot{}, Threshold{0.5, 0}).passed);
        Outcome q = decide(heads(3, 0), Threshold{0.5, 10});
        check("quorum is enforced", !q.passed);
        check("the quorum failure says so", q.reason.find("quorum") != std::string::npos);
        check("60/40 clears a simple majority", decide(heads(60, 40), Threshold{0.5, 0}).passed);
        check("60/40 does not clear two thirds", !decide(heads(60, 40), Threshold{0.667, 0}).passed);
        check("exactly half meets a 50% bar", decide(heads(50, 50), Threshold{0.5, 0}).passed);
    }

    // Bills becoming law: the people are the legislature.
    {
        std::vector<LawRecord> code;
        i64 next_id = 1;

        BillRecord bill;
        bill.id = 10;
        bill.title = "An act concerning weights and measures";
        bill.ballot = heads(70, 30);

        Outcome o = enact(bill, code, Threshold{0.5, 0}, 1000, next_id);
        check("a passing bill becomes law", o.passed && code.size() == 1);
        check("the law records when it took effect", code[0].valid_start == 1000);
        check("the law is in force", code[0].valid_end == 0 && code[0].in_force_at(1500));
        check("and was not in force before it passed", !code[0].in_force_at(999));

        BillRecord failing = bill;
        failing.title = "An act nobody wanted";
        failing.ballot = heads(10, 90);
        check("a failing bill adds no law",
              !enact(failing, code, Threshold{0.5, 0}, 1001, next_id).passed && code.size() == 1);

        BillRecord repeal;
        repeal.id = 11;
        repeal.repeal = true;
        repeal.target_law_id = code[0].id;
        repeal.ballot = heads(80, 20);
        Outcome r = enact(repeal, code, Threshold{0.5, 0}, 2000, next_id);
        check("a repeal ends the law", r.passed && code[0].valid_end == 2000);
        check("the repealed law is kept on the record, not deleted", code.size() == 1);
        check("repealing an already repealed law does nothing",
              !enact(repeal, code, Threshold{0.5, 0}, 3000, next_id).passed);
    }

    // Article V: the convention is a popular vote, not delegates.
    {
        std::vector<ConventionOption> options;
        ConventionOption a; a.id = 1; a.title = "Option A"; a.ballot = heads(80, 20);
        ConventionOption b; b.id = 2; b.title = "Option B"; b.ballot = heads(60, 40);
        options.push_back(a);
        options.push_back(b);

        ConventionResult r = hold_convention(heads(70, 30), options,
                                             Threshold{0.667, 0}, Threshold{0.75, 0});
        check("70% calls the convention (two thirds needed)", r.convention_called);
        check("the 80% option ratifies (three quarters needed)", r.any_option_passed);
        check("the winning option is the one that cleared the bar", r.winning_option_id == 1);
        check("the 60% option does not ratify", !r.option_outcomes[1].passed);
    }
    {
        std::vector<ConventionOption> options;
        ConventionOption a; a.id = 1; a.ballot = heads(90, 10);
        options.push_back(a);

        ConventionResult r = hold_convention(heads(55, 45), options,
                                             Threshold{0.667, 0}, Threshold{0.75, 0});
        check("55% does not call the convention", !r.convention_called);
        check("no option ratifies when the convention was not called", !r.any_option_passed);
        check("the record says why",
              r.option_outcomes[0].reason.find("not called") != std::string::npos);
    }

    std::printf("----------------------------------------------------------------\n");
    std::printf("  %d passed, %d failed\n\n", passed, failed);
    return failed ? 1 : 0;
}
