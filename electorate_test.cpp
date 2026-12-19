#include "market_electorate.hpp"

#include <cstdio>
#include <string>

using namespace nomgr;

static int passed = 0, failed = 0;
static void check(const std::string& l, bool c) {
    if (c) { ++passed; std::printf("  PASS  %s\n", l.c_str()); }
    else { ++failed; std::printf("  FAIL  %s\n", l.c_str()); }
}

static Participant* add(Market* m, Participant* p) {
    simp_participant_vector_append(&m->participants, &m->participants_vtop,
                                   &m->participants_vcap, p);
    return p;
}

int main() {
    std::printf("\nTHE ROLL -- HUMAN PERSONS ONLY, ONE VOTE EACH\n");
    std::printf("----------------------------------------------------------------\n");

    Market* market = create_market();
    const __int64 state_id = market->participants[0]->id;

    Participant* alice = add(market, create_person(market));
    Participant* bob   = add(market, create_person(market));
    Participant* acme  = add(market, create_participant(market));   // a corporation
    Participant* trust = add(market, create_participant(market));   // a trust

    // Bob is rich; Alice holds nothing. That must make no difference.
    create_account(market, 0, nullptr, nullptr, -1, 16, -1, 16);
    create_account(market, 50000000, nullptr, nullptr, -1, 16, -1, 16);

    Electorate roll = electorate_from_market(market);
    check("people are enrolled", roll.eligible(alice->id) && roll.eligible(bob->id));
    check("the state is not a person and does not vote", !roll.eligible(state_id));
    check("corporations and trusts do not vote", !roll.eligible(acme->id) && !roll.eligible(trust->id));
    check("the roll is exactly the human persons", roll.size() == 2);

    BallotBox box(roll);
    box.cast(alice->id, Choice::For);
    box.cast(bob->id, Choice::Against);
    check("an entity cannot cast a vote", box.cast(acme->id, Choice::Against) == CastResult::NotEligible);
    Ballot b = box.ballot();
    check("the poorest and the richest person count the same", b.heads_for == 1 && b.heads_against == 1);

    std::printf("----------------------------------------------------------------\n");
    std::printf("  %d passed, %d failed\n\n", passed, failed);
    return failed ? 1 : 0;
}
