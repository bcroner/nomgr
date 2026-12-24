// NOMGR.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#ifndef __NOMGR_C__
#define __NOMGR_C__

#include "NOMGR.hpp"
#include "triggerable.hpp"

#include <algorithm>
#include <ctime>
#include <iostream>
#include <map>
#include <set>
#include <future>
#include <list>
#include <random>
#include <stdio.h>
#include <thread>
#include <condition_variable>
#include <mutex>
#include <atomic>
#include <vector>
#include <functional>

Article_V_Option** simp_article_v_option_vector_create(__int64 init_sz) {

    Article_V_Option** ret = new Article_V_Option*[init_sz];
    return ret;

}

Article_V_Option* simp_article_v_option_vector_read(Article_V_Option** v, __int64 vtop, __int64 vcap, __int64 loc) {

    if (loc > vtop)
        return 0;

    return v[loc];
}

void simp_article_v_option_vector_append(Article_V_Option*** v, __int64* vtop, __int64* vcap, Article_V_Option* data) {

    *vtop = *vtop + 1;

    if (*vtop < *vcap)
        (*v)[*vtop] = data;
    else {
        Article_V_Option** newv = new Article_V_Option * [*vcap * 2];
        for (__int64 i = 0; i < *vcap * 2; i++)
            newv[i] = 0;
        for (__int64 i = 0; i < *vcap; i++)
            newv[i] = (*v)[i];
        *vcap = *vcap * 2;
        delete[](*v);
        *v = newv;
        (*v)[*vtop] = data;
    }

}

Voucher** simp_voucher_vector_create(__int64 init_sz) {

    Voucher** ret = new Voucher * [init_sz];
    return ret;

}

Voucher* simp_voucher_vector_read(Voucher** v, __int64 vtop, __int64 vcap, __int64 loc) {

    if (loc > vtop)
        return 0;

    return v[loc];
}

void simp_voucher_vector_append(Voucher*** v, __int64* vtop, __int64* vcap, Voucher* data) {

    *vtop = *vtop + 1;

    if (*vtop < *vcap)
        (*v)[*vtop] = data;
    else {
        Voucher** newv = new Voucher * [*vcap * 2];
        for (__int64 i = 0; i < *vcap * 2; i++)
            newv[i] = 0;
        for (__int64 i = 0; i < *vcap; i++)
            newv[i] = (*v)[i];
        *vcap = *vcap * 2;
        delete[](*v);
        *v = newv;
        (*v)[*vtop] = data;
    }

}

Account** simp_account_vector_create(__int64 init_sz) {

    Account** ret = new Account * [init_sz];
    return ret;

}

Account* simp_account_vector_read(Account** v, __int64 vtop, __int64 vcap, __int64 loc) {

    if (loc > vtop)
        return 0;

    return v[loc];
}

void simp_account_vector_append(Account*** v, __int64* vtop, __int64* vcap, Account* data) {

    *vtop = *vtop + 1;

    if (*vtop < *vcap)
        (*v)[*vtop] = data;
    else {
        Account** newv = new Account * [*vcap * 2];
        for (__int64 i = 0; i < *vcap * 2; i++)
            newv[i] = 0;
        for (__int64 i = 0; i < *vcap; i++)
            newv[i] = (*v)[i];
        *vcap = *vcap * 2;
        delete[](*v);
        *v = newv;
        (*v)[*vtop] = data;
    }

}

Bank** simp_bank_vector_create(__int64 init_sz) {

    Bank** ret = new Bank*[init_sz];
    return ret;

}

Bank* simp_bank_vector_read(Bank** v, __int64 vtop, __int64 vcap, __int64 loc) {

    if (loc > vtop)
        return 0;

    return v[loc];
}

void simp_bank_vector_append(Bank*** v, __int64* vtop, __int64* vcap, Bank* data) {

    *vtop = *vtop + 1;

    if (*vtop < *vcap)
        (*v)[*vtop] = data;
    else {
        Bank** newv = new Bank*[*vcap * 2];
        for (__int64 i = 0; i < *vcap * 2; i++)
            newv[i] = 0;
        for (__int64 i = 0; i < *vcap; i++)
            newv[i] = (*v)[i];
        *vcap = *vcap * 2;
        delete[](*v);
        *v = newv;
        (*v)[*vtop] = data;
    }

}

Offer** simp_offer_vector_create(__int64 init_sz) {

    Offer** ret = new Offer*[init_sz];
    return ret;

}

Offer* simp_offer_vector_read(Offer** v, __int64 vtop, __int64 vcap, __int64 loc) {

    if (loc > vtop)
        return 0;

    return v[loc];
}

void simp_offer_vector_append(Offer*** v, __int64* vtop, __int64* vcap, Offer* data) {

    *vtop = *vtop + 1;

    if (*vtop < *vcap)
        (*v)[*vtop] = data;
    else {
        Offer** newv = new Offer * [*vcap * 2];
        for (__int64 i = 0; i < *vcap * 2; i++)
            newv[i] = 0;
        for (__int64 i = 0; i < *vcap; i++)
            newv[i] = (*v)[i];
        *vcap = *vcap * 2;
        delete[](*v);
        *v = newv;
        (*v)[*vtop] = data;
    }

}


Bill** simp_bill_vector_create(__int64 init_sz) {

    Bill** ret = new Bill*[init_sz];
    return ret;

}

Bill* simp_bill_vector_read(Bill** v, __int64 vtop, __int64 vcap, __int64 loc) {

    if (loc > vtop)
        return 0;

    return v[loc];
}

void simp_bill_vector_append(Bill*** v, __int64* vtop, __int64* vcap, Bill* data) {

    *vtop = *vtop + 1;

    if (*vtop < *vcap)
        (*v)[*vtop] = data;
    else {
        Bill** newv = new Bill* [*vcap * 2];
        for (__int64 i = 0; i < *vcap * 2; i++)
            newv[i] = 0;
        for (__int64 i = 0; i < *vcap; i++)
            newv[i] = (*v)[i];
        *vcap = *vcap * 2;
        delete[](*v);
        *v = newv;
        (*v)[*vtop] = data;
    }

}

Law** simp_law_vector_create(__int64 init_sz) {

    Law** ret = new Law*[init_sz];
    return ret;

}

Law* simp_law_vector_read(Law** v, __int64 vtop, __int64 vcap, __int64 loc) {

    if (loc > vtop)
        return 0;

    return v[loc];
}

void simp_law_vector_append(Law*** v, __int64* vtop, __int64* vcap, Law* data) {

    *vtop = *vtop + 1;

    if (*vtop < *vcap)
        (*v)[*vtop] = data;
    else {
        Law** newv = new Law * [*vcap * 2];
        for (__int64 i = 0; i < *vcap * 2; i++)
            newv[i] = 0;
        for (__int64 i = 0; i < *vcap; i++)
            newv[i] = (*v)[i];
        *vcap = *vcap * 2;
        delete[](*v);
        *v = newv;
        (*v)[*vtop] = data;
    }

}

Participant** simp_participant_vector_create(__int64 init_sz) {

    Participant** ret = new Participant* [init_sz];
    return ret;

}

Participant* simp_participant_vector_read(Participant** v, __int64 vtop, __int64 vcap, __int64 loc) {

    if (loc > vtop)
        return 0;

    return v[loc];
}

void simp_participant_vector_append(Participant*** v, __int64* vtop, __int64* vcap, Participant* data) {

    *vtop = *vtop + 1;

    if (*vtop < *vcap)
        (*v)[*vtop] = data;
    else {
        Participant** newv = new Participant * [*vcap * 2];
        for (__int64 i = 0; i < *vcap * 2; i++)
            newv[i] = 0;
        for (__int64 i = 0; i < *vcap; i++)
            newv[i] = (*v)[i];
        *vcap = *vcap * 2;
        delete[](*v);
        *v = newv;
        (*v)[*vtop] = data;
    }
}

Gold_Deposit** simp_gold_deposit_vector_create(__int64 init_sz) {

    Gold_Deposit** ret = new Gold_Deposit * [init_sz];
    return ret;

}

Gold_Deposit* simp_gold_deposit_vector_read(Gold_Deposit** v, __int64 vtop, __int64 vcap, __int64 loc) {

    if (loc > vtop)
        return 0;

    return v[loc];
}

void simp_gold_deposit_vector_append(Gold_Deposit*** v, __int64* vtop, __int64* vcap, Gold_Deposit* data) {

    *vtop = *vtop + 1;

    if (*vtop < *vcap)
        (*v)[*vtop] = data;
    else {
        Gold_Deposit** newv = new Gold_Deposit * [*vcap * 2];
        for (__int64 i = 0; i < *vcap * 2; i++)
            newv[i] = 0;
        for (__int64 i = 0; i < *vcap; i++)
            newv[i] = (*v)[i];
        *vcap = *vcap * 2;
        delete[](*v);
        *v = newv;
        (*v)[*vtop] = data;
    }
}

char* simp_char_vector_create(__int64 init_sz) {

    char* ret = new char[init_sz];
    return ret;

}

char simp_char_vector_read(char* v, __int64 vtop, __int64 vcap, __int64 loc) {

    if (loc > vtop)
        return 0;

    return v[loc];
}

void simp_char_vector_append(char** v, __int64* vtop, __int64* vcap, char data) {

    *vtop = *vtop + 1;

    if (*vtop < *vcap)
        (*v)[*vtop] = data;
    else {
        char* newv = new char[*vcap * 2];
        for (__int64 i = 0; i < *vcap * 2; i++)
            newv[i] = 0;
        for (__int64 i = 0; i < *vcap; i++)
            newv[i] = (*v)[i];
        *vcap = *vcap * 2;
        delete[](*v);
        *v = newv;
        (*v)[*vtop] = data;
    }

}

__int64* simp_vector_create(__int64 init_sz) {

    __int64* ret = new __int64[init_sz];
    return ret;

}

__int64 simp_vector_read(__int64* v, __int64 vtop, __int64 vcap, __int64 loc) {

    if (loc > vtop)
        return 0;

    return v[loc];
}

void simp_vector_append(__int64** v, __int64* vtop, __int64* vcap, __int64 data) {

    *vtop = *vtop + 1;

    if (*vtop < *vcap)
        (*v)[*vtop] = data;
    else {
        __int64* newv = new __int64[*vcap * 2];
        for (__int64 i = 0; i < *vcap * 2; i++)
            newv[i] = 0;
        for (__int64 i = 0; i < *vcap; i++)
            newv[i] = (*v)[i];
        *vcap = *vcap * 2;
        delete[](*v);
        *v = newv;
        (*v)[*vtop] = data;
    }

}

std::atomic_flag lock_flag = ATOMIC_FLAG_INIT;


void simp_queue_enqueue(Simp_Queue* queue, Simp_Queue* parm) {
	Simp_Queue* temp = queue->next;
	queue->next = parm;
	parm->next = temp;
}

Simp_Queue * simp_queue_dequeue(Simp_Queue* queue) {

	Simp_Queue* prev = queue;
    Simp_Queue* ret = queue->next;

    if (ret == nullptr)
		return nullptr;

    while (ret->next != nullptr){
		prev = prev->next;
        ret = ret->next;
	}

	prev->next = nullptr;

	// The second check. Offers queued earlier may already have taken the
	// resources, so triggerability is re-tested before anything is dispersed.
	if (check_trade(ret->data))
		return ret;

	return nullptr;

}

void make_offer(Market* market, __int64 participant_id, __int64* participants_offering, __int64 participants_offering_vtop, __int64 participants_offering_vcap, Voucher* give, __int64 give_vtop, __int64 give_vcap, __int64* give_voucher_counts, __int64 give_voucher_counts_vtop, __int64 give_voucher_counts_vcap, Voucher* receive, __int64 receive_vtop, __int64 receive_vcap, __int64* receive_voucher_counts, __int64 receive_voucher_counts_vtop, __int64 receive_voucher_counts_vcap,
    __int64 valid_start, __int64 valid_end, __int64 subscription_interval, __int64 interval_type, __int64 intervals,
    __int64* insurance_policies_accepted, __int64 insurance_policies_accepted_vtop, __int64 insurance_policies_accepted_vcap, __int64* insurance_policies_applied, __int64 insurance_policies_applied_vtop, __int64 insurance_policies_applied_vcap,
    __int64* participants_require, __int64 participants_require_vtop, __int64 participants_require_vcap, __int64* participants_ban, __int64 participants_ban_vtop, __int64 participants_ban_vcap,
    __int64* require, __int64 require_vtop, __int64 require_vcap, __int64* bans, __int64 bans_vtop, __int64 bans_vcap,
    __int64* insurance_policies_required, __int64 insurance_policies_required_vtop, __int64 insurance_policies_required_vcap) {

	// Only a participant of this market can post in it.
	bool known = false;
	for (__int64 i = 0; i <= market->participants_vtop; i++)
		if (market->participants[i]->id == participant_id)
			known = true;
	if (!known)
		return;

	Offer* offer = create_offer(market, participants_offering, participants_offering_vtop, participants_offering_vcap, give, give_vtop, give_vcap, give_voucher_counts, give_voucher_counts_vtop, give_voucher_counts_vcap, receive, receive_vtop, receive_vcap, receive_voucher_counts, receive_voucher_counts_vtop, receive_voucher_counts_vcap,
        valid_start, valid_end, subscription_interval, interval_type, intervals,
        insurance_policies_accepted, insurance_policies_accepted_vtop, insurance_policies_accepted_vcap, insurance_policies_applied, insurance_policies_applied_vtop, insurance_policies_applied_vcap,
        participants_require, participants_require_vtop, participants_require_vcap, participants_ban, participants_ban_vtop, participants_ban_vcap,
        require, require_vtop, require_vcap, bans, bans_vtop, bans_vcap,
        insurance_policies_required, insurance_policies_required_vtop, insurance_policies_required_vcap);

	if (!offer)
		return;

	// Whoever posts an offer is one of the people making it, so the offer
	// carries their standing even if they left themselves off the list.
	bool listed = false;
	for (__int64 i = 0; i <= offer->participants_offering_vtop; i++)
		if (offer->participants_offering[i] == participant_id)
			listed = true;
	if (!listed)
		simp_vector_append(&(offer->participants_offering), &(offer->participants_offering_vtop), &(offer->participants_offering_vcap), participant_id);

	simp_offer_vector_append(&(market->barter_system->offers), &(market->barter_system->offers_vtop), &(market->barter_system->offers_vcap), offer);
}

void create_require_participant(Market* market, __int64 participant_id, __int64 itm) {

    __int64 participant_ix = -1;

	for (__int64 i = 0; i <= market->participants_vtop; i++) {
		if (market->participants[i]->id == participant_id) {
			participant_ix = i;
			break;
		}
	}

	if (participant_ix == -1)        // unknown id: change nothing
		return;

	__int64 require_ix = -1;

	for (__int64 i = 0; i <= market->participants[participant_ix]->require_vtop; i++) {
		if (market->participants[participant_ix]->require[i] == itm) {
			require_ix = i;
			break;
		}
	}

    if (require_ix > -1)
        return;

	simp_vector_append(&(market->participants[participant_ix]->require), &(market->participants[participant_ix]->require_vtop), &(market->participants[participant_ix]->require_vcap), itm);

}

void create_require_offer(Market* market, __int64 offer_id, __int64 itm) {

    __int64 offer_ix = -1;

    for (__int64 i = 0; i <= market->barter_system->offers_vtop; i++) {
        if (market->barter_system->offers[i]->id == offer_id) {
            offer_ix = i;
            break;
        }
    }

    if (offer_ix == -1)        // unknown id: change nothing
        return;

    __int64 require_ix = -1;

    for (__int64 i = 0; i <= market->barter_system->offers[offer_ix]->require_vtop; i++) {
        if (market->barter_system->offers[offer_ix]->require[i] == itm) {
            require_ix = i;
            break;
        }
    }

    if (require_ix > -1)
        return;

    simp_vector_append(&(market->barter_system->offers[offer_ix]->require), &(market->barter_system->offers[offer_ix]->require_vtop), &(market->barter_system->offers[offer_ix]->require_vcap), itm);

}

void create_ban_participant(Market* market, __int64 participant_id, __int64 itm) {

    __int64 participant_ix = -1;

    for (__int64 i = 0; i <= market->participants_vtop; i++) {
        if (market->participants[i]->id == participant_id) {
            participant_ix = i;
            break;
        }
    }

    if (participant_ix == -1)        // unknown id: change nothing
        return;

    __int64 ban_ix = -1;

    for (__int64 i = 0; i <= market->participants[participant_ix]->bans_vtop; i++) {
        if (market->participants[participant_ix]->bans[i] == itm) {
            ban_ix = i;
            break;
        }
    }

    if (ban_ix > -1)
        return;

    simp_vector_append(&(market->participants[participant_ix]->bans), &(market->participants[participant_ix]->bans_vtop), &(market->participants[participant_ix]->bans_vcap), itm);

}
void create_ban_offer(Market* market, __int64 offer_id, __int64 itm) {

    __int64 offer_ix = -1;

    for (__int64 i = 0; i <= market->barter_system->offers_vtop; i++) {
        if (market->barter_system->offers[i]->id == offer_id) {
            offer_ix = i;
            break;
        }
    }

    if (offer_ix == -1)        // unknown id: change nothing
        return;

    __int64 ban_ix = -1;

    for (__int64 i = 0; i <= market->barter_system->offers[offer_ix]->bans_vtop; i++) {
        if (market->barter_system->offers[offer_ix]->bans[i] == itm) {
            ban_ix = i;
            break;
        }
    }

    if (ban_ix > -1)
        return;

    simp_vector_append(&(market->barter_system->offers[offer_ix]->bans), &(market->barter_system->offers[offer_ix]->bans_vtop), &(market->barter_system->offers[offer_ix]->bans_vcap), itm);

}

void remove_require_participant(Market* market, __int64 participant_id, __int64 itm) {

    __int64 participant_ix = -1;

    for (__int64 i = 0; i <= market->participants_vtop; i++) {
        if (market->participants[i]->id == participant_id) {
            participant_ix = i;
            break;
        }
    }

    if (participant_ix == -1)        // unknown id: change nothing
        return;

    __int64 require_ix = -1;

    for (__int64 i = 0; i <= market->participants[participant_ix]->require_vtop; i++) {
        if (market->participants[participant_ix]->require[i] == itm) {
            require_ix = i;
            break;
        }
    }

    if (require_ix == -1)        // not present: nothing to remove
        return;

    for (__int64 i = require_ix; i <= market->participants[participant_ix]->require_vtop - 1; i++)
        market->participants[participant_ix]->require[i] = market->participants[participant_ix]->require[i + 1];

    market->participants[participant_ix]->require_vtop--;

}

void remove_require_offer(Market* market, __int64 offer_id, __int64 itm) {

    __int64 offer_ix = -1;

    for (__int64 i = 0; i <= market->barter_system->offers_vtop; i++) {
        if (market->barter_system->offers[i]->id == offer_id) {
            offer_ix = i;
            break;
        }
    }

    if (offer_ix == -1)        // unknown id: change nothing
        return;

    __int64 require_ix = -1;

    for (__int64 i = 0; i <= market->barter_system->offers[offer_ix]->require_vtop; i++) {
        if (market->barter_system->offers[offer_ix]->require[i] == itm) {
            require_ix = i;
            break;
        }
    }

    if (require_ix == -1)        // not present: nothing to remove
        return;

    for (__int64 i = require_ix; i <= market->barter_system->offers[offer_ix]->require_vtop - 1; i++)
        market->barter_system->offers[offer_ix]->require[i] = market->barter_system->offers[offer_ix]->require[i + 1];

    market->barter_system->offers[offer_ix]->require_vtop--;

}

void remove_ban_participant(Market* market, __int64 participant_id, __int64 itm) {

    __int64 participant_ix = -1;

    for (__int64 i = 0; i <= market->participants_vtop; i++) {
        if (market->participants[i]->id == participant_id) {
            participant_ix = i;
            break;
        }
    }

    if (participant_ix == -1)        // unknown id: change nothing
        return;

    __int64 ban_ix = -1;

    for (__int64 i = 0; i <= market->participants[participant_ix]->bans_vtop; i++) {
        if (market->participants[participant_ix]->bans[i] == itm) {
            ban_ix = i;
            break;
        }
    }

    if (ban_ix == -1)        // not present: nothing to remove
        return;

    for (__int64 i = ban_ix; i <= market->participants[participant_ix]->bans_vtop - 1; i++)
        market->participants[participant_ix]->bans[i] = market->participants[participant_ix]->bans[i + 1];

    market->participants[participant_ix]->bans_vtop--;

}

void remove_ban_offer(Market* market, __int64 offer_id, __int64 itm) {

    __int64 offer_ix = -1;

    for (__int64 i = 0; i <= market->barter_system->offers_vtop; i++) {
        if (market->barter_system->offers[i]->id == offer_id) {
            offer_ix = i;
            break;
        }
    }

    if (offer_ix == -1)        // unknown id: change nothing
        return;

    __int64 ban_ix = -1;

    for (__int64 i = 0; i <= market->barter_system->offers[offer_ix]->bans_vtop; i++) {
        if (market->barter_system->offers[offer_ix]->bans[i] == itm) {
            ban_ix = i;
            break;
        }
    }

    if (ban_ix == -1)        // not present: nothing to remove
        return;

	for (__int64 i = ban_ix; i <= market->barter_system->offers[offer_ix]->bans_vtop - 1; i++)
		market->barter_system->offers[offer_ix]->bans[i] = market->barter_system->offers[offer_ix]->bans[i + 1];

    market->barter_system->offers[offer_ix]->bans_vtop--;

}

// --- copying what an offer is made of --------------------------------------
//
// An offer keeps its own copy of everything it is given, so the caller may free
// or reuse the originals. "vtop" is the index of the last item, -1 when empty.

static __int64 room_for(__int64 vtop) {
    return vtop + 2 > 16 ? vtop + 2 : 16;
}

static void copy_ids(__int64*& to, __int64& to_vtop, __int64& to_vcap, const __int64* from, __int64 from_vtop) {

    if (!from) from_vtop = -1;
    to_vcap = room_for(from_vtop);
    to_vtop = from_vtop;
    to = new __int64[to_vcap]();
    for (__int64 i = 0; i <= from_vtop; i++)
        to[i] = from[i];
}

static void copy_text(char*& to, __int64& to_vtop, __int64& to_vcap, const char* from, __int64 from_vtop) {

    if (!from) from_vtop = -1;
    to_vcap = room_for(from_vtop);
    to_vtop = from_vtop;
    to = new char[to_vcap]();        // zero filled, so always terminated
    for (__int64 i = 0; i <= from_vtop; i++)
        to[i] = from[i];
}

static Voucher copy_voucher(const Voucher& v) {

    Voucher c = v;
    copy_text(c.title, c.title_vtop, c.title_vcap, v.title, v.title_vtop);
    copy_text(c.description, c.description_vtop, c.description_vcap, v.description, v.description_vtop);
    copy_text(c.media_url, c.media_url_vtop, c.media_url_vcap, v.media_url, v.media_url_vtop);
    return c;
}

// Total gold value of one side: each voucher's value times how many of it.
// A voucher with no count given counts once. False when a count or value is
// negative or the total overflows: a negative would let an offer understate
// what it takes from the vault.
static bool side_value(const Voucher* v, __int64 vtop, const __int64* counts, __int64 counts_vtop, __int64& total) {

    const __int64 most = 9223372036854775807LL;
    total = 0;
    for (__int64 i = 0; i <= vtop; i++) {
        const __int64 n = counts && i <= counts_vtop ? counts[i] : 1;
        const __int64 each = v[i].gold_milligram_value;
        if (n < 0 || each < 0) return false;
        if (n > 0 && each > (most - total) / n) return false;
        total += n * each;
    }
    return true;
}

static void copy_side(Voucher*& to, __int64& to_vtop, __int64& to_vcap,
                      vocabumalary*& kinds, __int64& kinds_vtop, __int64& kinds_vcap,
                      __int64*& counts, __int64& counts_vtop, __int64& counts_vcap,
                      const Voucher* from, __int64 from_vtop, const __int64* from_counts, __int64 from_counts_vtop) {

    to_vcap = kinds_vcap = counts_vcap = room_for(from_vtop);
    to_vtop = kinds_vtop = counts_vtop = from_vtop;
    to = new Voucher[to_vcap]();
    kinds = new vocabumalary[kinds_vcap]();
    counts = new __int64[counts_vcap]();
    for (__int64 i = 0; i <= from_vtop; i++) {
        to[i] = copy_voucher(from[i]);
        kinds[i] = from[i].classification;
        counts[i] = from_counts && i <= from_counts_vtop ? from_counts[i] : 1;
    }
}

// Returns nullptr when a count or gold value is negative or too large to add up.
Offer* create_offer(Market* market, __int64* participants_offering, __int64 participants_offering_vtop, __int64 participants_offering_vcap, Voucher* give, __int64 give_vtop, __int64 give_vcap, __int64* give_voucher_counts, __int64 give_voucher_counts_vtop, __int64 give_voucher_counts_vcap, Voucher* receive, __int64 receive_vtop, __int64 receive_vcap, __int64* receive_voucher_counts, __int64 receive_voucher_counts_vtop, __int64 receive_voucher_counts_vcap,
    __int64 valid_start, __int64 valid_end, __int64 subscription_interval, __int64 interval_type, __int64 intervals,
    __int64* insurance_policies_accepted, __int64 insurance_policies_accepted_vtop, __int64 insurance_policies_accepted_vcap, __int64* insurance_policies_applied, __int64 insurance_policies_applied_vtop, __int64 insurance_policies_applied_vcap,
    __int64* participants_require, __int64 participants_require_vtop, __int64 participants_require_vcap, __int64* participants_ban, __int64 participants_ban_vtop, __int64 participants_ban_vcap,
    __int64* require, __int64 require_vtop, __int64 require_vcap, __int64* bans, __int64 bans_vtop, __int64 bans_vcap,
    __int64* insurance_policies_required, __int64 insurance_policies_required_vtop, __int64 insurance_policies_required_vcap) {

    if (!give) give_vtop = -1;
    if (!receive) receive_vtop = -1;

    __int64 gives_value = 0, receives_value = 0;
    if (!side_value(give, give_vtop, give_voucher_counts, give_voucher_counts_vtop, gives_value) ||
        !side_value(receive, receive_vtop, receive_voucher_counts, receive_voucher_counts_vtop, receives_value))
        return nullptr;

    Offer* offer = new Offer();

    offer->id = retrieve_offer_id(market->id_pool);
    offer->gives_gold_milligram_value = gives_value;
    offer->receives_gold_milligram_value = receives_value;

    copy_side(offer->gives, offer->gives_vtop, offer->gives_vcap,
              offer->gives_classifications, offer->gives_classifications_vtop, offer->gives_classifications_vcap,
              offer->gives_voucher_counts, offer->gives_voucher_counts_vtop, offer->gives_voucher_counts_vcap,
              give, give_vtop, give_voucher_counts, give_voucher_counts_vtop);
    copy_side(offer->receives, offer->receives_vtop, offer->receives_vcap,
              offer->receives_classifications, offer->receives_classifications_vtop, offer->receives_classifications_vcap,
              offer->receives_voucher_counts, offer->receive_voucher_counts_vtop, offer->receive_voucher_counts_vcap,
              receive, receive_vtop, receive_voucher_counts, receive_voucher_counts_vtop);

    // The offer stands while the caller says it does AND every voucher given is
    // good: the latest start and the earliest end. An end of 0 means no end, as
    // it does for laws.
    offer->valid_start = valid_start;
    offer->valid_end = valid_end;
    for (__int64 i = 0; i <= give_vtop; i++) {
        if (give[i].valid_start > offer->valid_start)
            offer->valid_start = give[i].valid_start;
        if (give[i].valid_end != 0 && (offer->valid_end == 0 || give[i].valid_end < offer->valid_end))
            offer->valid_end = give[i].valid_end;
    }

    offer->subscription_interval = subscription_interval;
    offer->interval_type = interval_type;
    offer->intervals = intervals;

    copy_ids(offer->participants_offering, offer->participants_offering_vtop, offer->participants_offering_vcap,
             participants_offering, participants_offering_vtop);
    copy_ids(offer->insurance_policies_accepted, offer->insurance_policies_accepted_vtop, offer->insurance_policies_accepted_vcap,
             insurance_policies_accepted, insurance_policies_accepted_vtop);
    copy_ids(offer->insurance_policies_applied, offer->insurance_policies_applied_vtop, offer->insurance_policies_applied_vcap,
             insurance_policies_applied, insurance_policies_applied_vtop);
    copy_ids(offer->insurance_policies_required, offer->insurance_policies_required_vtop, offer->insurance_policies_required_vcap,
             insurance_policies_required, insurance_policies_required_vtop);
    copy_ids(offer->participants_require, offer->participants_require_vtop, offer->participants_require_vcap,
             participants_require, participants_require_vtop);
    copy_ids(offer->participants_ban, offer->participants_ban_vtop, offer->participants_ban_vcap,
             participants_ban, participants_ban_vtop);
    copy_ids(offer->require, offer->require_vtop, offer->require_vcap, require, require_vtop);
    copy_ids(offer->bans, offer->bans_vtop, offer->bans_vcap, bans, bans_vtop);

    return offer;

}

Offer** create_offers() {
	Offer** offers = simp_offer_vector_create(16);
	return offers;
}

Barter_System* create_barter_system() {

	Barter_System* barter_system = new Barter_System();
	barter_system->offers = create_offers();
	barter_system->offers_vtop = -1;
	barter_system->offers_vcap = 16;
	return barter_system;

}

// A free list. Ids returned by id_pool_submit are reissued first; when none
// are waiting, mint the next fresh one. The original always returned 0 and
// then read one past the top of an uninitialised array.
__int64 id_pool_retrieve(ID_Pool* id_pool) {

    if (id_pool->trade_entities_vtop >= 0) {
        const __int64 id = id_pool->trade_entities[id_pool->trade_entities_vtop];
        id_pool->trade_entities_vtop--;
        return id;
    }

    return id_pool->next_id++;
}

void id_pool_submit(ID_Pool* id_pool, __int64 id) {

    simp_vector_append(&(id_pool->trade_entities),
                       &(id_pool->trade_entities_vtop),
                       &(id_pool->trade_entities_vcap), id);
}

__int64 retrieve_voucher_id(ID_Pool* id_pool) {
    return id_pool_retrieve(id_pool);
}

void submit_voucher_id(ID_Pool* id_pool, __int64 id) {
    id_pool_submit(id_pool, id);
}

__int64 retrieve_account_id(ID_Pool* id_pool) {
    return id_pool_retrieve(id_pool);
}

void submit_account_id(ID_Pool* id_pool, __int64 id) {
    id_pool_submit(id_pool, id);
}

__int64 retrieve_bank_id(ID_Pool* id_pool) {
    return id_pool_retrieve(id_pool);
}

void submit_bank_id(ID_Pool* id_pool, __int64 id) {
    id_pool_submit(id_pool, id);
}

__int64 retrieve_offer_id(ID_Pool* id_pool) {
    return id_pool_retrieve(id_pool);
}

void submit_offer_id(ID_Pool* id_pool, __int64 id) {
    id_pool_submit(id_pool, id);
}

__int64 retrieve_bill_id(ID_Pool* id_pool) {
    return id_pool_retrieve(id_pool);
}

void submit_bill_id(ID_Pool* id_pool, __int64 id) {
    id_pool_submit(id_pool, id);
}

__int64 retrieve_law_id(ID_Pool* id_pool) {
    return id_pool_retrieve(id_pool);
}

void submit_law_id(ID_Pool* id_pool, __int64 id) {
    id_pool_submit(id_pool, id);
}

__int64 retrieve_gold_deposit_id(ID_Pool* id_pool) {
    return id_pool_retrieve(id_pool);
}

void submit_gold_deposit_id(ID_Pool* id_pool, __int64 id) {
    id_pool_submit(id_pool, id);
}

__int64 retrieve_gold_milligrams_id(ID_Pool* id_pool) {
    return id_pool_retrieve(id_pool);
}

void submit_gold_milligrams_id(ID_Pool* id_pool, __int64 id) {
    id_pool_submit(id_pool, id);
}

__int64 retrieve_gold_deposit_match_id(ID_Pool* id_pool) {
    return id_pool_retrieve(id_pool);
}

void submit_gold_deposit_match_id(ID_Pool* id_pool, __int64 id) {
    id_pool_submit(id_pool, id);
}

__int64 retrieve_gold_milligram_match_id(ID_Pool* id_pool) {
    return id_pool_retrieve(id_pool);
}

void submit_gold_milligram_match_id(ID_Pool* id_pool, __int64 id) {
    id_pool_submit(id_pool, id);
}

__int64 retrieve_participant_id(ID_Pool* id_pool) {
    return id_pool_retrieve(id_pool);
}

void submit_participant_id(ID_Pool* id_pool, __int64 id) {
    id_pool_submit(id_pool, id);
}

ID_Pool* create_id_pool() {

    ID_Pool* id_pool = new ID_Pool();

    id_pool->trade_entities = simp_vector_create(16);
    
    id_pool->trade_entities_vtop = -1;
    id_pool->trade_entities_vcap = 16;
    id_pool->next_id = 0;

    return id_pool;
}

Participant* create_participant(Market* market) {

	Participant* participant = new Participant();

	participant->id = retrieve_participant_id(market->id_pool);
	participant->natural_person = false;
	participant->require = new __int64[16];
	participant->bans = new __int64[16];
	participant->require_vtop = -1;
	participant->require_vcap = 16;
	participant->bans_vtop = -1;
	participant->bans_vcap = 16;

	return participant;
}

Participant* create_person(Market* market) {

	Participant* person = create_participant(market);
	person->natural_person = true;
	return person;
}

Account* create_account(Market* market, __int64 gold_milligram_balance, __int64* holdings, __int64* voucher_counts, __int64 vouchers_vtop, __int64 vouchers_vcap, __int64 voucher_counts_vtop, __int64 voucher_counts_vcap) {

    Account* account = new Account();

    account->id = retrieve_account_id(market->id_pool);

    account->gold_milligram_balance = gold_milligram_balance;
    account->holdings = holdings;
    account->voucher_counts = voucher_counts;
    account->vouchers_vtop = vouchers_vtop;
    account->vouchers_vcap = vouchers_vcap;
    account->voucher_counts_vtop = voucher_counts_vtop;
    account->voucher_counts_vcap = voucher_counts_vcap;

    return account;
}

Bank* create_bank(Market* market, __int64* accounts, __int64* account_holders, __int64 accounts_vtop, __int64 accounts_vcap, __int64 account_holders_vtop, __int64 account_holders_vcap) {

	Bank* bank = new Bank();

	bank->id = retrieve_bank_id(market->id_pool);

	bank->accounts = accounts;
	bank->account_holders = account_holders;
	bank->accounts_vtop = accounts_vtop;
	bank->accounts_vcap = accounts_vcap;
	bank->account_holders_vtop = account_holders_vtop;
	bank->account_holders_vcap = account_holders_vcap;

    return bank;

}

Market* create_market() {

	Market* market = new Market();

    market->id_pool = create_id_pool();
    market->barter_system = create_barter_system();
    market->participants = simp_participant_vector_create(16);
    market->accounts = simp_account_vector_create(16);
    market->banks = simp_bank_vector_create(16);

    market->participants_vtop = -1;
    market->participants_vcap = 16;
    market->accounts_vtop = -1;
    market->accounts_vcap = 16;
    market->banks_vtop = -1;
    market->banks_vcap = 16;
    market->insurance_policies = new Insurance_Policy*[16];
    market->insurance_policies_vtop = -1;
    market->insurance_policies_vcap = 16;

	// create the state participant and the state account so people can pay their taxes and successful votes on bills and Article V issues may result in the issuance of new vouchers to the state account. The state is not a person and has no vote.

	Participant* state_participant = create_participant(market);
	Account* state_account = create_account(market, 0, 0, nullptr, -1, 16, -1, 16);

	simp_participant_vector_append(&(market->participants), &(market->participants_vtop), &(market->participants_vcap), state_participant);
	simp_account_vector_append(&(market->accounts), &(market->accounts_vtop), &(market->accounts_vcap), state_account);

	return market;
}

// ---------------------------------------------------------------------------
// Trade checking now lives in the tested modules:
//
//   structural_check.hpp  requires / bans / insurance     2-SAT, linear
//   vault_check.hpp       vault exhaustion                arithmetic, linear
//   triggerable.hpp       both halves, one call
//
// The SATSolver that used to live here searched assignments by backtracking,
// which is exponential; it did not finish 30 variables in nine minutes, while
// the replacement does 200,000 in 29 ms. See SOLVER_NOTES.md.
// ---------------------------------------------------------------------------

static void collect_refs(const __int64* ids, __int64 vtop, nomgr::Kind kind,
                         std::vector<nomgr::Ref>& out) {
    if (!ids) return;
    for (__int64 i = 0; i <= vtop; i++)
        out.push_back(nomgr::Ref{kind, ids[i]});
}

// --- insurance policies ----------------------------------------------------

static bool is_participant(Market* market, __int64 id) {
    for (__int64 i = 0; i <= market->participants_vtop; i++)
        if (market->participants[i] && market->participants[i]->id == id) return true;
    return false;
}

Insurance_Policy* issue_insurance_policy(Market* market, __int64 insurer, __int64 holder, __int64 beneficiary,
    __int64 gold_milligram_limit, __int64 valid_start, __int64 valid_end) {

    if (!market || insurer == holder || gold_milligram_limit <= 0 || valid_start < 0 ||
        (valid_end != 0 && valid_end <= valid_start) ||
        !is_participant(market, insurer) || !is_participant(market, holder) || !is_participant(market, beneficiary))
        return nullptr;

    Insurance_Policy* policy = new Insurance_Policy();
    // Policy ids are never handed back to the pool, so a dead policy's id can
    // never come to mean a live one.
    policy->id = id_pool_retrieve(market->id_pool);
    policy->insurer = insurer;
    policy->holder = holder;
    policy->beneficiary = beneficiary;
    policy->gold_milligram_limit = gold_milligram_limit;
    policy->valid_start = valid_start;
    policy->valid_end = valid_end;
    policy->cancelled = false;

    if (market->insurance_policies_vtop + 1 == market->insurance_policies_vcap) {
        Insurance_Policy** bigger = new Insurance_Policy*[market->insurance_policies_vcap * 2];
        std::copy(market->insurance_policies, market->insurance_policies + market->insurance_policies_vcap, bigger);
        delete[] market->insurance_policies;
        market->insurance_policies = bigger;
        market->insurance_policies_vcap *= 2;
    }
    market->insurance_policies[++market->insurance_policies_vtop] = policy;
    return policy;
}

Insurance_Policy* find_insurance_policy(Market* market, __int64 policy_id) {
    if (!market) return nullptr;
    for (__int64 i = 0; i <= market->insurance_policies_vtop; i++)
        if (market->insurance_policies[i]->id == policy_id) return market->insurance_policies[i];
    return nullptr;
}

static __int64 at_time(__int64 now) {
    return now < 0 ? static_cast<__int64>(std::time(nullptr)) : now;
}

bool cancel_insurance_policy(Market* market, __int64 insurer, __int64 policy_id, __int64 now) {
    Insurance_Policy* policy = find_insurance_policy(market, policy_id);
    if (!policy || policy->insurer != insurer || policy->cancelled) return false;
    policy->cancelled = true;
    policy->cancelled_at = at_time(now);
    return true;
}

static bool in_force_at(const Insurance_Policy* policy, __int64 now) {
    now = at_time(now);
    return policy && policy->valid_start <= now && (policy->valid_end == 0 || now < policy->valid_end) &&
           (!policy->cancelled || now < policy->cancelled_at);
}

bool insurance_policy_in_force(Market* market, __int64 policy_id, __int64 now) {
    return in_force_at(find_insurance_policy(market, policy_id), now);
}

// --- insurer credit ratings --------------------------------------------------

static std::map<__int64, __int64> deposits_by_id(Vault* vault) {
    std::map<__int64, __int64> out;
    if (vault && vault->gold_deposits)
        for (__int64 i = 0; i <= vault->gold_deposits_vtop; i++)
            if (vault->gold_deposits[i])
                out[vault->gold_deposits[i]->id] = vault->gold_deposits[i]->gold_milligram_value;
    return out;
}

bool pledge_gold(Market* market, Vault* vault, __int64 insurer, __int64 gold_deposit_id) {
    if (!market || !is_participant(market, insurer) || !deposits_by_id(vault).count(gold_deposit_id)) return false;
    for (const Insurer_Pledge& p : market->insurer_pledges)
        if (p.gold_deposit_id == gold_deposit_id) return false;
    market->insurer_pledges.push_back({insurer, gold_deposit_id});
    return true;
}

bool release_gold(Market* market, Vault* vault, __int64 insurer, __int64 gold_deposit_id, __int64 now) {
    if (!market) return false;
    std::vector<Insurer_Pledge>& all = market->insurer_pledges;
    for (std::size_t i = 0; i < all.size(); i++) {
        if (all[i].insurer != insurer || all[i].gold_deposit_id != gold_deposit_id) continue;
        const Insurer_Pledge kept = all[i];
        all.erase(all.begin() + static_cast<std::ptrdiff_t>(i));
        const nomgr::InsurerRecord left = insurer_record(market, vault, insurer, now);
        if (left.pledged >= left.promised) return true;
        all.push_back(kept);
        return false;
    }
    return false;
}

static Insurance_Claim* find_claim(Market* market, __int64 claim_id) {
    if (market)
        for (Insurance_Claim& c : market->insurance_claims)
            if (c.id == claim_id) return &c;
    return nullptr;
}

__int64 file_insurance_claim(Market* market, __int64 policy_id, __int64 claimant, __int64 gold_milligram_value,
                             __int64 loss_at, __int64 now) {
    now = at_time(now);
    const Insurance_Policy* policy = find_insurance_policy(market, policy_id);
    if (!policy || policy->beneficiary != claimant || gold_milligram_value <= 0 ||
        loss_at < 0 || loss_at > now || !in_force_at(policy, loss_at)) return -1;
    __int64 left = policy->gold_milligram_limit;
    for (const Insurance_Claim& c : market->insurance_claims)
        if (c.policy_id == policy_id && c.status != claim_dismissed) left -= c.gold_milligram_value;
    if (gold_milligram_value > left) return -1;
    Insurance_Claim c = {id_pool_retrieve(market->id_pool), policy_id, gold_milligram_value, now, now, 0, false, claim_open};
    market->insurance_claims.push_back(c);
    return c.id;
}

bool refuse_insurance_claim(Market* market, __int64 insurer, __int64 claim_id, __int64 now) {
    Insurance_Claim* c = find_claim(market, claim_id);
    if (!c || c->status != claim_open || find_insurance_policy(market, c->policy_id)->insurer != insurer) return false;
    c->status = claim_refused;
    c->closed_at = at_time(now);
    return true;
}

bool judge_insurance_claim(Market* market, __int64 claim_id, bool owed, __int64 now) {
    Insurance_Claim* c = find_claim(market, claim_id);
    if (!c || c->status == claim_paid || c->status == claim_dismissed) return false;
    if (owed) {
        // Being told twice does not buy the insurer more time.
        if (c->status == claim_upheld) return false;
        if (c->status == claim_refused) {
            c->fought = true;
            c->clock_from = at_time(now);
        }
        c->status = claim_upheld;
        c->closed_at = 0;
    } else {
        c->status = claim_dismissed;
        c->closed_at = at_time(now);
    }
    return true;
}

bool confirm_insurance_claim_paid(Market* market, __int64 claimant, __int64 claim_id, __int64 now) {
    Insurance_Claim* c = find_claim(market, claim_id);
    if (!c || c->status == claim_paid || c->status == claim_dismissed ||
        find_insurance_policy(market, c->policy_id)->beneficiary != claimant) return false;
    c->status = claim_paid;
    c->closed_at = at_time(now);
    return true;
}

nomgr::InsurerRecord insurer_record(Market* market, Vault* vault, __int64 insurer, __int64 now) {

    nomgr::InsurerRecord out;
    if (!market) return out;
    now = at_time(now);
    const nomgr::CreditRules& rules = market->credit_rules;

    // A pledge counts only while its gold is really in the vault.
    const std::map<__int64, __int64> held = deposits_by_id(vault);
    for (const Insurer_Pledge& p : market->insurer_pledges) {
        const auto gold = held.find(p.gold_deposit_id);
        if (p.insurer == insurer && gold != held.end()) out.pledged += gold->second;
    }

    std::map<__int64, const Insurance_Policy*> mine;
    for (__int64 i = 0; i <= market->insurance_policies_vtop; i++) {
        const Insurance_Policy* policy = market->insurance_policies[i];
        if (policy->insurer != insurer) continue;
        mine[policy->id] = policy;
        if (in_force_at(policy, now)) out.promised += policy->gold_milligram_limit;
    }

    std::map<__int64, bool> human;
    for (__int64 i = 0; i <= market->participants_vtop; i++)
        human[market->participants[i]->id] = market->participants[i]->natural_person;

    std::set<__int64> people;
    for (const Insurance_Claim& c : market->insurance_claims) {
        const auto policy = mine.find(c.policy_id);
        if (policy == mine.end()) continue;
        if (c.status == claim_open || c.status == claim_upheld) {
            // A live policy's limit already includes its claims.
            if (!in_force_at(policy->second, now)) out.promised += c.gold_milligram_value;
            if (now - c.clock_from > rules.claim_deadline) out.overdue++;
        } else if (c.status == claim_paid && now - c.closed_at <= rules.look_back) {
            const bool late = c.closed_at - c.clock_from > rules.claim_deadline;
            (late || c.fought ? out.paid_badly : out.paid_well)++;
            const Insurance_Policy* p = policy->second;
            // Only people count, and not the insurer paying itself.
            if (human[p->beneficiary] && p->beneficiary != insurer) people.insert(p->beneficiary);
        }
    }
    out.people_paid = static_cast<std::int64_t>(people.size());
    return out;
}

nomgr::CreditRating insurer_rating(Market* market, Vault* vault, __int64 insurer, __int64 now) {
    return nomgr::rate_insurer(insurer_record(market, vault, insurer, now),
                               market ? market->credit_rules : nomgr::CreditRules());
}

bool require_insurer_grade(Market* market, __int64 offer_id, nomgr::Grade grade) {
    for (__int64 i = 0; i <= market->barter_system->offers_vtop; i++)
        if (market->barter_system->offers[i]->id == offer_id) {
            market->barter_system->offers[i]->insurer_grade_required = grade;
            return true;
        }
    return false;
}

// --- judging an offer's policies and dates -------------------------------------

static bool among(const __int64* ids, __int64 vtop, __int64 id) {
    return ids && std::find(ids, ids + vtop + 1, id) != ids + vtop + 1;
}

// One check's view of the register, so each insurer is rated at most once.
struct Register {
    Market* market;
    Vault* vault;
    __int64 now;
    std::map<__int64, const Insurance_Policy*> policies;
    std::map<__int64, nomgr::Grade> grades;

    Register(Market* m, Vault* v, __int64 t) : market(m), vault(v), now(at_time(t)) {
        for (__int64 i = 0; i <= m->insurance_policies_vtop; i++)
            policies[m->insurance_policies[i]->id] = m->insurance_policies[i];
    }
    const Insurance_Policy* find(__int64 id) const {
        const auto it = policies.find(id);
        return it == policies.end() ? nullptr : it->second;
    }
    nomgr::Grade grade(__int64 insurer) {
        const auto it = grades.find(insurer);
        if (it != grades.end()) return it->second;
        return grades[insurer] = insurer_rating(market, vault, insurer, now).grade;
    }
};

// Every policy an offer relies on must be in force and be the right policy.
//   applied   "I carry this": it must be held by someone making the offer
//   required  "I need this": it must protect someone making the offer, and its
//             insurer must be rated at least as high as the offer asks
// A policy that fails is both required and banned, so the offer cannot trigger,
// nor can any offer that depends on it.
static void collect_policies(Register& reg, const Offer* o, nomgr::Conditions& c) {
    auto each = [&](const __int64* ids, __int64 vtop, bool required) {
        if (!ids) return;
        for (__int64 i = 0; i <= vtop; i++) {
            const Insurance_Policy* policy = reg.find(ids[i]);
            const nomgr::Ref ref = nomgr::policy_ref(ids[i]);
            c.requires_all.push_back(ref);
            if (!in_force_at(policy, reg.now) ||
                !among(o->participants_offering, o->participants_offering_vtop,
                       required ? policy->beneficiary : policy->holder) ||
                (required && reg.grade(policy->insurer) < o->insurer_grade_required))
                c.bans.push_back(ref);
        }
    };
    each(o->insurance_policies_required, o->insurance_policies_required_vtop, true);
    each(o->insurance_policies_applied, o->insurance_policies_applied_vtop, false);
}

// Translate the market's require / ban / insurance lists into the form the
// structural check understands.
static nomgr::MarketState market_state_from(Market* market, Vault* vault, __int64 now) {

    nomgr::MarketState st;
    if (!market) return st;

    for (__int64 i = 0; i <= market->participants_vtop; i++) {

        Participant* p = market->participants[i];
        if (!p) continue;

        nomgr::Conditions c;
        c.subject = nomgr::participant_ref(p->id);
        // A participant's own requires and bans name other participants:
        // boycotts. B banning A means the two cannot both be party to a trade.
        collect_refs(p->require, p->require_vtop,
                     nomgr::Kind::Participant, c.requires_all);
        collect_refs(p->bans, p->bans_vtop,
                     nomgr::Kind::Participant, c.bans);
        st.conditions.push_back(c);

        // Deliberately NOT pinned in force. Pinning every participant makes
        // any boycott between two of them unsatisfiable market-wide, which
        // would expel people rather than stop a trade. The offer under test
        // implies its own offerors and required participants, so exactly the
        // parties to that trade become true and a boycott bites only when the
        // boycotter is one of them.
    }

    if (!market->barter_system) return st;

    Register reg(market, vault, now);

    for (__int64 i = 0; i <= market->barter_system->offers_vtop; i++) {

        Offer* o = market->barter_system->offers[i];
        if (!o) continue;

        nomgr::Conditions c;
        c.subject = nomgr::offer_ref(o->id);

        // Before its start or after its end an offer bans itself. It cannot
        // trigger, and neither can anything that requires it. An end of 0 is no end.
        if (reg.now < o->valid_start || (o->valid_end != 0 && reg.now >= o->valid_end))
            c.bans.push_back(c.subject);

        // An offer is made BY participants, and it inherits their standing:
        // if a participant who made it is banned or boycotted by someone in
        // the market, the offer cannot trigger. Without this clause an offer
        // floats free of whoever posted it.
        collect_refs(o->participants_offering, o->participants_offering_vtop,
                     nomgr::Kind::Participant, c.requires_all);

        collect_refs(o->require, o->require_vtop,
                     nomgr::Kind::Offer, c.requires_all);
        collect_refs(o->bans, o->bans_vtop,
                     nomgr::Kind::Offer, c.bans);
        collect_refs(o->participants_require, o->participants_require_vtop,
                     nomgr::Kind::Participant, c.requires_all);
        collect_refs(o->participants_ban, o->participants_ban_vtop,
                     nomgr::Kind::Participant, c.bans);
        collect_policies(reg, o, c);
        // insurance_policies_accepted says what this offer would honour. It
        // is a preference, not evidence, so it puts nothing in force.

        st.conditions.push_back(c);
    }

    return st;
}

// Gold that can be traded. What insurers have pledged is spoken for.
static std::vector<nomgr::Deposit> vault_deposits(Vault* vault, const Market* market) {

    std::vector<nomgr::Deposit> out;
    if (!vault || !vault->gold_deposits) return out;

    std::set<__int64> pledged;
    for (const Insurer_Pledge& p : market->insurer_pledges) pledged.insert(p.gold_deposit_id);

    for (__int64 i = 0; i <= vault->gold_deposits_vtop; i++) {
        Gold_Deposit* d = vault->gold_deposits[i];
        if (d && !pledged.count(d->id)) out.push_back(nomgr::Deposit{d->id, d->gold_milligram_value});
    }
    return out;
}

Trade_Check* create_trade_check(Market* market, Vault* vault, __int64 offer_id, __int64 now) {

    Trade_Check* trade_check = new Trade_Check();

    trade_check->market = market;
    trade_check->vault = vault;
    trade_check->offer_id = offer_id;
    trade_check->now = now;

    return trade_check;
}

// Called twice per offer: once when it is found triggerable and queued, and
// again on dequeue before anything is dispersed.
bool check_trade(Trade_Check* trade_check) {

    if (!trade_check || !trade_check->market || !trade_check->market->barter_system)
        return false;

    Market* market = trade_check->market;

    Offer* offer = nullptr;
    for (__int64 i = 0; i <= market->barter_system->offers_vtop; i++)
        if (market->barter_system->offers[i] &&
            market->barter_system->offers[i]->id == trade_check->offer_id) {
            offer = market->barter_system->offers[i];
            break;
        }

    if (!offer) return false;

    const nomgr::MarketState state = market_state_from(market, trade_check->vault, trade_check->now);
    const std::vector<nomgr::Deposit> held = vault_deposits(trade_check->vault, market);

    std::vector<nomgr::GoldClaim> claims;
    claims.push_back(nomgr::GoldClaim{offer->id, offer->gives_gold_milligram_value});

    const nomgr::TriggerVerdict verdict =
        nomgr::is_triggerable(state, offer->id, held, claims);

    return verdict.triggerable;
}

int nomgr_unused_main() {
	return 0;
}

#endif