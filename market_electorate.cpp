#include "market_electorate.hpp"

nomgr::Electorate electorate_from_market(const Market* market) {
    nomgr::Electorate roll;
    if (!market || !market->participants) return roll;
    for (__int64 i = 0; i <= market->participants_vtop; i++) {
        const Participant* p = market->participants[i];
        if (p && p->natural_person) roll.enrol(p->id);
    }
    return roll;
}
