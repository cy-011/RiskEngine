#include <stddef.h>

#include "valuation.h"

ValuationResult holding_calculate_valuation(
    const Holding *holding,
    HoldingValuation *valuation
)
{
    if (holding == NULL || valuation == NULL)
    {
        return VALUATION_INVALID_ARGUMENT;
    }

    // Financial calculations require valid quantity and price inputs.
    if (holding->quantity <= 0 ||
        holding->average_purchase_price_cents <= 0 ||
        holding->current_price_cents < 0)
    {
        return VALUATION_INVALID_HOLDING;
    }

    int64_t quantity = holding->quantity;

    // Check before multiplying so signed integer overflow cannot occur.
    if (holding->current_price_cents > INT64_MAX / quantity ||
        holding->average_purchase_price_cents > INT64_MAX / quantity)
    {
        return VALUATION_OVERFLOW;
    }

    // Calculate locally to preserve the caller's output on failure.
    HoldingValuation calculated = {
        .market_value_cents = quantity * holding->current_price_cents,
        .cost_basis_cents = quantity * holding->average_purchase_price_cents
    };

    calculated.unrealised_pnl_cents =
        calculated.market_value_cents - calculated.cost_basis_cents;

    *valuation = calculated;

    return VALUATION_OK;
}