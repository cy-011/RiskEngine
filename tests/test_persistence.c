#include <assert.h>
#include <stdio.h>
#include <string.h>

#include "persistence.h"

/* Compare the complete saved file against independently written CSV text. */
static void assert_file_contents(const char *path, const char *expected)
{
    FILE *file = fopen(path, "r");
    assert(file != NULL);

    char buffer[1024];
    size_t length = fread(buffer, 1, sizeof(buffer) - 1, file);

    assert(!ferror(file));
    assert(feof(file));

    buffer[length] = '\0';

    assert(fclose(file) == 0);
    assert(strcmp(buffer, expected) == 0);
}

static void test_rejected_save(const char *path)
{
    Portfolio portfolio;
    portfolio_init(&portfolio);

    /* Reject invalid arguments and uncreated portfolios. */
    assert(portfolio_save_csv(NULL, path) ==
           PERSISTENCE_INVALID_ARGUMENT);
    assert(portfolio_save_csv(&portfolio, NULL) ==
           PERSISTENCE_INVALID_ARGUMENT);
    assert(portfolio_save_csv(&portfolio, "") ==
           PERSISTENCE_INVALID_ARGUMENT);
    assert(portfolio_save_csv(&portfolio, path) ==
           PERSISTENCE_NOT_CREATED);

    assert(portfolio_create(&portfolio, "Validation Test") ==
           PORTFOLIO_OK);

    /* Reject a holding count that would exceed the array. */
    portfolio.holding_count = PORTFOLIO_MAX_HOLDINGS + 1;

    assert(portfolio_save_csv(&portfolio, path) ==
           PERSISTENCE_INVALID_DATA);

    portfolio.holding_count = 0;

    /* Reject a name array without a terminating null character. */
    memset(portfolio.name, 'A', sizeof(portfolio.name));

    assert(portfolio_save_csv(&portfolio, path) ==
           PERSISTENCE_INVALID_DATA);

    /* No rejected attempt should create a destination file. */
    FILE *file = fopen(path, "r");
    assert(file == NULL);
}

static void test_save_empty_portfolio(const char *path)
{
    Portfolio portfolio;
    portfolio_init(&portfolio);

    assert(portfolio_create(&portfolio, "Empty Portfolio") ==
           PORTFOLIO_OK);

    const char *expected =
        "RiskEngine,1\n"
        "portfolio,\"Empty Portfolio\",USD\n"
        "ticker,name,category,quantity,"
        "average_purchase_price_cents,current_price_cents\n";

    /* Empty portfolios still preserve their metadata and column header. */
    assert(portfolio_save_csv(&portfolio, path) == PERSISTENCE_OK);
    assert_file_contents(path, expected);
    assert(portfolio.holding_count == 0);
    assert(portfolio.is_created);

    /* Remove this test's file so the next save can create a new one. */
    assert(remove(path) == 0);
}

static void test_save_and_overwrite_protection(const char *path)
{
    Portfolio portfolio;
    portfolio_init(&portfolio);

    assert(portfolio_create(&portfolio, "My \"Main\", Portfolio") ==
           PORTFOLIO_OK);

    Holding holding = {
        .asset = {
            .ticker = "AAPL",
            .name = "Apple, \"Example\"",
            .category = ASSET_EQUITY
        },
        .quantity = 10,
        .average_purchase_price_cents = 15005,
        .current_price_cents = 16500
    };

    assert(portfolio_add_holding(&portfolio, &holding) == PORTFOLIO_OK);

    /* Embedded quotation marks must be doubled inside quoted fields. */
    const char *expected =
        "RiskEngine,1\n"
        "portfolio,\"My \"\"Main\"\", Portfolio\",USD\n"
        "ticker,name,category,quantity,"
        "average_purchase_price_cents,current_price_cents\n"
        "\"AAPL\",\"Apple, \"\"Example\"\"\",EQUITY,10,15005,16500\n";

    assert(portfolio_save_csv(&portfolio, path) == PERSISTENCE_OK);
    assert_file_contents(path, expected);

    /* Saving must not change the source portfolio. */
    assert(strcmp(portfolio.name, "My \"Main\", Portfolio") == 0);
    assert(portfolio.holding_count == 1);
    assert(strcmp(portfolio.holdings[0].asset.name,
                  "Apple, \"Example\"") == 0);
    assert(portfolio.holdings[0].quantity == 10);
    assert(portfolio.holdings[0].average_purchase_price_cents == 15005);
    assert(portfolio.holdings[0].current_price_cents == 16500);

    /* A second save must fail without changing the existing file. */
    portfolio.holdings[0].quantity = 20;

    assert(portfolio_save_csv(&portfolio, path) ==
           PERSISTENCE_OPEN_ERROR);
    assert_file_contents(path, expected);
}

/* Invalid portfolio data must be rejected without creating a file. */
static void assert_save_rejected(
    const Portfolio *portfolio,
    const char *path
)
{
    assert(portfolio_save_csv(portfolio, path) ==
           PERSISTENCE_INVALID_DATA);

    FILE *file = fopen(path, "r");
    assert(file == NULL);
}

static void test_invalid_saved_holdings(const char *path)
{
    Portfolio portfolio;
    portfolio_init(&portfolio);
    assert(portfolio_create(&portfolio, "Validation Test") ==
           PORTFOLIO_OK);

    const Holding valid = {
        .asset = {
            .ticker = "AAPL",
            .name = "Apple",
            .category = ASSET_EQUITY
        },
        .quantity = 10,
        .average_purchase_price_cents = 15000,
        .current_price_cents = 16500
    };

    assert(portfolio_add_holding(&portfolio, &valid) == PORTFOLIO_OK);

    /* Deliberately corrupt stored fields to test save-time validation. */
    portfolio.holdings[0].quantity = 0;
    assert_save_rejected(&portfolio, path);

    portfolio.holdings[0] = valid;
    portfolio.holdings[0].average_purchase_price_cents = 0;
    assert_save_rejected(&portfolio, path);

    portfolio.holdings[0] = valid;
    portfolio.holdings[0].current_price_cents = -1;
    assert_save_rejected(&portfolio, path);

    portfolio.holdings[0] = valid;
    portfolio.holdings[0].asset.category = (AssetCategory)99;
    assert_save_rejected(&portfolio, path);

    /* Stored tickers must already be uppercase and valid. */
    portfolio.holdings[0] = valid;
    strcpy(portfolio.holdings[0].asset.ticker, "aapl");
    assert_save_rejected(&portfolio, path);

    portfolio.holdings[0] = valid;
    memset(portfolio.holdings[0].asset.ticker, 'A', TICKER_CAPACITY);
    assert_save_rejected(&portfolio, path);

    /* Stored names must be terminated and already trimmed. */
    portfolio.holdings[0] = valid;
    memset(portfolio.holdings[0].asset.name, 'A', ASSET_NAME_CAPACITY);
    assert_save_rejected(&portfolio, path);

    portfolio.holdings[0] = valid;
    strcpy(portfolio.holdings[0].asset.name, " Apple ");
    assert_save_rejected(&portfolio, path);

    /* Duplicate holdings must also be rejected during saving. */
    portfolio.holdings[0] = valid;
    portfolio.holdings[1] = valid;
    portfolio.holding_count = 2;
    assert_save_rejected(&portfolio, path);
}

static void test_save_open_error(const char *path)
{
    Portfolio portfolio;
    portfolio_init(&portfolio);
    assert(portfolio_create(&portfolio, "Open Error Test") ==
           PORTFOLIO_OK);

    /* The supplied path does not exist and therefore cannot be a directory. */
    char invalid_path[4096];
    int written = snprintf(
        invalid_path,
        sizeof(invalid_path),
        "%s/portfolio.csv",
        path
    );

    assert(written > 0);
    assert((size_t)written < sizeof(invalid_path));

    assert(portfolio_save_csv(&portfolio, invalid_path) ==
           PERSISTENCE_OPEN_ERROR);

    assert(portfolio.is_created);
    assert(portfolio.holding_count == 0);
    assert(strcmp(portfolio.name, "Open Error Test") == 0);
}

int main(int argc, char *argv[])
{
    /* The Makefile supplies a path inside a fresh temporary directory. */
    assert(argc == 2);

    test_rejected_save(argv[1]);
    test_invalid_saved_holdings(argv[1]);
    test_save_open_error(argv[1]);
    test_save_empty_portfolio(argv[1]);
    test_save_and_overwrite_protection(argv[1]);

    printf("Persistence tests passed.\n");

    return 0;
}