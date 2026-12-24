#include "NOMGR.hpp"

#include <cstdio>
#include <string>

using nomgr::Grade;

static int passed = 0, failed = 0;
static void check(const std::string& l, bool c) {
    if (c) { ++passed; std::printf("  PASS  %s\n", l.c_str()); }
    else { ++failed; std::printf("  FAIL  %s\n", l.c_str()); }
}

static Grade grade(long long pledged, long long promised, long long well, long long badly, long long people, long long overdue = 0) {
    nomgr::InsurerRecord r;
    r.pledged = pledged; r.promised = promised; r.paid_well = well;
    r.paid_badly = badly; r.people_paid = people; r.overdue = overdue;
    return nomgr::rate_insurer(r).grade;
}

int main() {
    std::printf("\nINSURER CREDIT RATINGS\n--------------------------------------------------------\n");

    // --- the arithmetic ---------------------------------------------------
    check("full backing, a clean record and many people paid is AAA", grade(100, 100, 60, 0, 50) == Grade::AAA);
    check("a new insurer with full backing is BBB", grade(100, 100, 0, 0, 0) == Grade::BBB);
    check("nothing pledged is CCC", grade(0, 0, 60, 0, 50) == Grade::CCC && grade(0, 100, 60, 0, 50) == Grade::CCC);
    check("half backing holds a perfect record at A",
          grade(50, 100, 60, 0, 50) == Grade::A && grade(49, 100, 60, 0, 50) == Grade::BBB);
    check("a mountain of gold does not excuse late payment", grade(9000, 100, 70, 30, 50) == Grade::CCC);
    check("one bad claim early on is BB, not ruin", grade(100, 100, 1, 1, 2) == Grade::BB);
    check("one overdue claim is default, whatever else is true", grade(9000, 100, 999, 0, 500, 1) == Grade::D);
    check("grades have names", std::string(nomgr::to_string(Grade::AAA)) == "AAA" && std::string(nomgr::to_string(Grade::D)) == "D");

    // --- on the record -----------------------------------------------------
    Market* m = create_market();
    m->credit_rules.claim_deadline = 21;             // this test counts in days
    m->credit_rules.look_back = 1000;
    auto join = [&](bool person) {
        Participant* p = person ? create_person(m) : create_participant(m);
        simp_participant_vector_append(&m->participants, &m->participants_vtop, &m->participants_vcap, p);
        return p->id;
    };
    const __int64 insurer = join(false), rival = join(false), ann = join(true), ben = join(true);
    Vault* vault = new Vault();
    vault->gold_deposits = simp_gold_deposit_vector_create(4);
    vault->gold_deposits_vtop = -1;
    vault->gold_deposits_vcap = 4;
    for (__int64 id : {901, 902, 903}) {
        Gold_Deposit* d = new Gold_Deposit();
        d->id = id;
        d->gold_milligram_value = 1000;
        simp_gold_deposit_vector_append(&vault->gold_deposits, &vault->gold_deposits_vtop, &vault->gold_deposits_vcap, d);
    }
    auto rating = [&](__int64 now) { return insurer_rating(m, vault, insurer, now); };
    auto policy = [&](__int64 holder, __int64 protects, __int64 mg) {
        return issue_insurance_policy(m, insurer, holder, protects, mg, 0, 0)->id;
    };

    check("an insurer starts at CCC", rating(0).grade == Grade::CCC);
    check("only gold in the vault can be pledged", !pledge_gold(m, vault, insurer, 555) && !pledge_gold(m, vault, 98765, 901));
    check("pledging gold raises it to BBB", pledge_gold(m, vault, insurer, 901) && rating(0).grade == Grade::BBB);
    check("the same gold cannot be pledged twice", !pledge_gold(m, vault, rival, 901) && !pledge_gold(m, vault, insurer, 901));

    const __int64 first = policy(ann, ben, 1000);
    policy(ann, ben, 3000);
    check("promising four times the gold drops it to BB", rating(0).grade == Grade::BB && insurer_record(m, vault, insurer, 0).promised == 4000);
    check("gold behind promises cannot be taken back", !release_gold(m, vault, insurer, 901, 0));
    pledge_gold(m, vault, insurer, 902);
    check("more gold raises it again", rating(0).grade == Grade::BBB && rating(0).backing == Grade::A);

    // --- offers can ask for a rating ----------------------------------------
    auto wants = [&](Grade g) {
        __int64 need[1] = {first};
        make_offer(m, ben, nullptr, -1, 0, nullptr, -1, 0, nullptr, -1, 0, nullptr, -1, 0, nullptr, -1, 0,
                   0, 0, 0, 0, 0, nullptr, -1, 0, nullptr, -1, 0, nullptr, -1, 0, nullptr, -1, 0, nullptr, -1, 0,
                   nullptr, -1, 0, need, 0, 1);
        const __int64 id = m->barter_system->offers[m->barter_system->offers_vtop]->id;
        require_insurer_grade(m, id, g);
        return id;
    };
    auto clears = [&](__int64 offer, __int64 now) { return check_trade(create_trade_check(m, vault, offer, now)); };
    const __int64 easy = wants(Grade::CCC), fussy = wants(Grade::BBB), fussier = wants(Grade::A);
    check("an offer clears when the insurer is rated highly enough", clears(easy, 0) && clears(fussy, 0));
    check("and not when it is rated lower than the offer asks", !clears(fussier, 0));

    // --- claims -------------------------------------------------------------
    check("only the person protected can claim", file_insurance_claim(m, first, ann, 100, 5, 5) == -1);
    check("no more than the limit, and not for the future",
          file_insurance_claim(m, first, ben, 1001, 5, 5) == -1 && file_insurance_claim(m, first, ben, 100, 6, 5) == -1);
    const __int64 c1 = file_insurance_claim(m, first, ben, 600, 5, 5);
    check("claims on one policy cannot add up to more than its limit",
          c1 != -1 && file_insurance_claim(m, first, ben, 401, 5, 5) == -1);
    check("a claim within its deadline does no harm", rating(26).grade == Grade::BBB && clears(fussy, 26));
    check("one day later the insurer is in default", rating(27).grade == Grade::D);
    check("and its policies satisfy nobody", !clears(easy, 27) && !clears(fussy, 27));
    check("the insurer cannot confirm its own payment", !confirm_insurance_claim_paid(m, insurer, c1, 30));
    check("the person paid can", confirm_insurance_claim_paid(m, ben, c1, 30) && !confirm_insurance_claim_paid(m, ben, c1, 30));
    check("paying ends the default but late payment is remembered", rating(30).grade == Grade::BB && clears(easy, 30) && !clears(fussy, 30));
    check("until it is old enough to forget", rating(1030).grade == Grade::BB && rating(1031).grade == Grade::BBB);

    // Refusing is not a way out.
    const __int64 p2 = policy(ann, ben, 100), c2 = file_insurance_claim(m, p2, ben, 100, 40, 40);
    check("only the policy's insurer can refuse", !refuse_insurance_claim(m, rival, c2, 45) && refuse_insurance_claim(m, insurer, c2, 45));
    check("a refused claim is not overdue", insurer_record(m, vault, insurer, 100).overdue == 0);
    check("the people can uphold it", judge_insurance_claim(m, c2, true, 100) && !judge_insurance_claim(m, c2, true, 110));
    check("then the deadline runs again", rating(121).grade != Grade::D && rating(122).grade == Grade::D);
    confirm_insurance_claim_paid(m, ben, c2, 115);
    check("even paid promptly, a wrongly refused claim counts against it", insurer_record(m, vault, insurer, 115).paid_badly == 2);

    // Nor is a false claim a weapon.
    const __int64 p3 = policy(ann, ben, 100), c3 = file_insurance_claim(m, p3, ben, 100, 120, 120);
    check("the people can dismiss a claim", judge_insurance_claim(m, c3, false, 125) && !judge_insurance_claim(m, c3, true, 126));
    check("and it leaves no mark", rating(200).grade == rating(115).grade && insurer_record(m, vault, insurer, 200).overdue == 0);

    // Nor is cancelling.
    const __int64 p4 = policy(ann, ben, 100);
    cancel_insurance_policy(m, insurer, p4, 150);
    check("cancelling does not escape an earlier loss",
          file_insurance_claim(m, p4, ben, 100, 149, 160) != -1 && file_insurance_claim(m, policy(ann, ben, 1), ben, 1, 149, 160) != -1);
    check("but a loss afterwards is not covered", file_insurance_claim(m, p4, ben, 1, 150, 160) == -1);

    // --- pledged gold --------------------------------------------------------
    {
        Voucher gold = {};
        gold.title_vtop = gold.description_vtop = gold.media_url_vtop = -1;
        gold.gold_milligram_value = 1000;
        auto gives = [&](__int64 n) {
            __int64 count[1] = {n};
            make_offer(m, ann, nullptr, -1, 0, &gold, 0, 1, count, 0, 1, nullptr, -1, 0, nullptr, -1, 0,
                       0, 0, 0, 0, 0, nullptr, -1, 0, nullptr, -1, 0, nullptr, -1, 0, nullptr, -1, 0, nullptr, -1, 0, nullptr, -1, 0);
            return m->barter_system->offers[m->barter_system->offers_vtop]->id;
        };
        check("pledged gold cannot also be traded", clears(gives(1), 0) && !clears(gives(2), 0));
        vault->gold_deposits_vtop = 0;               // two of the three deposits leave the vault
        check("a pledge counts only while the gold is there", insurer_record(m, vault, insurer, 200).pledged == 1000);
        vault->gold_deposits_vtop = 2;
    }
    {
        pledge_gold(m, vault, rival, 903);
        check("an insurer that owes nothing can take its gold back",
              !release_gold(m, vault, insurer, 903, 0) && release_gold(m, vault, rival, 903, 0) &&
              insurer_rating(m, vault, rival, 0).grade == Grade::CCC);
    }

    // --- experience is counted in people ---------------------------------------
    {
        Market* k = create_market();
        k->credit_rules.claim_deadline = 21;
        auto add = [&](bool person) {
            Participant* p = person ? create_person(k) : create_participant(k);
            simp_participant_vector_append(&k->participants, &k->participants_vtop, &k->participants_vcap, p);
            return p->id;
        };
        const __int64 ins = add(false), holder = add(true);
        pledge_gold(k, vault, ins, 901);
        auto pay = [&](__int64 who) {
            Insurance_Policy* p = issue_insurance_policy(k, ins, holder, who, 10, 0, 0);
            confirm_insurance_claim_paid(k, who, file_insurance_claim(k, p->id, who, 10, 1, 1), 2);
            cancel_insurance_policy(k, ins, p->id, 2);
        };
        const __int64 friend_ = add(true);
        for (int i = 0; i < 60; i++) { pay(friend_); pay(add(false)); }
        check("paying one friend, or many companies, proves little",
              insurer_record(k, vault, ins, 3).people_paid == 1 && insurer_rating(k, vault, ins, 3).grade == Grade::BBB);
        for (int i = 0; i < 9; i++) pay(add(true));
        check("ten people make A", insurer_rating(k, vault, ins, 3).grade == Grade::A);
        for (int i = 0; i < 40; i++) pay(add(true));
        check("fifty make AAA", insurer_rating(k, vault, ins, 3).grade == Grade::AAA);
    }

    std::printf("--------------------------------------------------------\n  %d passed, %d failed\n\n", passed, failed);
    return failed ? 1 : 0;
}
