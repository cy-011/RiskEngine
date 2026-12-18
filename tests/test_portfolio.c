#include <assert.h>
#include <stdio.h>
#include <string.h>

#include "portfolio.h"

static void assert_initial_state(const Portfolio *portfolio) {
    assert(portfolio->name[0] == '\0');
    assert(portfolio->base_currency == CURRENCY_USD);
    assert(portfolio->holding_count == 0);
    assert(portfolio->is_created == false);

    /* No holding should retain data after initialisation. */
    for (size_t i = 0; i < PORTFOLIO_MAX_HOLDINGS; i++)
    {
        assert(portfolio->holdings[i].asset.ticker[0] == '\0');
        assert(portfolio->holdings[i].asset.name[0] == '\0');
        assert(portfolio->holdings[i].quantity == 0);
        assert(portfolio->holdings[i].average_purchase_price_cents == 0);
        assert(portfolio->holdings[i].current_price_cents == 0);
    }
}

int main(void) {
    Portfolio portfolio;

    /* Initialisation must establish a usable empty state. */
    portfolio_init(&portfolio);
    assert_initial_state(&portfolio);

    /* Simulate an existing portfolio containing data. */
    strcpy(portfolio.name, "Example");
    portfolio.is_created = true;
    portfolio.holding_count = 1;

    strcpy(portfolio.holdings[0].asset.ticker, "AAPL");
    strcpy(portfolio.holdings[0].asset.name, "Apple Inc.");
    portfolio.holdings[0].asset.category = ASSET_EQUITY;
    portfolio.holdings[0].quantity = 10;
    portfolio.holdings[0].average_purchase_price_cents = 15000;
    portfolio.holdings[0].current_price_cents = 16550;

    /* Reset must remove the previously stored data. */
    portfolio_init(&portfolio);
    assert_initial_state(&portfolio);

    printf("Portfolio initialisation tests passed.\n");

    return 0;
}