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

ValuationResult portfolio_calculate_valuation(
    const Portfolio *portfolio,
    PortfolioValuation *valuation
)
{
    if (portfolio == NULL || valuation == NULL)
    {
        return VALUATION_INVALID_ARGUMENT;
    }

    if (!portfolio->is_created)
    {
        return VALUATION_NOT_CREATED;
    }

    // Prevent reading beyond the fixed-size holdings array.
    if (portfolio->holding_count > PORTFOLIO_MAX_HOLDINGS)
    {
        return VALUATION_INVALID_PORTFOLIO;
    }

    PortfolioValuation calculated = {0};

    for (size_t i = 0; i < portfolio->holding_count; i++)
    {
        HoldingValuation holding_value;

        // Reuse holding validation and multiplication-overflow checks.
        ValuationResult result = holding_calculate_valuation(
            &portfolio->holdings[i],
            &holding_value
        );

        if (result != VALUATION_OK)
        {
            return result;
        }

        // Check available room before adding each non-negative value.
        if (holding_value.market_value_cents >
                INT64_MAX - calculated.total_market_value_cents ||
            holding_value.cost_basis_cents >
                INT64_MAX - calculated.total_cost_basis_cents)
        {
            return VALUATION_OVERFLOW;
        }

        calculated.total_market_value_cents +=
            holding_value.market_value_cents;

        calculated.total_cost_basis_cents +=
            holding_value.cost_basis_cents;
    }

    // Both totals are between zeroand INT64_MAX.
    calculated.total_unrealised_pnl_cents =
        calculated.total_market_value_cents -
        calculated.total_cost_basis_cents;

    // Commit the output only after every holding succeeds.
    *valuation = calculated;

    return VALUATION_OK;
}

ValuationResult valuation_calculate_return(
    int64_t unrealised_pnl_cents,
    int64_t cost_basis_cents,
    double *return_percent
)
{
    if (return_percent == NULL || cost_basis_cents < 0)
    {
        return VALUATION_INVALID_ARGUMENT;
    }

    if (cost_basis_cents == 0)
    {
        return VALUATION_ZERO_DENOMINATOR;
    }

    if (unrealised_pnl_cents < -cost_basis_cents)
    {
        return VALUATION_INVALID_ARGUMENT;
    }

    // Convert before division to preserve fractional result.
    // Multiply after division to avoid integer multiplication overflow.
    double calculated =
        ((double)unrealised_pnl_cents / (double)cost_basis_cents) * 100.0;

    *return_percent = calculated;

    return VALUATION_OK;
}

ValuationResult valuation_calculate_weight(
    int64_t holding_market_value_cents,
    int64_t portfolio_market_value_cents,
    double *weight
)
{
    if (weight == NULL ||
        holding_market_value_cents < 0 ||
        portfolio_market_value_cents < 0)
    {
        return VALUATION_INVALID_ARGUMENT;
    }

    if (portfolio_market_value_cents == 0)
    {
        return VALUATION_ZERO_DENOMINATOR;
    }

    // A holding cannot exceed the total value that includes it.
    if (holding_market_value_cents > portfolio_market_value_cents)
    {
        return VALUATION_INVALID_ARGUMENT;
    }

    // Return a fraction; multiply by 100 when displaying a percentage.
    double calculated =
        (double)holding_market_value_cents /
        (double)portfolio_market_value_cents;

    *weight = calculated;

    return VALUATION_OK;
}