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

/* Compare meaningful fields rather than raw structure bytes. */
static void assert_portfolios_equal(
    const Portfolio *actual,
    const Portfolio *expected
)
{
    assert(actual->is_created == expected->is_created);
    assert(strcmp(actual->name, expected->name) == 0);
    assert(actual->base_currency == expected->base_currency);
    assert(actual->holding_count == expected->holding_count);

    for (size_t i = 0; i < expected->holding_count; i++)
    {
        const Holding *a = &actual->holdings[i];
        const Holding *e = &expected->holdings[i];

        assert(strcmp(a->asset.ticker, e->asset.ticker) == 0);
        assert(strcmp(a->asset.name, e->asset.name) == 0);
        assert(a->asset.category == e->asset.category);
        assert(a->quantity == e->quantity);
        assert(a->average_purchase_price_cents ==
               e->average_purchase_price_cents);
        assert(a->current_price_cents == e->current_price_cents);
    }
}

static void test_csv_round_trip(const char *path)
{
    Portfolio original;
    portfolio_init(&original);

    assert(portfolio_create(&original, "My \"Main\", Portfolio") ==
           PORTFOLIO_OK);

    Holding holding = {
        .asset = {
            .ticker = "AAPL",
            .name = "Apple, \"Example\"\nSecond line",
            .category = ASSET_EQUITY
        },
        .quantity = 10,
        .average_purchase_price_cents = 15005,
        .current_price_cents = 16500
    };

    assert(portfolio_add_holding(&original, &holding) == PORTFOLIO_OK);

    strcpy(holding.asset.ticker, "FUND");
    strcpy(holding.asset.name, "Example ETF");
    holding.asset.category = ASSET_ETF;
    holding.quantity = 2;
    holding.current_price_cents = 0;

    assert(portfolio_add_holding(&original, &holding) == PORTFOLIO_OK);

    strcpy(holding.asset.ticker, "OTHER");
    strcpy(holding.asset.name, "Other Asset");
    holding.asset.category = ASSET_OTHER;

    assert(portfolio_add_holding(&original, &holding) == PORTFOLIO_OK);
    assert(portfolio_save_csv(&original, path) == PERSISTENCE_OK);

    Portfolio loaded;
    portfolio_init(&loaded);

    /* Successful loading replaces the destination's previous contents. */
    assert(portfolio_create(&loaded, "Previous Portfolio") ==
           PORTFOLIO_OK);

    assert(portfolio_load_csv(&loaded, path) == PERSISTENCE_OK);
    assert_portfolios_equal(&loaded, &original);

    /* Remove only the fixture created by this test. */
    assert(remove(path) == 0);
}

static void test_empty_csv_round_trip(const char *path)
{
    Portfolio original;
    portfolio_init(&original);

    assert(portfolio_create(&original, "Empty Portfolio") ==
           PORTFOLIO_OK);
    assert(portfolio_save_csv(&original, path) == PERSISTENCE_OK);

    Portfolio loaded;
    portfolio_init(&loaded);

    assert(portfolio_load_csv(&loaded, path) == PERSISTENCE_OK);
    assert_portfolios_equal(&loaded, &original);
    assert(loaded.is_created);
    assert(loaded.holding_count == 0);

    assert(remove(path) == 0);
}

/* Create a fixture only at the fresh temporary path supplied by the tests. */
static void write_csv_fixture(const char *path, const char *contents)
{
    FILE *file = fopen(path, "wx");
    assert(file != NULL);

    assert(fputs(contents, file) != EOF);
    assert(fclose(file) == 0);
}

static void test_rejected_csv_loads(const char *path)
{
    Portfolio active;
    portfolio_init(&active);
    assert(portfolio_create(&active, "Keep This Portfolio") ==
           PORTFOLIO_OK);

    Holding holding = {
        .asset = {
            .ticker = "MSFT",
            .name = "Microsoft",
            .category = ASSET_EQUITY
        },
        .quantity = 5,
        .average_purchase_price_cents = 20000,
        .current_price_cents = 22000
    };

    assert(portfolio_add_holding(&active, &holding) == PORTFOLIO_OK);

    /* Preserve a reference snapshot for every failed-load check. */
    const Portfolio expected = active;

    assert(portfolio_load_csv(NULL, path) ==
           PERSISTENCE_INVALID_ARGUMENT);
    assert(portfolio_load_csv(&active, NULL) ==
           PERSISTENCE_INVALID_ARGUMENT);
    assert(portfolio_load_csv(&active, "") ==
           PERSISTENCE_INVALID_ARGUMENT);

    /* The temporary destination does not exist before fixtures are written. */
    assert(portfolio_load_csv(&active, path) ==
           PERSISTENCE_OPEN_ERROR);
    assert_portfolios_equal(&active, &expected);

    const char *invalid_files[] = {
        /* Empty file. */
        "",

        /* Unsupported version. */
        "RiskEngine,2\n",

        /* Missing metadata and header records. */
        "RiskEngine,1\n",

        /* Incorrect column names. */
        "RiskEngine,1\n"
        "portfolio,\"Imported\",USD\n"
        "ticker,name,category,quantity,purchase,current\n",

        /* Unclosed quoted name. */
        "RiskEngine,1\n"
        "portfolio,\"Imported\n",

        /* Unexpected text after a closing quote. */
        "RiskEngine,1\n"
        "portfolio,\"Imported\"x,USD\n",

        /* A valid first holding followed by a malformed record. */
        "RiskEngine,1\n"
        "portfolio,\"Imported\",USD\n"
        "ticker,name,category,quantity,"
        "average_purchase_price_cents,current_price_cents\n"
        "\"AAPL\",\"Apple\",EQUITY,10,15000,16500\n"
        "\"TSLA\",\"Tesla\",EQUITY\n"
    };

    for (size_t i = 0;
         i < sizeof(invalid_files) / sizeof(invalid_files[0]);
         i++)
    {
        write_csv_fixture(path, invalid_files[i]);

        assert(portfolio_load_csv(&active, path) ==
               PERSISTENCE_FORMAT_ERROR);

        /* Even a late failure must not replace or partially modify data. */
        assert_portfolios_equal(&active, &expected);

        assert(remove(path) == 0);
    }
}

static void test_invalid_imported_holdings(const char *path)
{
    Portfolio active;
    portfolio_init(&active);

    assert(portfolio_create(&active, "Keep This Portfolio") ==
           PORTFOLIO_OK);

    const Portfolio expected = active;

    const char *invalid_rows[] = {
        /* Invalid quantity: zero, negative, partial text and overflow. */
        "\"AAPL\",\"Apple\",EQUITY,0,15000,16500\n",
        "\"AAPL\",\"Apple\",EQUITY,-1,15000,16500\n",
        "\"AAPL\",\"Apple\",EQUITY,10abc,15000,16500\n",
        "\"AAPL\",\"Apple\",EQUITY,9223372036854775808,15000,16500\n",

        /* Purchase prices must be positive integer cents. */
        "\"AAPL\",\"Apple\",EQUITY,10,0,16500\n",
        "\"AAPL\",\"Apple\",EQUITY,10,150.00,16500\n",

        /* Current prices cannot be negative or exceed int64_t. */
        "\"AAPL\",\"Apple\",EQUITY,10,15000,-1\n",
        "\"AAPL\",\"Apple\",EQUITY,10,15000,9223372036854775808\n",

        /* Invalid category, ticker and asset name. */
        "\"AAPL\",\"Apple\",BOND,10,15000,16500\n",
        "\"1ABC\",\"Apple\",EQUITY,10,15000,16500\n",
        "\"AAPL\",\"   \",EQUITY,10,15000,16500\n",

        /* Normalisation must reveal duplicate tickers. */
        (
            "\"aapl\",\"Apple\",EQUITY,10,15000,16500\n"
            "\"AAPL\",\"Apple Again\",EQUITY,1,15000,16500\n"
        )
    };

    const char *prefix =
        "RiskEngine,1\n"
        "portfolio,\"Imported\",USD\n"
        "ticker,name,category,quantity,"
        "average_purchase_price_cents,current_price_cents\n";

    for (size_t i = 0;
         i < sizeof(invalid_rows) / sizeof(invalid_rows[0]);
         i++)
    {
        char contents[1024];

        /* Assemble a valid file header followed by invalid holding data. */
        int written = snprintf(
            contents,
            sizeof(contents),
            "%s%s",
            prefix,
            invalid_rows[i]
        );

        assert(written > 0);
        assert((size_t)written < sizeof(contents));

        write_csv_fixture(path, contents);

        assert(portfolio_load_csv(&active, path) ==
               PERSISTENCE_INVALID_DATA);
        assert_portfolios_equal(&active, &expected);

        assert(remove(path) == 0);
    }
}

static void test_csv_line_endings(const char *path)
{
    /* CRLF record endings, with no newline after the final record. */
    const char *contents =
        "RiskEngine,1\r\n"
        "portfolio,\"Windows File\",USD\r\n"
        "ticker,name,category,quantity,"
        "average_purchase_price_cents,current_price_cents\r\n"
        "\"aapl\",\"Apple\",EQUITY,1,15005,16500";

    write_csv_fixture(path, contents);

    Portfolio loaded;
    portfolio_init(&loaded);

    assert(portfolio_load_csv(&loaded, path) == PERSISTENCE_OK);
    assert(strcmp(loaded.name, "Windows File") == 0);
    assert(loaded.holding_count == 1);

    /* Import uses the normal portfolio ticker-normalisation rules. */
    assert(strcmp(loaded.holdings[0].asset.ticker, "AAPL") == 0);
    assert(loaded.holdings[0].quantity == 1);
    assert(loaded.holdings[0].average_purchase_price_cents == 15005);
    assert(loaded.holdings[0].current_price_cents == 16500);

    assert(remove(path) == 0);
}

static void test_csv_capacity(const char *path)
{
    FILE *file = fopen(path, "wx");
    assert(file != NULL);

    assert(fputs(
        "RiskEngine,1\n"
        "portfolio,\"Capacity Test\",USD\n"
        "ticker,name,category,quantity,"
        "average_purchase_price_cents,current_price_cents\n",
        file
    ) != EOF);

    /* Exactly 100 valid, distinct holdings must load successfully. */
    for (size_t i = 0; i < PORTFOLIO_MAX_HOLDINGS; i++)
    {
        assert(fprintf(
            file,
            "\"T%zu\",\"Asset %zu\",OTHER,1,100,200\n",
            i,
            i
        ) > 0);
    }

    assert(fclose(file) == 0);

    Portfolio loaded;
    portfolio_init(&loaded);

    assert(portfolio_load_csv(&loaded, path) == PERSISTENCE_OK);
    assert(loaded.holding_count == PORTFOLIO_MAX_HOLDINGS);

    /* Verify each imported record, including the final available slot. */
    for (size_t i = 0; i < PORTFOLIO_MAX_HOLDINGS; i++)
    {
        char expected_ticker[TICKER_CAPACITY];
        snprintf(expected_ticker, sizeof(expected_ticker), "T%zu", i);

        assert(strcmp(loaded.holdings[i].asset.ticker,
                      expected_ticker) == 0);
        assert(loaded.holdings[i].quantity == 1);
        assert(loaded.holdings[i].average_purchase_price_cents == 100);
        assert(loaded.holdings[i].current_price_cents == 200);
    }

    const Portfolio expected = loaded;

    /* Append one extra record to this test's existing fixture. */
    file = fopen(path, "a");
    assert(file != NULL);
    assert(fputs("\"EXTRA\",\"Extra Asset\",OTHER,1,100,200\n",
                 file) != EOF);
    assert(fclose(file) == 0);

    /* Reject the oversized import without replacing existing data. */
    assert(portfolio_load_csv(&loaded, path) ==
           PERSISTENCE_INVALID_DATA);
    assert_portfolios_equal(&loaded, &expected);

    assert(remove(path) == 0);
}

static void test_csv_field_limits(const char *path)
{
    Portfolio active;
    portfolio_init(&active);
    assert(portfolio_create(&active, "Keep This Portfolio") ==
           PORTFOLIO_OK);

    const Portfolio expected = active;

    const char *prefix =
        "RiskEngine,1\n"
        "portfolio,\"Imported\",USD\n"
        "ticker,name,category,quantity,"
        "average_purchase_price_cents,current_price_cents\n";

    char name[129];
    char contents[1024];

    /* A 64-byte name fits the parser but exceeds the asset-name limit. */
    memset(name, 'A', 64);
    name[64] = '\0';

    int written = snprintf(
        contents, sizeof(contents),
        "%s\"AAPL\",\"%s\",EQUITY,1,100,200\n",
        prefix, name
    );

    assert(written > 0 && (size_t)written < sizeof(contents));
    write_csv_fixture(path, contents);

    assert(portfolio_load_csv(&active, path) ==
           PERSISTENCE_INVALID_DATA);
    assert_portfolios_equal(&active, &expected);
    assert(remove(path) == 0);

    /* A 128-byte field exceeds the parser's 127-byte text capacity. */
    memset(name, 'A', 128);
    name[128] = '\0';

    written = snprintf(
        contents, sizeof(contents),
        "%s\"AAPL\",\"%s\",EQUITY,1,100,200\n",
        prefix, name
    );

    assert(written > 0 && (size_t)written < sizeof(contents));
    write_csv_fixture(path, contents);

    assert(portfolio_load_csv(&active, path) ==
           PERSISTENCE_FORMAT_ERROR);
    assert_portfolios_equal(&active, &expected);
    assert(remove(path) == 0);

    /* A holding record must not contain a seventh column. */
    written = snprintf(
        contents, sizeof(contents),
        "%s\"AAPL\",\"Apple\",EQUITY,1,100,200,EXTRA\n",
        prefix
    );

    assert(written > 0 && (size_t)written < sizeof(contents));
    write_csv_fixture(path, contents);

    assert(portfolio_load_csv(&active, path) ==
           PERSISTENCE_FORMAT_ERROR);
    assert_portfolios_equal(&active, &expected);
    assert(remove(path) == 0);
}

int main(int argc, char *argv[])
{
    /* The Makefile supplies a path inside a fresh temporary directory. */
    assert(argc == 2);

    test_rejected_save(argv[1]);
    test_invalid_saved_holdings(argv[1]);
    test_save_open_error(argv[1]);
    test_save_empty_portfolio(argv[1]);
    test_csv_round_trip(argv[1]);
    test_empty_csv_round_trip(argv[1]);
    test_rejected_csv_loads(argv[1]);
    test_invalid_imported_holdings(argv[1]);
    test_csv_line_endings(argv[1]);
    test_csv_capacity(argv[1]);
    test_csv_field_limits(argv[1]);
    test_save_and_overwrite_protection(argv[1]);

    printf("Persistence tests passed.\n");

    return 0;
}