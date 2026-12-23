#ifndef PORTFOLIO_H
#define PORTFOLIO_H

#include <stdbool.h>
#include <stddef.h>

#include "holding.h"

#define PORTFOLIO_NAME_CAPACITY 64
#define PORTFOLIO_MAX_HOLDINGS 100

typedef enum {
    CURRENCY_USD
} Currency;

typedef struct {
    char name[PORTFOLIO_NAME_CAPACITY];
    Currency base_currency;
    Holding holdings[PORTFOLIO_MAX_HOLDINGS];
    size_t holding_count;
    bool is_created;
} Portfolio;

typedef enum {
    PORTFOLIO_OK,
    PORTFOLIO_INVALID_NAME,
    PORTFOLIO_ALREADY_CREATED,
    PORTFOLIO_INVALID_ARGUMENT,
    PORTFOLIO_NOT_CREATED,
    PORTFOLIO_FULL,
    PORTFOLIO_INVALID_TICKER,
    PORTFOLIO_INVALID_ASSET_NAME,
    PORTFOLIO_INVALID_CATEGORY,
    PORTFOLIO_INVALID_QUANTITY,
    PORTFOLIO_INVALID_PRICE,
    PORTFOLIO_DUPLICATE_TICKER,
    PORTFOLIO_NOT_FOUND
} PortfolioResult;

/* Portfolio conventions:
   - Initialise an object before using portfolio-management functions.
   - portfolio_init requires a valid pointer and clears existing data.
   - Preserve holding_count within PORTFOLIO_MAX_HOLDINGS.
   - Active holdings occupy consecutive slots starting at index zero.
   - Stored holdings must satisfy the management validation rules.
   - Removal may change which holding occupies an array slot.
   - Look up holdings again after removal instead of retaining old pointers. */

// Reset a valid portfolio object to its initial, uncreated state.
void portfolio_init(Portfolio *portfolio);

// Create a named portfolio without replacing an existing one.
PortfolioResult portfolio_create(Portfolio *portfolio, const char *name);

// Add a validated holding without changing the portfolio on failure.
PortfolioResult portfolio_add_holding(
    Portfolio *portfolio,
    const Holding *holding
);

// Find a holding using a case-insensitive ticker.
// Return NULL for invalid input, an uncreated portfolio or no match.
// The returned pointer refers to portfolio-owned storage.
const Holding *portfolio_find_holding(
    const Portfolio *portfolio,
    const char *ticker
);

// Update a holding's quantity and per-share prices.
// Preserve the portfolio if validation fails.
PortfolioResult portfolio_update_holding(
    Portfolio *portfolio,
    const char *ticker,
    int quantity,
    int64_t average_purchase_price_cents,
    int64_t current_price_cents
);

// Remove a holding by ticker and preserve the order of remaining holdings.
// Leave the portfolio unchanged if removal fails.
PortfolioResult portfolio_remove_holding(
    Portfolio *portfolio,
    const char *ticker
);

#endif