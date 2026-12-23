#ifndef VALUATION_H
#define VALUATION_H

#include <stdint.h>

#include "holding.h"
#include "portfolio.h"

typedef enum
{
    VALUATION_OK,
    VALUATION_INVALID_ARGUMENT,
    VALUATION_INVALID_HOLDING,
    VALUATION_OVERFLOW,
    VALUATION_NOT_CREATED,
    VALUATION_INVALID_PORTFOLIO,
    VALUATION_ZERO_DENOMINATOR
} ValuationResult;

typedef struct
{
    int64_t market_value_cents;
    int64_t cost_basis_cents;
    int64_t unrealised_pnl_cents;
} HoldingValuation;

// Calculate a holding's values without modifying the holding.
// Preserve the output object if validation or arithmetic fails.
ValuationResult holding_calculate_valuation(
    const Holding *holding,
    HoldingValuation *valuation
);

typedef struct
{
    int64_t total_market_value_cents;
    int64_t total_cost_basis_cents;
    int64_t total_unrealised_pnl_cents;
} PortfolioValuation;

// Return zero totals for a created, empty portfolio.
// Preserve the output if validation or arithmetic fails.
// Calculate totals for a created portfolio without modifying it.
ValuationResult portfolio_calculate_valuation(
    const Portfolio *portfolio,
    PortfolioValuation *valuation
);


// Calculate unrealised return as a percentage.
// Preserve the output on failure; report zero denominators explicitly.
ValuationResult valuation_calculate_return(
    int64_t unrealised_pnl_cents,
    int64_t cost_basis_cents,
    double *return_percent
);

// Calculate a holding's weight as a fraction between zero and one.
// Preserve the output on failure; report zero denominators explicitly.
ValuationResult valuation_calculate_weight(
    int64_t holding_market_value_cents,
    int64_t portfolio_market_value_cents,
    double *weight
);

#endif