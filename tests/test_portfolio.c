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

static void test_portfolio_creation(void) {
    Portfolio portfolio;
    portfolio_init(&portfolio);

    /* Invalid arguments must not change the portfolio. */
    assert(portfolio_create(NULL, "Main") ==
           PORTFOLIO_INVALID_ARGUMENT);
    assert(portfolio_create(&portfolio, NULL) ==
           PORTFOLIO_INVALID_ARGUMENT);
    assert_initial_state(&portfolio);

    /* Empty and whitespace-only names must be rejected. */
    assert(portfolio_create(&portfolio, "") ==
           PORTFOLIO_INVALID_NAME);
    assert(portfolio_create(&portfolio, " \t\n ") ==
           PORTFOLIO_INVALID_NAME);
    assert_initial_state(&portfolio);

    /* A name with no room for its terminator must be rejected. */
    char oversized[PORTFOLIO_NAME_CAPACITY + 1];
    memset(oversized, 'A', sizeof(oversized) - 1);
    oversized[sizeof(oversized) - 1] = '\0';

    assert(portfolio_create(&portfolio, oversized) ==
           PORTFOLIO_INVALID_NAME);
    assert_initial_state(&portfolio);

    /* Creation trims surrounding whitespace. */
    assert(portfolio_create(&portfolio, "  Main Portfolio \t") ==
           PORTFOLIO_OK);
    assert(strcmp(portfolio.name, "Main Portfolio") == 0);
    assert(portfolio.is_created);
    assert(portfolio.base_currency == CURRENCY_USD);
    assert(portfolio.holding_count == 0);

    /* A second creation attempt must preserve the existing portfolio. */
    assert(portfolio_create(&portfolio, "Replacement") ==
           PORTFOLIO_ALREADY_CREATED);
    assert(strcmp(portfolio.name, "Main Portfolio") == 0);
    assert(portfolio.is_created);
    assert(portfolio.holding_count == 0);

    /* Accept the maximum name length: capacity minus one. */
    portfolio_init(&portfolio);

    char maximum_name[PORTFOLIO_NAME_CAPACITY];
    memset(maximum_name, 'B', sizeof(maximum_name) - 1);
    maximum_name[sizeof(maximum_name) - 1] = '\0';

    assert(portfolio_create(&portfolio, maximum_name) ==
           PORTFOLIO_OK);
    assert(strcmp(portfolio.name, maximum_name) == 0);
    assert(portfolio.is_created);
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
    test_portfolio_creation();

    printf("Portfolio tests passed.\n");

    return 0;
}