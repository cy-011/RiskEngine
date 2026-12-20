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

static void test_add_holding(void)
{
    Portfolio portfolio;
    portfolio_init(&portfolio);

    Holding holding = {
        .asset = {
            .ticker = "aapl",
            .name = "  Apple Inc.  ",
            .category = ASSET_EQUITY
        },
        .quantity = 10,
        .average_purchase_price_cents = 15000,
        .current_price_cents = 16550
    };

    /* Reject missing arguments. */
    assert(portfolio_add_holding(NULL, &holding) ==
           PORTFOLIO_INVALID_ARGUMENT);
    assert(portfolio_add_holding(&portfolio, NULL) ==
           PORTFOLIO_INVALID_ARGUMENT);

    /* Reject additions before portfolio creation. */
    assert(portfolio_add_holding(&portfolio, &holding) ==
           PORTFOLIO_NOT_CREATED);
    assert_initial_state(&portfolio);

    assert(portfolio_create(&portfolio, "Main") == PORTFOLIO_OK);

    /* Store a validated copy with normalised text. */
    assert(portfolio_add_holding(&portfolio, &holding) ==
           PORTFOLIO_OK);
    assert(portfolio.holding_count == 1);

    const Holding *stored = &portfolio.holdings[0];

    assert(strcmp(stored->asset.ticker, "AAPL") == 0);
    assert(strcmp(stored->asset.name, "Apple Inc.") == 0);
    assert(stored->asset.category == ASSET_EQUITY);
    assert(stored->quantity == 10);
    assert(stored->average_purchase_price_cents == 15000);
    assert(stored->current_price_cents == 16550);

    /* Normalisation must not modify the caller's holding. */
    assert(strcmp(holding.asset.ticker, "aapl") == 0);
    assert(strcmp(holding.asset.name, "  Apple Inc.  ") == 0);

    /* Reject the same ticker even when its letter case differs. */
    strcpy(holding.asset.ticker, "AaPl");

    assert(portfolio_add_holding(&portfolio, &holding) ==
           PORTFOLIO_DUPLICATE_TICKER);
    assert(portfolio.holding_count == 1);
    assert(strcmp(stored->asset.ticker, "AAPL") == 0);
    assert(stored->quantity == 10);

    /* A different holding may have a zero current price. */
    strcpy(holding.asset.ticker, "TSLA");
    strcpy(holding.asset.name, "Tesla");
    holding.current_price_cents = 0;

    assert(portfolio_add_holding(&portfolio, &holding) ==
           PORTFOLIO_OK);
    assert(portfolio.holding_count == 2);
    assert(strcmp(portfolio.holdings[1].asset.ticker, "TSLA") == 0);
    assert(portfolio.holdings[1].current_price_cents == 0);
}

static void test_invalid_holding(void)
{
    Portfolio portfolio;
    portfolio_init(&portfolio);
    assert(portfolio_create(&portfolio, "Main") == PORTFOLIO_OK);

    const Holding valid = {
        .asset = {
            .ticker = "MSFT",
            .name = "Microsoft",
            .category = ASSET_EQUITY
        },
        .quantity = 5,
        .average_purchase_price_cents = 30000,
        .current_price_cents = 32000
    };

    Holding candidate = valid;

    /* Reject a ticker starting with a digit. */
    strcpy(candidate.asset.ticker, "1ABC");
    assert(portfolio_add_holding(&portfolio, &candidate) ==
           PORTFOLIO_INVALID_TICKER);

    /* Reject spaces inside a ticker. */
    candidate = valid;
    strcpy(candidate.asset.ticker, "MS FT");
    assert(portfolio_add_holding(&portfolio, &candidate) ==
           PORTFOLIO_INVALID_TICKER);

    /* Reject an empty ticker. */
    candidate = valid;
    candidate.asset.ticker[0] = '\0';
    assert(portfolio_add_holding(&portfolio, &candidate) ==
           PORTFOLIO_INVALID_TICKER);

    /* Reject a ticker array without a null terminator. */
    candidate = valid;
    memset(candidate.asset.ticker, 'A', TICKER_CAPACITY);
    assert(portfolio_add_holding(&portfolio, &candidate) ==
           PORTFOLIO_INVALID_TICKER);

    /* Reject whitespace-only names. */
    candidate = valid;
    strcpy(candidate.asset.name, " \t ");
    assert(portfolio_add_holding(&portfolio, &candidate) ==
           PORTFOLIO_INVALID_ASSET_NAME);

    /* Reject a name array without a null terminator. */
    candidate = valid;
    memset(candidate.asset.name, 'A', ASSET_NAME_CAPACITY);
    assert(portfolio_add_holding(&portfolio, &candidate) ==
           PORTFOLIO_INVALID_ASSET_NAME);

    /* Reject a category outside the defined enum values. */
    candidate = valid;
    candidate.asset.category = (AssetCategory)99;
    assert(portfolio_add_holding(&portfolio, &candidate) ==
           PORTFOLIO_INVALID_CATEGORY);

    /* Reject zero and negative quantities. */
    candidate = valid;
    candidate.quantity = 0;
    assert(portfolio_add_holding(&portfolio, &candidate) ==
           PORTFOLIO_INVALID_QUANTITY);

    candidate.quantity = -1;
    assert(portfolio_add_holding(&portfolio, &candidate) ==
           PORTFOLIO_INVALID_QUANTITY);

    /* Reject zero and negative purchase prices. */
    candidate = valid;
    candidate.average_purchase_price_cents = 0;
    assert(portfolio_add_holding(&portfolio, &candidate) ==
           PORTFOLIO_INVALID_PRICE);

    candidate.average_purchase_price_cents = -1;
    assert(portfolio_add_holding(&portfolio, &candidate) ==
           PORTFOLIO_INVALID_PRICE);

    /* Reject a negative current price. */
    candidate = valid;
    candidate.current_price_cents = -1;
    assert(portfolio_add_holding(&portfolio, &candidate) ==
           PORTFOLIO_INVALID_PRICE);

    /* Failed additions must preserve the created, empty portfolio. */
    assert(portfolio.holding_count == 0);
    assert(portfolio.is_created);
    assert(strcmp(portfolio.name, "Main") == 0);
    assert(portfolio.base_currency == CURRENCY_USD);

    /* A valid addition must still succeed after the rejected attempts. */
    assert(portfolio_add_holding(&portfolio, &valid) == PORTFOLIO_OK);
    assert(portfolio.holding_count == 1);
    assert(strcmp(portfolio.holdings[0].asset.ticker, "MSFT") == 0);
}

static void test_holding_capacity(void)
{
    Portfolio portfolio;
    portfolio_init(&portfolio);
    assert(portfolio_create(&portfolio, "Capacity Test") ==
           PORTFOLIO_OK);

    Holding holding = {
        .asset = {
            .name = "Test Asset",
            .category = ASSET_OTHER
        },
        .quantity = 1,
        .average_purchase_price_cents = 100,
        .current_price_cents = 100
    };

    /* Fill every available slot with a distinct ticker. */
    for (size_t i = 0; i < PORTFOLIO_MAX_HOLDINGS; i++)
    {
        int written = snprintf(
            holding.asset.ticker,
            sizeof(holding.asset.ticker),
            "T%zu",
            i
        );

        /* Confirm the generated ticker fits without truncation. */
        assert(written > 0);
        assert((size_t)written < sizeof(holding.asset.ticker));

        assert(portfolio_add_holding(&portfolio, &holding) ==
               PORTFOLIO_OK);
        assert(portfolio.holding_count == i + 1);
    }

    /* Reject one more holding after the final slot is occupied. */
    strcpy(holding.asset.ticker, "EXTRA");

    assert(portfolio_add_holding(&portfolio, &holding) ==
           PORTFOLIO_FULL);
    assert(portfolio.holding_count == PORTFOLIO_MAX_HOLDINGS);

    /* Confirm rejection did not replace any existing holding. */
    for (size_t i = 0; i < PORTFOLIO_MAX_HOLDINGS; i++)
    {
        char expected[TICKER_CAPACITY];
        snprintf(expected, sizeof(expected), "T%zu", i);

        assert(strcmp(portfolio.holdings[i].asset.ticker,
                      expected) == 0);
        assert(strcmp(portfolio.holdings[i].asset.name,
                      "Test Asset") == 0);
        assert(portfolio.holdings[i].asset.category == ASSET_OTHER);
        assert(portfolio.holdings[i].quantity == 1);
        assert(portfolio.holdings[i].average_purchase_price_cents == 100);
        assert(portfolio.holdings[i].current_price_cents == 100);
    }
}

static void test_find_holding(void)
{
    Portfolio portfolio;
    portfolio_init(&portfolio);

    /* Reject invalid arguments and an uncreated portfolio. */
    assert(portfolio_find_holding(NULL, "AAPL") == NULL);
    assert(portfolio_find_holding(&portfolio, NULL) == NULL);
    assert(portfolio_find_holding(&portfolio, "AAPL") == NULL);

    assert(portfolio_create(&portfolio, "Search Test") ==
           PORTFOLIO_OK);

    /* A created but empty portfolio has no matching holding. */
    assert(portfolio_find_holding(&portfolio, "AAPL") == NULL);

    Holding holding = {
        .asset = {
            .ticker = "AAPL",
            .name = "Apple",
            .category = ASSET_EQUITY
        },
        .quantity = 10,
        .average_purchase_price_cents = 15000,
        .current_price_cents = 16500
    };

    assert(portfolio_add_holding(&portfolio, &holding) ==
           PORTFOLIO_OK);

    strcpy(holding.asset.ticker, "BRK.B");
    strcpy(holding.asset.name, "Berkshire Hathaway");

    assert(portfolio_add_holding(&portfolio, &holding) ==
           PORTFOLIO_OK);

    /* Return the stored holding's address, including for mixed case. */
    assert(portfolio_find_holding(&portfolio, "AAPL") ==
           &portfolio.holdings[0]);
    assert(portfolio_find_holding(&portfolio, "aApL") ==
           &portfolio.holdings[0]);
    assert(portfolio_find_holding(&portfolio, "brk.b") ==
           &portfolio.holdings[1]);

    /* Confirm that the returned pointer exposes the stored data. */
    const Holding *found = portfolio_find_holding(&portfolio, "aapl");

    assert(found != NULL);
    assert(found->quantity == 10);
    assert(found->average_purchase_price_cents == 15000);

    /* Reject missing tickers and invalid search formats. */
    assert(portfolio_find_holding(&portfolio, "MSFT") == NULL);
    assert(portfolio_find_holding(&portfolio, "") == NULL);
    assert(portfolio_find_holding(&portfolio, "1ABC") == NULL);
    assert(portfolio_find_holding(&portfolio, "AA PL") == NULL);

    /* Reject an array without a terminator within ticker capacity. */
    char unterminated[TICKER_CAPACITY];
    memset(unterminated, 'A', sizeof(unterminated));

    assert(portfolio_find_holding(&portfolio, unterminated) == NULL);

    /* Lookup must not modify the portfolio or the search text. */
    char query[] = "aapl";

    assert(portfolio_find_holding(&portfolio, query) ==
           &portfolio.holdings[0]);
    assert(strcmp(query, "aapl") == 0);
    assert(portfolio.holding_count == 2);
    assert(strcmp(portfolio.holdings[0].asset.ticker, "AAPL") == 0);
    assert(strcmp(portfolio.holdings[1].asset.ticker, "BRK.B") == 0);
}

static void test_update_holding(void)
{
    Portfolio portfolio;
    portfolio_init(&portfolio);

    /* Reject invalid arguments and an uncreated portfolio. */
    assert(portfolio_update_holding(NULL, "AAPL", 5, 10000, 12000) ==
           PORTFOLIO_INVALID_ARGUMENT);
    assert(portfolio_update_holding(&portfolio, NULL, 5, 10000, 12000) ==
           PORTFOLIO_INVALID_ARGUMENT);
    assert(portfolio_update_holding(&portfolio, "AAPL", 5, 10000, 12000) ==
           PORTFOLIO_NOT_CREATED);

    assert(portfolio_create(&portfolio, "Update Test") == PORTFOLIO_OK);

    /* A created but empty portfolio has no holding to update. */
    assert(portfolio_update_holding(&portfolio, "AAPL", 5, 10000, 12000) ==
           PORTFOLIO_NOT_FOUND);

    Holding original = {
        .asset = {
            .ticker = "AAPL",
            .name = "Apple",
            .category = ASSET_EQUITY
        },
        .quantity = 10,
        .average_purchase_price_cents = 15000,
        .current_price_cents = 16500
    };

    assert(portfolio_add_holding(&portfolio, &original) == PORTFOLIO_OK);

    /* Add another holding to verify updates affect only the target. */
    Holding other = original;
    strcpy(other.asset.ticker, "MSFT");
    strcpy(other.asset.name, "Microsoft");

    assert(portfolio_add_holding(&portfolio, &other) == PORTFOLIO_OK);

    /* Reject missing tickers, invalid ticker formats and numeric values. */
    assert(portfolio_update_holding(&portfolio, "TSLA", 5, 10000, 12000) ==
           PORTFOLIO_NOT_FOUND);
    assert(portfolio_update_holding(&portfolio, "AA PL", 5, 10000, 12000) ==
           PORTFOLIO_INVALID_TICKER);
    assert(portfolio_update_holding(&portfolio, "AAPL", 0, 10000, 12000) ==
           PORTFOLIO_INVALID_QUANTITY);
    assert(portfolio_update_holding(&portfolio, "AAPL", -1, 10000, 12000) ==
           PORTFOLIO_INVALID_QUANTITY);
    assert(portfolio_update_holding(&portfolio, "AAPL", 5, 0, 12000) ==
           PORTFOLIO_INVALID_PRICE);
    assert(portfolio_update_holding(&portfolio, "AAPL", 5, -1, 12000) ==
           PORTFOLIO_INVALID_PRICE);
    assert(portfolio_update_holding(&portfolio, "AAPL", 5, 10000, -1) ==
           PORTFOLIO_INVALID_PRICE);

    /* Rejected updates must preserve the original holding. */
    const Holding *stored = portfolio_find_holding(&portfolio, "AAPL");

    assert(stored != NULL);
    assert(stored->quantity == original.quantity);
    assert(stored->average_purchase_price_cents ==
           original.average_purchase_price_cents);
    assert(stored->current_price_cents == original.current_price_cents);

    /* Match mixed-case tickers and allow a zero current price. */
    assert(portfolio_update_holding(&portfolio, "aApL", 20, 15505, 0) ==
           PORTFOLIO_OK);

    assert(stored->quantity == 20);
    assert(stored->average_purchase_price_cents == 15505);
    assert(stored->current_price_cents == 0);

    /* Updating numeric fields must preserve asset identity and count. */
    assert(strcmp(stored->asset.ticker, "AAPL") == 0);
    assert(strcmp(stored->asset.name, "Apple") == 0);
    assert(stored->asset.category == ASSET_EQUITY);
    assert(portfolio.holding_count == 2);
    assert(portfolio.is_created);
    assert(strcmp(portfolio.name, "Update Test") == 0);
    assert(portfolio.base_currency == CURRENCY_USD);

    /* The second holding must remain unchanged. */
    const Holding *untouched = portfolio_find_holding(&portfolio, "MSFT");

    assert(untouched != NULL);
    assert(strcmp(untouched->asset.name, "Microsoft") == 0);
    assert(untouched->asset.category == other.asset.category);
    assert(untouched->quantity == other.quantity);
    assert(untouched->average_purchase_price_cents ==
           other.average_purchase_price_cents);
    assert(untouched->current_price_cents == other.current_price_cents);
}

static void test_remove_holding(void)
{
    Portfolio portfolio;
    portfolio_init(&portfolio);

    /* Reject invalid arguments and an uncreated portfolio. */
    assert(portfolio_remove_holding(NULL, "AAPL") ==
           PORTFOLIO_INVALID_ARGUMENT);
    assert(portfolio_remove_holding(&portfolio, NULL) ==
           PORTFOLIO_INVALID_ARGUMENT);
    assert(portfolio_remove_holding(&portfolio, "AAPL") ==
           PORTFOLIO_NOT_CREATED);

    assert(portfolio_create(&portfolio, "Removal Test") ==
           PORTFOLIO_OK);

    /* An empty portfolio has nothing to remove. */
    assert(portfolio_remove_holding(&portfolio, "AAPL") ==
           PORTFOLIO_NOT_FOUND);

    const char *tickers[] = {"AAPL", "TSLA", "MSFT", "NVDA"};

    for (size_t i = 0; i < 4; i++)
    {
        Holding holding = {
            .asset = {
                .name = "Test Asset",
                .category = ASSET_EQUITY
            },
            .quantity = (int)i + 1,
            .average_purchase_price_cents = 10000 + (int64_t)i,
            .current_price_cents = 12000 + (int64_t)i
        };

        strcpy(holding.asset.ticker, tickers[i]);

        assert(portfolio_add_holding(&portfolio, &holding) ==
               PORTFOLIO_OK);
    }

    /* Failed removals must preserve the active count and order. */
    assert(portfolio_remove_holding(&portfolio, "UNKNOWN") ==
           PORTFOLIO_NOT_FOUND);
    assert(portfolio_remove_holding(&portfolio, "AA PL") ==
           PORTFOLIO_INVALID_TICKER);
    assert(portfolio.holding_count == 4);

    for (size_t i = 0; i < 4; i++)
    {
        assert(strcmp(portfolio.holdings[i].asset.ticker,
                      tickers[i]) == 0);
        assert(portfolio.holdings[i].quantity == (int)i + 1);
    }

    /* Remove a middle holding using a mixed-case ticker. */
    assert(portfolio_remove_holding(&portfolio, "tSlA") ==
           PORTFOLIO_OK);
    assert(portfolio.holding_count == 3);
    assert(portfolio_find_holding(&portfolio, "TSLA") == NULL);

    /* Later holdings must shift left with their data intact. */
    assert(strcmp(portfolio.holdings[0].asset.ticker, "AAPL") == 0);
    assert(strcmp(portfolio.holdings[1].asset.ticker, "MSFT") == 0);
    assert(strcmp(portfolio.holdings[2].asset.ticker, "NVDA") == 0);

    assert(portfolio.holdings[1].quantity == 3);
    assert(portfolio.holdings[1].average_purchase_price_cents == 10002);
    assert(portfolio.holdings[1].current_price_cents == 12002);
    assert(portfolio.holdings[2].quantity == 4);
    assert(portfolio.holdings[2].average_purchase_price_cents == 10003);
    assert(portfolio.holdings[2].current_price_cents == 12003);

    /* The vacated final slot must be cleared. */
    assert(portfolio.holdings[3].asset.ticker[0] == '\0');
    assert(portfolio.holdings[3].quantity == 0);
    assert(portfolio.holdings[3].average_purchase_price_cents == 0);
    assert(portfolio.holdings[3].current_price_cents == 0);

    /* Remove the first holding. */
    assert(portfolio_remove_holding(&portfolio, "AAPL") ==
           PORTFOLIO_OK);
    assert(portfolio.holding_count == 2);
    assert(strcmp(portfolio.holdings[0].asset.ticker, "MSFT") == 0);
    assert(strcmp(portfolio.holdings[1].asset.ticker, "NVDA") == 0);

    /* Remove the last holding. */
    assert(portfolio_remove_holding(&portfolio, "NVDA") ==
           PORTFOLIO_OK);
    assert(portfolio.holding_count == 1);
    assert(strcmp(portfolio.holdings[0].asset.ticker, "MSFT") == 0);

    /* Removing the only remaining holding leaves a created portfolio. */
    assert(portfolio_remove_holding(&portfolio, "MSFT") ==
           PORTFOLIO_OK);
    assert(portfolio.holding_count == 0);
    assert(portfolio.is_created);
    assert(strcmp(portfolio.name, "Removal Test") == 0);
    assert(portfolio.base_currency == CURRENCY_USD);
    assert(portfolio.holdings[0].asset.ticker[0] == '\0');

    /* Repeated removal must not underflow the count. */
    assert(portfolio_remove_holding(&portfolio, "MSFT") ==
           PORTFOLIO_NOT_FOUND);
    assert(portfolio.holding_count == 0);

    /* An emptied portfolio must remain usable. */
    Holding replacement = {
        .asset = {
            .ticker = "AAPL",
            .name = "Apple",
            .category = ASSET_EQUITY
        },
        .quantity = 1,
        .average_purchase_price_cents = 100,
        .current_price_cents = 200
    };

    assert(portfolio_add_holding(&portfolio, &replacement) ==
           PORTFOLIO_OK);
    assert(portfolio.holding_count == 1);
    assert(portfolio_find_holding(&portfolio, "AAPL") != NULL);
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
    test_add_holding();
    test_invalid_holding();
    test_holding_capacity();
    test_find_holding();
    test_update_holding();
    test_remove_holding();

    printf("Portfolio tests passed.\n");

    return 0;
}