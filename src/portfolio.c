#include <ctype.h>
#include <string.h>

#include "portfolio.h"

// Restrict ticker letters to ASCII for predictable identifiers.
static bool is_ticker_letter(unsigned char ch)
{
    return (ch >= 'A' && ch <= 'Z') ||
           (ch >= 'a' && ch <= 'z');
}

// Validate and uppercase a ticker without modifying the original.
static bool normalise_ticker(
    const char *source,
    char destination[TICKER_CAPACITY])
{
    size_t length = 0;

    // Measure the ticker without reading beyond its array.
    while (length < TICKER_CAPACITY && source[length] != '\0')
    {
        length++;
    }

    // Reject empty tickers or a missing null terminator.
    if (length == 0 || length == TICKER_CAPACITY)
    {
        return false;
    }

    if (!is_ticker_letter((unsigned char)source[0]))
    {
        return false;
    }

    // Validate every character before writing the result.
    for (size_t i = 0; i < length; i++)
    {
        unsigned char ch = (unsigned char)source[i];

        bool is_digit = ch >= '0' && ch <= '9';

        if (!is_ticker_letter(ch) && !is_digit &&
            ch != '.' && ch != '-')
        {
            return false;
        }
    }

    for (size_t i = 0; i < length; i++)
    {
        unsigned char ch = (unsigned char)source[i];

        if (ch >= 'a' && ch <= 'z')
        {
            ch = (unsigned char)(ch - 'a' + 'A');
        }

        destination[i] = (char)ch;
    }

    destination[length] = '\0';

    return true;
}

void portfolio_init(Portfolio *portfolio)
{
    // Clear all fields, including the name, holdings and count.
    *portfolio = (Portfolio){0};

    portfolio->base_currency = CURRENCY_USD;
    portfolio->is_created = false;
}

PortfolioResult portfolio_create(Portfolio *portfolio, const char *name)
{
    if (portfolio == NULL || name == NULL)
    {
        return PORTFOLIO_INVALID_ARGUMENT;
    }

    // never overwrite an existing portfolio.
    if (portfolio->is_created)
    {
        return PORTFOLIO_ALREADY_CREATED;
    }

    // Skip leading whitespace without modifying the supplied name.
    const char *start = name;

    while (isspace((unsigned char)*start))
    {
        start++;
    }

    // Excluse trailing whitespace from the name.
    const char *end = start + strlen(start);

    while (end > start && isspace((unsigned char)*(end - 1)))
    {
        end--;
    }

    size_t length = (size_t)(end - start);

    // Leave space for the terminating null character.
    if (length == 0 || length >= PORTFOLIO_NAME_CAPACITY)
    {
        return PORTFOLIO_INVALID_NAME;
    }

    // Change the portfolio only after all validation succeeds.
    memcpy(portfolio->name, start, length);
    portfolio->name[length] = '\0';
    portfolio->is_created = true;

    return PORTFOLIO_OK;
}

PortfolioResult portfolio_add_holding(
    Portfolio *portfolio,
    const Holding *holding)
{
    // reject missing objects before accessing their fields.
    if (portfolio == NULL || holding == NULL)
    {
        return PORTFOLIO_INVALID_ARGUMENT;
    }

    // Holding can only be added after portfolio creation.
    if (!portfolio->is_created)
    {
        return PORTFOLIO_NOT_CREATED;
    }

    // Prevent writing beyond the fixed-sie holdings array.
    if (portfolio->holding_count >= PORTFOLIO_MAX_HOLDINGS)
    {
        return PORTFOLIO_FULL;
    }

    // Validate and uppercase the ticker in a temporary buffer.
    char ticker[TICKER_CAPACITY];

    if (!normalise_ticker(holding->asset.ticker, ticker))
    {
        return PORTFOLIO_INVALID_TICKER;
    }

    // Locate the name's terminator within its allocated array.
    size_t name_length = 0;

    while (name_length < ASSET_NAME_CAPACITY &&
           holding->asset.name[name_length] != '\0')
        {
            name_length++;
        }

    // Rekect an empty name or an array without a terminator.
    if (name_length == 0 || name_length == ASSET_NAME_CAPACITY)
    {
        return PORTFOLIO_INVALID_ASSET_NAME;
    }

    // Use indices to identify the name without surrounding whitespace.
    size_t name_start = 0;
    size_t name_end = name_length;

    while (name_start < name_end &&
           isspace((unsigned char)holding->asset.name[name_start]))
    {
        name_start++;
    }

    while (name_end > name_start &&
       isspace((unsigned char)holding->asset.name[name_end - 1]))
    {
        name_end--;
    }

    // A whitespace-only name has no characters left after trimming.
    if (name_start == name_end)
    {
        return PORTFOLIO_INVALID_ASSET_NAME;
    }

    // Accept only the categories defined by the current data model.
    switch (holding->asset.category)
    {
        case ASSET_EQUITY:
        case ASSET_ETF:
        case ASSET_OTHER:
            break;

        default:
            return PORTFOLIO_INVALID_CATEGORY;
    }

    // Long-only holdings must contain at least one whole share.
    if (holding->quantity <= 0)
    {
        return PORTFOLIO_INVALID_QUANTITY;
    }

    // Purchase price must be positive; current value may fall to zero.
    if (holding->average_purchase_price_cents <= 0 ||
        holding->current_price_cents < 0)
    {
        return PORTFOLIO_INVALID_PRICE;
    }

    // Compare normalised tickers to reject duplicates regardless of case.
    for (size_t i = 0; i < portfolio->holding_count; i++)
    {
        if (strcmp(portfolio->holdings[i].asset.ticker, ticker) == 0)
        {
            return PORTFOLIO_DUPLICATE_TICKER;
        }
    }

    // Work on a copy so the caller's original holding stays unchanged.
    Holding validated = *holding;

    // Copy the uppercase ticker, including its null terminator.
    memcpy(validated.asset.ticker, ticker, strlen(ticker) + 1);

    // Copy the trimmed name and terminate its explicitly.
    size_t trimmed_length = name_end - name_start;

    memcpy(validated.asset.name,
           holding->asset.name + name_start,
           trimmed_length);
    validated.asset.name[trimmed_length] = '\0';

    // Commit the holding only after all checks succeed.
    portfolio->holdings[portfolio->holding_count] = validated;
    portfolio->holding_count++;

    return PORTFOLIO_OK;
}

const Holding *portfolio_find_holding(
    const Portfolio *portfolio,
    const char *ticker
)
{
    // validate pointers before accessing their contents.
    if (portfolio == NULL || ticker == NULL)
    {
        return NULL;
    }

    if (!portfolio->is_created)
    {
        return NULL;
    }

    // Normalise the search text using the sale rules as additions.
    char normalised[TICKER_CAPACITY];

    if (!normalise_ticker(ticker, normalised))
    {
        return NULL;
    }

    // Search only the active portion of the holdings array.
    for (size_t i = 0; i < portfolio->holding_count; i++)
    {
        if (strcmp(portfolio->holdings[i].asset.ticker,
                   normalised) == 0)
        {
            // Return the address of the existing holding, not a copy.
            return &portfolio->holdings[i];
        }
    }

    return NULL;
}

PortfolioResult portfolio_update_holding(
    Portfolio *portfolio,
    const char *ticker,
    int quantity,
    int64_t average_purchase_price_cents,
    int64_t current_price_cents
)
{
    // Validate pointes before accessing either objects.
    if (portfolio == NULL || ticker == NULL)
    {
        return PORTFOLIO_INVALID_ARGUMENT;
    }

    if (!portfolio->is_created)
    {
        return PORTFOLIO_NOT_CREATED;
    }

    char normalised[TICKER_CAPACITY];

    if (!normalise_ticker(ticker, normalised))
    {
        return PORTFOLIO_INVALID_TICKER;
    }

    // Validate all replacement values before modifying stored data.
    if (quantity <= 0)
    {
        return PORTFOLIO_INVALID_QUANTITY;
    }

    if (average_purchase_price_cents <= 0 || current_price_cents < 0)
    {
        return PORTFOLIO_INVALID_PRICE;
    }

    for (size_t i = 0; i < portfolio->holding_count; i++)
    {
        Holding *holding = &portfolio->holdings[i];

        if (strcmp(holding->asset.ticker, normalised) == 0)
        {
            // Identify and holding count remain unchanged.
            holding->quantity = quantity;
            holding->average_purchase_price_cents = average_purchase_price_cents;
            holding->current_price_cents = current_price_cents;

            return PORTFOLIO_OK;
        }
    }

    return PORTFOLIO_NOT_FOUND;
}

PortfolioResult portfolio_remove_holding(
    Portfolio *portfolio,
    const char *ticker
)
{
    if (portfolio == NULL || ticker == NULL)
    {
        return PORTFOLIO_INVALID_ARGUMENT;
    }

    if (!portfolio->is_created)
    {
        return PORTFOLIO_NOT_CREATED;
    }

    // Match the same ticker format and case rules as other operations.
    char normalised[TICKER_CAPACITY];

    if (!normalise_ticker(ticker, normalised))
    {
        return PORTFOLIO_INVALID_TICKER;
    }

    for (size_t i = 0; i < portfolio->holding_count; i++)
    {
        if (strcmp(portfolio->holdings[i].asset.ticker, normalised) == 0)
        {
            // Shift later holdings left, preserving their order.
            for (size_t j = i; j + 1 < portfolio->holding_count; j++)
            {
                portfolio->holdings[j] = portfolio->holdings[j + 1];
            }

            // A match guarantees the count is at least one.
            portfolio->holding_count--;

            // Clear the slot that is no longer part of the portfolio.
            portfolio->holdings[portfolio->holding_count] = (Holding){0};

            return PORTFOLIO_OK;
        }
    }

    return PORTFOLIO_NOT_FOUND;
}