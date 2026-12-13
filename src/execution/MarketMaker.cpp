//
// Created by noslen on 12/12/2026.
//

#include "../../include/execution/MarketMaker.h"

Quote MarketMaker::GetQuote(const double spread, const double fxPrice) {
    return Quote(fxPrice + 0.5*spread, fxPrice - 0.5*spread);
}
