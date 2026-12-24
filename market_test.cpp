// market_test.cpp -- exercise the wired market layer.
//
// NOMGR.cpp has an empty main(), so nothing here was ever run. This drives the
// pieces that were wired to the new trade check.

#include "NOMGR.hpp"
#include "triggerable.hpp"

#include <cstdio>
#include <string>

static int passed = 0, failed = 0;
static void check(const std::string& l, bool c) {
    if (c) { ++passed; std::printf("  PASS  %s\n", l.c_str()); }
    else { ++failed; std::printf("  FAIL  %s\n", l.c_str()); }
}

int main() {
    std::printf("\nMARKET LAYER\n--------------------------------------------------------\n");

    Market* market = create_market();
    check("market is created", market != nullptr);
    check("market has a barter system", market && market->barter_system != nullptr);
    check("market has an id pool", market && market->id_pool != nullptr);

    Participant* a = create_participant(market);
    Participant* b = create_participant(market);
    check("participants are created", a && b);
    check("participants get distinct ids", a && b && a->id != b->id);

    // Register them so the market can see them.
    simp_participant_vector_append(&(market->participants),
                                   &(market->participants_vtop),
                                   &(market->participants_vcap), a);
    simp_participant_vector_append(&(market->participants),
                                   &(market->participants_vtop),
                                   &(market->participants_vcap), b);
    check("participants are registered", market->participants_vtop == 2);  // create_market adds the state participant

    // --- the add/remove round trip that was broken -----------------------
    create_require_participant(market, a->id, 4242);
    check("require is added", a->require_vtop == 0 && a->require[0] == 4242);

    create_require_participant(market, a->id, 4242);
    check("adding the same require twice is a no-op", a->require_vtop == 0);

    remove_require_participant(market, a->id, 4242);
    check("require is actually removed", a->require_vtop == -1);

    // Removing something absent must do nothing -- this used to walk off the
    // front of the array and decrement the count.
    const __int64 before = a->require_vtop;
    remove_require_participant(market, a->id, 999999);
    check("removing an absent require leaves the count alone",
          a->require_vtop == before);

    create_ban_participant(market, b->id, 77);
    check("ban is added", b->bans_vtop == 0 && b->bans[0] == 77);
    remove_ban_participant(market, b->id, 77);
    check("ban is actually removed", b->bans_vtop == -1);
    const __int64 bbefore = b->bans_vtop;
    remove_ban_participant(market, b->id, 555);
    check("removing an absent ban leaves the count alone", b->bans_vtop == bbefore);

    // --- the trade check, through the market ------------------------------
    Vault* vault = new Vault();
    vault->gold_deposits = simp_gold_deposit_vector_create(4);
    vault->gold_deposits_vtop = -1;
    vault->gold_deposits_vcap = 4;
    Gold_Deposit* d = new Gold_Deposit();
    d->id = 1;
    d->gold_milligram_value = 1000;
    simp_gold_deposit_vector_append(&(vault->gold_deposits),
                                    &(vault->gold_deposits_vtop),
                                    &(vault->gold_deposits_vcap), d);
    check("vault holds one 1000 mg deposit", vault->gold_deposits_vtop == 0);

    Offer* offer = new Offer();
    offer->id = 500;
    offer->gives_gold_milligram_value = 400;
    offer->require = simp_vector_create(4);  offer->require_vtop = -1; offer->require_vcap = 4;
    offer->bans = simp_vector_create(4);     offer->bans_vtop = -1;    offer->bans_vcap = 4;
    offer->participants_require = simp_vector_create(4);
    offer->participants_require_vtop = -1;   offer->participants_require_vcap = 4;
    offer->participants_ban = simp_vector_create(4);
    offer->participants_ban_vtop = -1;       offer->participants_ban_vcap = 4;
    offer->insurance_policies_required = simp_vector_create(4);
    offer->insurance_policies_required_vtop = -1;
    offer->insurance_policies_required_vcap = 4;
    offer->insurance_policies_accepted = simp_vector_create(4);
    offer->insurance_policies_accepted_vtop = -1;
    offer->insurance_policies_accepted_vcap = 4;
    offer->insurance_policies_applied = simp_vector_create(4);
    offer->insurance_policies_applied_vtop = -1;
    offer->insurance_policies_applied_vcap = 4;
    simp_offer_vector_append(&(market->barter_system->offers),
                             &(market->barter_system->offers_vtop),
                             &(market->barter_system->offers_vcap), offer);

    Trade_Check* tc = create_trade_check(market, vault, offer->id);
    check("trade check is created", tc && tc->offer_id == 500);
    check("offer wanting 400 of 1000 mg is triggerable", check_trade(tc));

    // Now ask for more gold than the vault holds.
    offer->gives_gold_milligram_value = 5000;
    check("offer wanting 5000 of 1000 mg is refused", !check_trade(tc));

    // Back within budget. An offer that both REQUIRES and BANS the same
    // participant is self-contradictory and must be refused. (Banning someone
    // who is not party to the trade is vacuous, and correctly allowed -- a ban
    // stops a trade, it does not expel a person from the market.)
    offer->gives_gold_milligram_value = 400;
    offer->participants_require = simp_vector_create(4);
    offer->participants_require_vtop = -1;
    offer->participants_require_vcap = 4;
    simp_vector_append(&(offer->participants_require), &(offer->participants_require_vtop),
                       &(offer->participants_require_vcap), b->id);
    check("offer requiring b alone is fine", check_trade(tc));

    simp_vector_append(&(offer->participants_ban), &(offer->participants_ban_vtop),
                       &(offer->participants_ban_vcap), b->id);
    check("offer both requiring and banning b is refused", !check_trade(tc));

    // Remove the ban and it should clear again -- this only works because the
    // remove functions were fixed.
    offer->participants_ban_vtop = -1;
    check("clearing the ban makes it triggerable again", check_trade(tc));

    // Unknown offer id.
    // --- an offer inherits the standing of whoever posted it --------------
    //
    // An offer is made BY participants, so it carries their standing. If a
    // counterparty boycotts one of them, the trade cannot clear. A boycott by
    // someone NOT party to the trade must not block it -- a boycott means "I
    // will not trade with you", not "you are expelled from the market".
    {
        Offer* o2 = new Offer();
        o2->id = 600;
        o2->gives_gold_milligram_value = 100;
        o2->require = simp_vector_create(4);  o2->require_vtop = -1; o2->require_vcap = 4;
        o2->bans = simp_vector_create(4);     o2->bans_vtop = -1;    o2->bans_vcap = 4;
        o2->participants_require = simp_vector_create(4);
        o2->participants_require_vtop = -1;   o2->participants_require_vcap = 4;
        o2->participants_ban = simp_vector_create(4);
        o2->participants_ban_vtop = -1;       o2->participants_ban_vcap = 4;
        o2->insurance_policies_required = simp_vector_create(4);
        o2->insurance_policies_required_vtop = -1;
        o2->insurance_policies_required_vcap = 4;
        o2->insurance_policies_accepted = simp_vector_create(4);
        o2->insurance_policies_accepted_vtop = -1;
        o2->insurance_policies_accepted_vcap = 4;
        o2->insurance_policies_applied = simp_vector_create(4);
        o2->insurance_policies_applied_vtop = -1;
        o2->insurance_policies_applied_vcap = 4;
        o2->participants_offering = simp_vector_create(4);
        o2->participants_offering_vtop = -1;  o2->participants_offering_vcap = 4;

        // a posts the offer; b is required as a counterparty
        simp_vector_append(&(o2->participants_offering),
                           &(o2->participants_offering_vtop),
                           &(o2->participants_offering_vcap), a->id);
        simp_vector_append(&(o2->participants_require),
                           &(o2->participants_require_vtop),
                           &(o2->participants_require_vcap), b->id);

        simp_offer_vector_append(&(market->barter_system->offers),
                                 &(market->barter_system->offers_vtop),
                                 &(market->barter_system->offers_vcap), o2);

        Trade_Check* tc2 = create_trade_check(market, vault, o2->id);
        check("an offer from an unencumbered participant triggers", check_trade(tc2));

        create_ban_participant(market, b->id, a->id);
        check("the boycott is recorded", b->bans_vtop == 0 && b->bans[0] == a->id);
        check("a's offer is refused while counterparty b boycotts a", !check_trade(tc2));

        remove_ban_participant(market, b->id, a->id);
        check("a's offer clears once the boycott is lifted", check_trade(tc2));

        Participant* c3 = create_participant(market);
        simp_participant_vector_append(&(market->participants),
                                       &(market->participants_vtop),
                                       &(market->participants_vcap), c3);
        create_ban_participant(market, c3->id, a->id);
        check("a boycott by a non-party does not block the trade", check_trade(tc2));
    }

    // --- a ban that is lifted can be placed again --------------------------
    create_ban_participant(market, b->id, 88);
    remove_ban_participant(market, b->id, 88);
    create_ban_participant(market, b->id, 88);
    check("a ban placed again after being lifted is recorded", b->bans_vtop == 0 && b->bans[0] == 88);
    remove_ban_participant(market, b->id, 88);
    create_require_participant(market, b->id, 88);
    remove_require_participant(market, b->id, 88);
    create_require_participant(market, b->id, 88);
    check("a require placed again after removal is recorded", b->require_vtop == 0 && b->require[0] == 88);
    remove_require_participant(market, b->id, 88);

    Participant* state = market->participants[0];
    create_ban_participant(market, 987654, 5);
    create_require_participant(market, 987654, 5);
    check("an unknown participant id does not change the state's entry",
          state->bans_vtop == -1 && state->require_vtop == -1);
    {
        Market* empty = create_market();
        create_ban_offer(empty, 1, 2);  create_require_offer(empty, 1, 2);
        remove_ban_offer(empty, 1, 2);  remove_require_offer(empty, 1, 2);
        check("bans and requires on a missing offer are ignored", empty->barter_system->offers_vtop == -1);
    }

    // --- a bank keeps both of its capacities ------------------------------
    {
        Bank* bank = create_bank(market, simp_vector_create(8), simp_vector_create(32), -1, 8, -1, 32);
        check("a bank records both capacities",
              bank->accounts_vcap == 8 && bank->account_holders_vcap == 32);
        for (__int64 i = 0; i < 40; i++)
            simp_vector_append(&bank->account_holders, &bank->account_holders_vtop, &bank->account_holders_vcap, i);
        check("a bank can take on more holders than it started with",
              bank->account_holders_vtop == 39 && bank->account_holders[39] == 39);
    }

    // --- building an offer from vouchers ----------------------------------
    {
        char title[] = "Bread";
        Voucher give[2] = {}, receive[1] = {};
        for (Voucher* v : {&give[0], &give[1], &receive[0]})
            v->title_vtop = v->description_vtop = v->media_url_vtop = -1;
        give[0].id = 50; give[0].classification = cold_grocery_food; give[0].gold_milligram_value = 100;
        give[0].title = title; give[0].title_vtop = 4; give[0].title_vcap = 6;
        give[0].valid_start = 20; give[0].valid_end = 90;
        give[1].id = 51; give[1].gold_milligram_value = 7;
        receive[0].id = 52; receive[0].gold_milligram_value = 11;
        __int64 gn[2] = {3, 2}, rn[1] = {4}, who[1] = {a->id}, party[1] = {b->id}, other[1] = {4321};
        // The offer applies a policy, so the policy has to be real.
        __int64 carried[1] = {issue_insurance_policy(market, b->id, a->id, b->id, 500, 0, 0)->id};

        auto build = [&](__int64* ban, __int64 ban_vtop) {
            return create_offer(market, who, 0, 1, give, 1, 2, gn, 1, 2, receive, 0, 1, rn, 0, 1,
                                10, 0, 7, 1, 12, other, 0, 1, carried, 0, 1,
                                party, 0, 1, ban, ban_vtop, 1, nullptr, -1, 0, other, 0, 1);
        };
        Offer* o = build(nullptr, -1);
        check("an offer is built", o != nullptr);
        check("its gold is each count times each value",
              o->gives_gold_milligram_value == 314 && o->receives_gold_milligram_value == 44);
        check("it keeps its vouchers, counts and kinds",
              o->gives_vtop == 1 && o->gives[1].id == 51 && o->gives_voucher_counts[0] == 3 &&
              o->receives_vtop == 0 && o->receives_voucher_counts[0] == 4 &&
              o->gives_classifications[0] == cold_grocery_food);
        title[0] = 'X';
        check("its text is its own copy", std::string(o->gives[0].title) == "Bread");
        check("it lasts only as long as the vouchers given", o->valid_start == 20 && o->valid_end == 90);
        check("it keeps its terms", o->subscription_interval == 7 && o->intervals == 12);
        check("it keeps its requires, bans and insurance",
              o->participants_offering_vtop == 0 && o->participants_offering[0] == a->id &&
              o->participants_require_vtop == 0 && o->participants_require[0] == b->id &&
              o->bans_vtop == 0 && o->bans[0] == 4321 && o->require_vtop == -1 &&
              o->insurance_policies_accepted_vtop == 0 && o->insurance_policies_applied_vtop == 0);

        simp_offer_vector_append(&(market->barter_system->offers), &(market->barter_system->offers_vtop),
                                 &(market->barter_system->offers_vcap), o);
        check("the vault covers it", check_trade(create_trade_check(market, vault, o->id, 50)));
        check("an offer does not clear before it starts",
              !check_trade(create_trade_check(market, vault, o->id, 19)) && check_trade(create_trade_check(market, vault, o->id, 20)));
        check("an expired offer does not clear",
              check_trade(create_trade_check(market, vault, o->id, 89)) && !check_trade(create_trade_check(market, vault, o->id, 90)));
        check("nor by the system clock", !check_trade(create_trade_check(market, vault, o->id)));
        Offer* clash = build(party, 0);
        simp_offer_vector_append(&(market->barter_system->offers), &(market->barter_system->offers_vtop),
                                 &(market->barter_system->offers_vcap), clash);
        check("an offer's own ban is enforced", !check_trade(create_trade_check(market, vault, clash->id, 50)));

        gn[0] = -3;
        check("a negative count is refused", build(nullptr, -1) == nullptr);
        gn[0] = 9223372036854775807LL;
        check("a total too large to add up is refused", build(nullptr, -1) == nullptr);
        gn[0] = 3;

        Offer* bare = create_offer(market, nullptr, -1, 0, nullptr, -1, 0, nullptr, -1, 0, nullptr, -1, 0, nullptr, -1, 0,
                                   5, 9, 0, 0, 0, nullptr, -1, 0, nullptr, -1, 0, nullptr, -1, 0, nullptr, -1, 0,
                                   nullptr, -1, 0, nullptr, -1, 0);
        check("an empty offer keeps the dates it was given", bare && bare->valid_start == 5 && bare->valid_end == 9);

        auto post = [&](__int64 poster) {
            const __int64 had = market->barter_system->offers_vtop;
            make_offer(market, poster, nullptr, -1, 0, give, 1, 2, gn, 1, 2, receive, 0, 1, rn, 0, 1,
                       0, 0, 0, 0, 0, nullptr, -1, 0, nullptr, -1, 0, nullptr, -1, 0, nullptr, -1, 0,
                       nullptr, -1, 0, nullptr, -1, 0);
            return market->barter_system->offers_vtop - had;
        };
        check("a participant can post an offer", post(a->id) == 1);
        Offer* last = market->barter_system->offers[market->barter_system->offers_vtop];
        check("the poster is one of those making it",
              last->participants_offering_vtop == 0 && last->participants_offering[0] == a->id);
        check("someone outside the market cannot post", post(987654) == 0);
    }

    // --- insurance policies are checked against the register ---------------
    {
        Market* m = create_market();
        auto person = [&]() {
            Participant* p = create_person(m);
            simp_participant_vector_append(&m->participants, &m->participants_vtop, &m->participants_vcap, p);
            return p->id;
        };
        const __int64 ann = person(), ben = person(), cat = person(), insurer = person();

        auto post = [&](__int64 who, __int64 applies, __int64 needs, __int64 accepts, __int64 needs_offer) {
            __int64 a_[1] = {applies}, n_[1] = {needs}, c_[1] = {accepts}, o_[1] = {needs_offer};
            make_offer(m, who, nullptr, -1, 0, nullptr, -1, 0, nullptr, -1, 0, nullptr, -1, 0, nullptr, -1, 0,
                       0, 0, 0, 0, 0, c_, accepts < 0 ? -1 : 0, 1, a_, applies < 0 ? -1 : 0, 1,
                       nullptr, -1, 0, nullptr, -1, 0, o_, needs_offer < 0 ? -1 : 0, 1, nullptr, -1, 0,
                       n_, needs < 0 ? -1 : 0, 1);
            return m->barter_system->offers[m->barter_system->offers_vtop];
        };
        auto clears = [&](Offer* o, __int64 now) { return check_trade(create_trade_check(m, vault, o->id, now)); };

        // Nobody can make a policy real by saying so.
        Offer* needs = post(ben, -1, 7000, -1, -1);
        check("an offer keeps the policies it requires",
              needs->insurance_policies_required_vtop == 0 && needs->insurance_policies_required[0] == 7000);
        check("a required policy nobody issued stops the trade", !clears(needs, 50));
        Offer* chained = post(cat, -1, -1, -1, needs->id);
        check("and stops an offer that depends on it", !clears(chained, 50));
        Offer* liar = post(ann, 7000, -1, -1, -1);
        check("an offer applying a made-up policy cannot trigger", !clears(liar, 50));
        check("and does not make it real for anyone else", !clears(needs, 50));
        post(cat, -1, -1, 7000, -1);
        check("nor does an offer that says it accepts it", !clears(needs, 50));
        check("an offer that involves no policy is unaffected", clears(post(ann, -1, -1, -1, -1), 50));

        // Ann insures her promise to Ben from 10 until 90.
        Insurance_Policy* real = issue_insurance_policy(m, insurer, ann, ben, 500, 10, 90);
        Offer* carries = post(ann, real->id, -1, -1, -1);
        Offer* wants = post(ben, -1, real->id, -1, -1);
        Offer* after = post(cat, -1, -1, -1, wants->id);
        check("both sides clear on a policy in force", clears(carries, 50) && clears(wants, 50) && clears(after, 50));
        check("not before it starts", !clears(carries, 9) && !clears(wants, 9) && clears(wants, 10));
        check("not once it ends", clears(wants, 89) && !clears(wants, 90) && !clears(carries, 90));
        check("someone else cannot apply Ann's policy", !clears(post(cat, real->id, -1, -1, -1), 50));
        check("a policy that protects Ben is no use to Cat", !clears(post(cat, -1, real->id, -1, -1), 50));

        check("only its insurer can cancel it",
              !cancel_insurance_policy(m, ann, real->id) && clears(wants, 50));
        check("cancelling it stops both sides", cancel_insurance_policy(m, insurer, real->id, 40) &&
              !clears(carries, 50) && !clears(wants, 50) && !clears(after, 50));
        check("but it still covered the time before", insurance_policy_in_force(m, real->id, 39));
        check("it cannot be cancelled twice", !cancel_insurance_policy(m, insurer, real->id));

        // The queue asks again on dequeue, and the clock has moved on by then.
        Insurance_Policy* open_ended = issue_insurance_policy(m, insurer, ann, ben, 500, 0, 0);
        Trade_Check* queued = create_trade_check(m, vault, post(ben, -1, open_ended->id, -1, -1)->id);
        check("with no time given the system clock is used", check_trade(queued));
        open_ended->valid_end = 1000;            // 1970
        check("a policy that expired while queued is caught", !check_trade(queued));

        // An offer that has run out takes down what depends on it.
        Offer* base = post(cat, -1, -1, -1, -1);
        Offer* on_top = post(cat, -1, -1, -1, base->id);
        base->valid_end = 60;
        check("an offer that needs an expired offer cannot clear", clears(on_top, 59) && !clears(on_top, 60));

        check("nobody insures themselves", !issue_insurance_policy(m, ann, ann, ben, 500, 0, 0));
        check("strangers, empty limits and backward dates are refused",
              !issue_insurance_policy(m, 98765, ann, ben, 500, 0, 0) &&
              !issue_insurance_policy(m, insurer, 98765, ben, 500, 0, 0) &&
              !issue_insurance_policy(m, insurer, ann, 98765, 500, 0, 0) &&
              !issue_insurance_policy(m, insurer, ann, ben, 0, 0, 0) &&
              !issue_insurance_policy(m, insurer, ann, ben, 500, 90, 90));
        __int64 last = 0;
        for (int i = 0; i < 100; i++) last = issue_insurance_policy(m, insurer, ann, ben, 1, 0, 0)->id;
        check("the register grows", insurance_policy_in_force(m, last, 5) && find_insurance_policy(m, real->id) == real);
    }

    Trade_Check* bad = create_trade_check(market, vault, 99999);
    check("a trade check for an unknown offer is refused", !check_trade(bad));

    std::printf("--------------------------------------------------------\n");
    std::printf("  %d passed, %d failed\n\n", passed, failed);
    return failed ? 1 : 0;
}
