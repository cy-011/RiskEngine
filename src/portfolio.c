#include <ctype.h>
#include <string.h>

#include "portfolio.h"

void portfolio_init(Portfolio *portfolio) {
    // Clear all fields, including the name, holdings and count.
    *portfolio = (Portfolio){0};

    portfolio->base_currency = CURRENCY_USD;
    portfolio->is_created = false;
}

PortfolioResult portfolio_create(Portfolio *portfolio, const char *name) {
    if (portfolio == NULL || name == NULL) {
        return PORTFOLIO_INVALID_ARGUMENT;
    }

    // never overwrite an existing portfolio.
    if (portfolio->is_created) {
        return PORTFOLIO_ALREADY_CREATED;
    }

    // Skip leading whitespace without modifying the supplied name.
    const char *start = name;

    while (isspace((unsigned char)*start)) {
        start++;
    }

    // Excluse trailing whitespace from the name.
    const char *end = start + strlen(start);

    while (end > start && isspace((unsigned char)*(end - 1))) {
        end--;
    }

    size_t length = (size_t)(end - start);

    // Leave space for the terminating null character.
    if (length == 0 || length >= PORTFOLIO_NAME_CAPACITY) {
        return PORTFOLIO_INVALID_NAME;
    }

    // Change the portfolio only after all validation succeeds.
    memcpy(portfolio->name, start, length);
    portfolio->name[length] = '\0';
    portfolio->is_created = true;

    return PORTFOLIO_OK;
}