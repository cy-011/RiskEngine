#include <stdio.h>
#include <inttypes.h>

#include "cli.h"
#include "valuation.h"
#include "persistence.h"

// Collect holding fields without modiying the portfolio.
static InputResult read_holding(Holding *holding)
{
    InputResult result;
    int category;

    result = read_string(
        "Ticker: ",
        holding->asset.ticker,
        sizeof(holding->asset.ticker)
    );

    if (result != INPUT_OK)
    {
        return result;
    }

    result = read_string(
        "Asset name: ",
        holding->asset.name,
        sizeof(holding->asset.name)
    );

    if (result != INPUT_OK)
    {
        return result;
    }

    printf("Categories: 1. Equity 2. ETF 3. Other\n");
    result = read_int("Category: ", &category);

    if (result != INPUT_OK)
    {
        return result;
    }

    // Map user-facing choices to the internal enum values.
    switch (category)
    {
        case 1:
        holding->asset.category = ASSET_EQUITY;
        break;

        case 2:
        holding->asset.category = ASSET_ETF;
        break;

        case 3:
        holding->asset.category = ASSET_OTHER;
        break;

        default:
        return INPUT_INVALID;
    }

    result = read_int("Whole-share quantity: ", &holding->quantity);

    if (result != INPUT_OK)
    {
        return result;
    }

    result = read_money(
        "Average purchase price per share (USD): ",
        &holding->average_purchase_price_cents
    );

    if (result != INPUT_OK)
    {
        return result;
    }

    return read_money(
        "Current price per share (USD): ",
        &holding->current_price_cents
    );
}

InputResult cli_create_portfolio(Portfolio *portfolio)
{
    if (portfolio == NULL)
    {
        printf("Portfolio is unavailble.\n");
        return INPUT_INVALID;
    }

    // Prevent replacement before asking for another name.
    if (portfolio->is_created)
    {
        printf("A portfolio already eists: %s\n", portfolio->name);
        return INPUT_OK;
    }

    char name[PORTFOLIO_NAME_CAPACITY];
    InputResult result =
        read_string("Portfolio name: ", name, sizeof(name));

    if (result == INPUT_END)
    {
        return INPUT_END;
    }

    if (result == INPUT_INVALID)
    {
        printf("Invalid name. Enter 1 to %d bytes of text.\n",
               PORTFOLIO_NAME_CAPACITY - 1);
        return INPUT_INVALID;
    }

    PortfolioResult created = portfolio_create(portfolio, name);

    if (created == PORTFOLIO_OK)
    {
        printf("Portfolio created: %s (USD)\n", portfolio->name);
    }
    else
    {
        printf("Portfolio could not be created.\n");
    }

    return INPUT_OK;
}

InputResult cli_add_holding(Portfolio *portfolio)
{
    if (portfolio == NULL)
    {
        printf("Portfolio is unavailble.\n");
        return INPUT_INVALID;
    }

    // Reject unavailable operations before requesting any input.
    if (!portfolio->is_created)
    {
        printf("Create a portfolio first.\n");
        return INPUT_OK;
    }

    if (portfolio->holding_count >= PORTFOLIO_MAX_HOLDINGS)
    {
        printf("The portfolio is full.\n");
        return INPUT_OK;
    }

    // Partial entry stays local until all validation aucceeds.
    Holding holding = {0};
    InputResult result = read_holding(&holding);

    if (result == INPUT_END)
    {
        return INPUT_END;
    }

    if (result == INPUT_INVALID)
    {
        printf("Invalid input. Holding was not added.\n");
        return INPUT_INVALID;
    }

    PortfolioResult added = portfolio_add_holding(portfolio, &holding);

    switch (added)
    {
        case PORTFOLIO_OK:
            printf("Holding added successfully.\n");
            break;

        case PORTFOLIO_DUPLICATE_TICKER:
            printf("That ticker already exists.\n");
            break;

        case PORTFOLIO_INVALID_TICKER:
            printf("Invalid ticker format.\n");
            break;

        case PORTFOLIO_INVALID_ASSET_NAME:
            printf("Invalid asset name.\n");
            break;

        case PORTFOLIO_INVALID_CATEGORY:
            printf("Invalid asset category.\n");
            break;

        case PORTFOLIO_INVALID_QUANTITY:
            printf("Quantity musy be greater than zero.\n");
            break;

        case PORTFOLIO_INVALID_PRICE:
            printf("Purchase price must be positive; "
                   "current price cannot be negative.\n");
            break;

        default:
            printf("Holding could not be added.\n");
            break;
    }

    // Domain results are handled above; input did not end.
    return INPUT_OK;
}

// Convert an asset category into readable display text.
static const char *category_name(AssetCategory category)
{
    switch (category)
    {
        case ASSET_EQUITY:
            return "Equity";

        case ASSET_ETF:
            return "ETF";

        case ASSET_OTHER:
            return "Other";

        default:
            return "Unknown";
    }
}

// Prices are non-negative and store as integer cents.
static void display_holding(const Holding *holding)
{
    printf("\nTicker: %s\n", holding->asset.ticker);
    printf("Asset: %s\n", holding->asset.name);
    printf("Category: %s\n", category_name(holding->asset.category));
    printf("Quantity: %d\n", holding->quantity);

    // Division gives whole dollars; remainder gives cents.
    printf("Average purchase price: USD %" PRId64 ".%02" PRId64 "\n",
            holding->average_purchase_price_cents / 100,
            holding->average_purchase_price_cents % 100);

    printf("Current price: USD %" PRId64 ".%02" PRId64 "\n",
            holding->current_price_cents / 100,
            holding->current_price_cents % 100);
}

// Print signed integer cents, including losses smaller then one dollar.
static void print_money(int64_t cents)
{
    bool negative = cents < 0;

    // Find the magnitude without directly negating INT64_MIN.
    uint64_t magnitude = negative
        ? (uint64_t)(-(cents + 1)) + 1
        : (uint64_t)cents;

    printf("USD %s%" PRIu64 ".%02" PRIu64,
            negative ? "-" : "",
            magnitude / 100,
            magnitude % 100);
}

void cli_display_holdings(const Portfolio *portfolio)
{
    if (portfolio == NULL)
    {
        printf("Portfolio is unavailable.\n");
        return;
    }

    if (!portfolio->is_created)
    {
        printf("Create a portfolio first.\n");
        return;
    }

    printf("\nPortfolio: %s (USD)\n", portfolio->name);
    printf("Holdings: %zu\n", portfolio->holding_count);

    if (portfolio->holding_count == 0)
    {
        printf("No holdings in this portfolio.\n");
        return;
    }

    // Display only active holdings.
    for (size_t i = 0; i < portfolio->holding_count; i ++)
    {
        display_holding(&portfolio->holdings[i]);
    }
}

InputResult cli_find_holding(const Portfolio *portfolio)
{
    if (portfolio == NULL)
    {
        printf("Portfolio is unavailable.\n");
        return INPUT_INVALID;
    }

    // Avoid prompting when there are no holdings to search.
    if (!portfolio->is_created)
    {
        printf("Create a portfolio first.\n");
        return INPUT_OK;
    }

    if (portfolio->holding_count == 0)
    {
        printf("No holdings in this portfolio.\n");
        return INPUT_OK;
    }

    char ticker[TICKER_CAPACITY];
    InputResult result =
        read_string("Ticke to find: ", ticker, sizeof(ticker));

    if (result == INPUT_END)
    {
        return INPUT_END;
    }

    if (result == INPUT_INVALID)
    {
        printf("Invalid ticker input.\n");
        return INPUT_INVALID;
    }

    // Lookup normalises the ticker without modifying the portfolio.
    const Holding *holding = portfolio_find_holding(portfolio, ticker);

    if (holding == NULL)
    {
        printf("No matching holding found or ticker format is invalid.\n");
        return INPUT_OK;
    }

    display_holding(holding);

    return INPUT_OK;
}

InputResult cli_update_holding(Portfolio *portfolio)
{
    if (portfolio == NULL)
    {
        printf("Portfolio is unavailable.\n");
        return INPUT_INVALID;
    }

    if (!portfolio->is_created)
    {
        printf("Create a portfolio first.\n");
        return INPUT_OK;
    }

    if (portfolio->holding_count == 0)
    {
        printf("No holdings in this portfolio.\n");
        return INPUT_OK;
    }

    char ticker[TICKER_CAPACITY];
    InputResult result =
        read_string("Tickler to update: ", ticker, sizeof(ticker));

    if (result == INPUT_END)
    {
        return INPUT_END;
    }

    if (result == INPUT_INVALID)
    {
        printf("Invalid ticker input.\n");
        return INPUT_INVALID;
    }

    const Holding *holding = portfolio_find_holding(portfolio, ticker);

    if (holding == NULL)
    {
        printf("No matching holding found or ticker format is invalid.\n");
        return INPUT_OK;
    }

    // Show existing values before collecting their replacement.
    display_holding(holding);
    printf("\nEnter replacement values for this holding.\n");

    int quantity;
    int64_t purchase_price;
    int64_t current_price;

    result = read_int("New whole-share quantity: ", &quantity); // Read Quantity

    if (result == INPUT_END)
    {
        return INPUT_END;
    }

    if (result == INPUT_INVALID)
    {
        printf("Invalid quantity input. Holding was not updated.\n");
        return INPUT_INVALID;
    }

    result = read_money(
        "New average purchase price per share (USD): ", &purchase_price); // Read Average Price

    if (result == INPUT_END)
    {
        return INPUT_END;
    }

    if (result == INPUT_INVALID)
    {
        printf("Invalid price input. Holding was not updated.\n");
        return INPUT_INVALID;
    }

    result = read_money(
        "New current price per share (USD): ", &current_price); // Read Current Price

    if (result == INPUT_END)
    {
        return INPUT_END;
    }

    if (result == INPUT_INVALID)
    {
        printf("Invalid price input. Holding was not updated.\n");
        return INPUT_INVALID;
    }

    // Apply changes after every field have been collected.
    PortfolioResult updated = portfolio_update_holding(
        portfolio,
        ticker,
        quantity,
        purchase_price,
        current_price
    );

    switch (updated)
    {
        case PORTFOLIO_OK:
            printf("Holding updated successfully.\n");
            break;

        case PORTFOLIO_INVALID_QUANTITY:
            printf("Quantity must be greater than zero.\n");
            break;

        case PORTFOLIO_INVALID_PRICE:
            printf("Purchase price must be greater than zero.; "
                   "Current price cannot be negative.\n");
            break;

        default:
            printf("Holding could not be updated.\n");
            break;
    }

    return INPUT_OK;
}

InputResult cli_remove_holding(Portfolio *portfolio)
{
    if (portfolio == NULL)
    {
        printf("Portfolio is unavailable.\n");
        return INPUT_INVALID;
    }

    // Avoid prompting when removal is unavailable.
    if (!portfolio->is_created)
    {
        printf("Create a portfolio first.\n");
        return INPUT_OK;
    }

    if (portfolio->holding_count == 0)
    {
        printf("No holdings in this portfolio.\n");
        return INPUT_OK;
    }

    char ticker[TICKER_CAPACITY];
    InputResult result =
        read_string("TIcker to remove: ", ticker, sizeof(ticker));

    if (result == INPUT_END)
    {
        return INPUT_END;
    }

    if (result == INPUT_INVALID)
    {
        printf("Invalid ticker input.\n");
        return INPUT_INVALID;
    }

    const Holding *holding = portfolio_find_holding(portfolio, ticker);

    if (holding == NULL)
    {
        printf("No matching holding found or ticker format is invalid.\n");
        return INPUT_OK;
    }

    display_holding(holding);

    int confirmation;
    result = read_int(
        "Remove this holding? Enter 1 to confirm or 0 to cancel: ",
        &confirmation
    );

    if (result == INPUT_END)
    {
        return INPUT_END;
    }

    if (result == INPUT_INVALID)
    {
        printf("Invalid confirmation. Holding was not removed.\n");
        return INPUT_INVALID;
    }

    if (confirmation != 1)
    {
        printf("Removal cancelled.\n");
        return INPUT_OK;
    }

    PortfolioResult removed = portfolio_remove_holding(portfolio, ticker);

    // Do not use earlier holding pointer after array compaction.
    printf("%s\n", removed == PORTFOLIO_OK
                        ? "Holding remvoed successfully."
                        : "Holding could not be removed.");

    return INPUT_OK;
}

void cli_display_valuation(const Portfolio *portfolio)
{
    if (portfolio == NULL)
    {
        printf("Portfolio is unavailable.\n");
        return;
    }

    if (!portfolio->is_created)
    {
        printf("Create a portfolio first.\n");
        return;
    }

    // Validate every holding and the totals before printing the report.
    PortfolioValuation totals;
    ValuationResult result =
        portfolio_calculate_valuation(portfolio, &totals);

    if (result != VALUATION_OK)
    {
        if (result == VALUATION_OVERFLOW)
        {
            printf("Valuation unavailble: monetary values exceed "
                   "the supported range.\n");
        }
        else
        {
            printf("Valuation unavaiable: invalid portfolio data.\n");
        }

        return;
    }

    printf("\nPortfolio Valuation: %s (USD)\n", portfolio->name);
    printf("Holdings: %zu\n", portfolio->holding_count);

    if (portfolio->holding_count == 0)
    {
        printf("No holdings in this portfolio.\n");
    }

    for (size_t i = 0; i < portfolio->holding_count; i++)
    {
        const Holding *holding = &portfolio->holdings[i];
        HoldingValuation value;

        result = holding_calculate_valuation(holding, &value);

        if (result != VALUATION_OK)
        {
            printf("Unable to calculate holding valuation.\n");
            return;
        }

        printf("\n%s - %s\n",
               holding->asset.ticker,
               holding->asset.name);

        printf("Category: %s\n",
                category_name(holding->asset.category));
        printf("Quantity: %d\n", holding->quantity);

        printf("Average purchase price: ");
        print_money(holding->average_purchase_price_cents);
        printf("\n");

        printf("Current price: ");
        print_money(holding->current_price_cents);
        printf("\n");

        printf("Market value: ");
        print_money(value.market_value_cents);
        printf("\n");

        printf("Cost basis: ");
        print_money(value.cost_basis_cents);
        printf("\n");

        printf("Unrealises P&L: ");
        print_money(value.unrealised_pnl_cents);
        printf("\n");

        double return_percent;

        result = valuation_calculate_return(
                 value.unrealised_pnl_cents,
                 value.cost_basis_cents,
                 &return_percent
        );

        if (result == VALUATION_OK)
        {
            printf("Unrealised return: %.2f%%\n", return_percent);
        }
        else if (result == VALUATION_ZERO_DENOMINATOR)
        {
            printf("Unrealised return: N/A (zero cost basis)\n");
        }
        else
        {
            printf("Unrealised return: N/A (invalid inputs)\n");
        }

        double weight;

        result = valuation_calculate_weight(
                 value.market_value_cents,
                 totals.total_market_value_cents,
                 &weight
        );

        if (result == VALUATION_OK)
        {
            printf("Allocation: %.2f%%\n", weight * 100.0);
        }
        else if (result == VALUATION_ZERO_DENOMINATOR)
        {
            printf("Allocation: N/A (zero portfolio market value)\n");
        }
        else
        {
            printf("Allocation: N/A (invalid inputs)\n");
        }
    }

    printf("\nPortfolio Totals\n");

    printf("Market value: ");
    print_money(totals.total_market_value_cents);
    printf("\n");

    printf("Cost basis: ");
    print_money(totals.total_cost_basis_cents);
    printf("\n");

    printf("Unrealised P&L: ");
    print_money(totals.total_unrealised_pnl_cents);
    printf("\n");

    double portfolio_return;

    result = valuation_calculate_return(
             totals.total_unrealised_pnl_cents,
             totals.total_cost_basis_cents,
             &portfolio_return
    );

    if (result == VALUATION_OK)
    {
        printf("Unrealised return: %.2f%%\n", portfolio_return);
    }
    else if (result == VALUATION_ZERO_DENOMINATOR)
    {
        printf("Unrealised return: N/A (zero cost basis)\n");
    }
    else
    {
        printf("Unrealised return: N/A (invalid inputs)\n");
    }
}

InputResult cli_save_portfolio(const Portfolio *portfolio)
{
    if (portfolio == NULL)
    {
        printf("Portfolio is unavailable.\n");
        return INPUT_INVALID;
    }

    if (!portfolio->is_created)
    {
        printf("Create a portfolio first.\n");
        return INPUT_OK;
    }

    char path[128];

    printf("Enter a new file path. Existing files will not be overwritten.\n");

    InputResult result =
        read_string("CSV destination: ", path, sizeof(path));

    if (result == INPUT_END)
    {
        return INPUT_END;
    }

    if (result == INPUT_INVALID)
    {
        printf("Invalid path input. Portfolio was not saved.\n");
        return INPUT_INVALID;
    }

    PersistenceResult saved = portfolio_save_csv(portfolio, path);

    switch (saved)
    {
        case PERSISTENCE_OK:
            printf("Portfolio saved to: %s\n", path);
            break;

        case PERSISTENCE_OPEN_ERROR:
            printf("Could not create the file. Check that folder "
                   "exists, the path is writable and the file "
                   "does not already exist.\n");
            break;

        case PERSISTENCE_INVALID_DATA:
            printf("Portfolio contains invalid data and was not saved.\n");
            break;

        case PERSISTENCE_WRITE_ERROR:
            printf("Saving failed while writing or closing the file. "
                   "An incomplete file may remain.\n");
            break;

        default:
            printf("Portfolio could not be saved.\n");
            break;
    }

    return INPUT_OK;
}

InputResult cli_load_portfolio(Portfolio *portfolio)
{
    if (portfolio == NULL)
    {
        printf("Portfolio is unavailable.\n");
        return INPUT_INVALID;
    }

    char path[128];
    InputResult input =
        read_string("CSV source: ", path, sizeof(path));

    if (input == INPUT_END)
    {
        return INPUT_END;
    }

    if (input == INPUT_INVALID)
    {
        printf("Invalid path input. Portfolio was not loaded.\n");
        return INPUT_INVALID;
    }

    Portfolio loaded;
    portfolio_init(&loaded);

    PersistenceResult result = portfolio_load_csv(&loaded, path);

    if (result != PERSISTENCE_OK)
    {
        switch (result)
        {
            case PERSISTENCE_OPEN_ERROR:
                printf("Could not open the file. Check the path "
                       "and read permissions.\n");
                break;

            case PERSISTENCE_READ_ERROR:
                printf("Loading failed while reading or closing the file.\n");
                break;

            case PERSISTENCE_FORMAT_ERROR:
                printf("Invalid CSV format, version or headers.\n");
                break;

            case PERSISTENCE_INVALID_DATA:
                printf("CSV contains invalid portfolio or holding data.\n");
                break;

            default:
                printf("Portfolio could not be loaded.\n");
                break;
        }

        return INPUT_OK;
    }

    printf("Loading file contains portfolio: %s (%zu holdings)\n",
           loaded.name,
           loaded.holding_count);

    // Request confirmation after source has been validated.
    if (portfolio->is_created)
    {
        printf("Current portfolio: %s\n", portfolio->name);

        int confirmation;
        input = read_int(
            "Replace current portfolio? Enter 1 to confirm or 0 to cancel: ",
            &confirmation
        );

        if (input == INPUT_END)
        {
            return INPUT_END;
        }

        if (input == INPUT_INVALID)
        {
            printf("Invalid confirmation. Current portfolio was preserved.\n");
            return INPUT_INVALID;
        }

        if (confirmation != 1)
        {
            printf("Loading cancelled. Current portfolio was preserved.\n");
            return INPUT_OK;
        }
    }

    *portfolio = loaded;

    printf("Portfolio loaded successfully: %s\n", portfolio->name);

    return INPUT_OK;
}