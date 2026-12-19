// market_electorate.hpp -- build the roll of voters from the market.
//
// Every participant flagged natural_person is enrolled; every other
// participant (the state, corporations, trusts, ...) is left off. Wealth plays
// no part: a person with an empty account is enrolled exactly like one with a
// full vault.

#ifndef NOMGR_MARKET_ELECTORATE_HPP
#define NOMGR_MARKET_ELECTORATE_HPP

#include "NOMGR.hpp"
#include "vote.hpp"

nomgr::Electorate electorate_from_market(const Market* market);

#endif
