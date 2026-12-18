#include "portfolio.h"

void portfolio_init(Portfolio *portfolio) {
    // Clear all fields, including the name, holdings and count.
    *portfolio = (Portfolio){0};

    portfolio->base_currency = CURRENCY_USD;
    portfolio->is_created = false;
}