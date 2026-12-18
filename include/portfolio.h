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
    PORTFOLIO_INVALID_ARGUMENT
} PortfolioResult;

// Reset a valid portfolio object to its initial, uncreated state.
void portfolio_init(Portfolio *portfolio);

// Create a named portfolio without replacing an existing one.
PortfolioResult portfolio_create(Portfolio *portfolio, const char *name);

#endif