#ifndef VALUATION_H
#define VALUATION_H

#include <stdint.h>

#include "holding.h"
typedef enum
{
    VALUATION_OK,
    VALUATION_INVALID_ARGUMENT,
    VALUATION_INVALID_HOLDING,
    VALUATION_OVERFLOW
} ValuationResult;

typedef struct
{
    int64_t market_value_cents;
    int64_t cost_basis_cents;
    int64_t unrealised_pnl_cents;
} HoldingValuation;

// Calculate a holding's values without modifying the holding.
// Preserve the output object if vaidation or arithmetic fails.
ValuationResult holding_calculate_valuation(
    const Holding *holding,
    HoldingValuation *valuation
);

#endif