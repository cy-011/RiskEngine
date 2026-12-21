#include <inttypes.h>
#include <stdio.h>
#include <string.h>

#include "persistence.h"

static bool write_csv_text(FILE *file, const char *text)
{
    if (fputc('"', file) == EOF)
    {
        return false;
    }

    for (size_t i = 0; text[i] != '\0'; i++)
    {
        // CSV represents a quotation mark inside text as two quotes.
        if (text[i] == '"')
        {
            if (fputc('"', file) == EOF)
            {
                return false;
            }
        }

        if (fputc((unsigned char)text[i], file) == EOF)
        {
            return false;
        }
    }

    return fputc('"', file) != EOF;
}

static const char *csv_category_name(AssetCategory category)
{
    switch (category)
    {
        case ASSET_EQUITY:
            return "EQUITY";

        case ASSET_ETF:
            return "ETF";

        case ASSET_OTHER:
            return "OTHER";

        default:
            return NULL;
    }
}

static bool portfolio_is_savable(const Portfolio *portfolio)
{
    if (portfolio->base_currency != CURRENCY_USD ||
        portfolio->holding_count > PORTFOLIO_MAX_HOLDINGS)
    {
        return false;
    }

    // confirm termination before passing fixed-size-text to string functions.
    if (memchr(portfolio->name, '\0', sizeof(portfolio->name)) == NULL)
    {
        return false;
    }

    // Reuse existing portfolio rules than duplicate validation.
    Portfolio checked;
    portfolio_init(&checked);

    if (portfolio_create(&checked, portfolio->name) != PORTFOLIO_OK)
    {
        return false;
    }

    // Stored names should already follow the trimming convention.
    if (strcmp(checked.name, portfolio->name) != 0)
    {
        return false;
    }

    for (size_t i = 0; i < portfolio->holding_count; i++)
    {
        const Holding *holding = &portfolio->holdings[i];

        if (memchr(holding->asset.ticker, '\0',
                   sizeof(holding->asset.ticker)) == NULL ||
            memchr(holding->asset.name, '\0',
                   sizeof(holding->asset.name)) == NULL)
        {
            return false;
        }

        // Checks field, duplicate tickers and capacity.
        if (portfolio_add_holding(&checked, holding) != PORTFOLIO_OK)
        {
            return false;
        }

        const Holding *validated = &checked.holdings[i];

        // Reject stored text that does not follow our standard format.
        if (strcmp(validated->asset.ticker, holding->asset.ticker) != 0 ||
            strcmp(validated->asset.name, holding->asset.name) != 0)
        {
            return false;
        }
    }

    return true;
}

static bool write_portfolio_csv(FILE *file, const Portfolio *portfolio)
{
    if (fprintf(file, "RiskEngine,1\nportfolio,") <0 ||
        !write_csv_text(file, portfolio->name) ||
        fprintf(file, ",USD\n") < 0)
    {
        return false;
    }

    if (fprintf(file, "ticker,name,category,quantity,"
                      "average_purchase_price_cents,current_price_cents\n"
        ) < 0)
    {
        return false;
    }

    for (size_t i = 0; i <portfolio->holding_count; i++)
    {
        const Holding *holding = &portfolio->holdings[i];
        const char *category = csv_category_name(holding->asset.category);

        if (category == NULL)
        {
            return false;
        }

        // Quote text fields so commas and quotation marks are preserve.
        if (!write_csv_text(file, holding->asset.ticker) ||
            fputc(',', file) == EOF ||
            !write_csv_text(file, holding->asset.name))
        {
            return false;
        }

        if (fprintf(file, ",%s,%d,%" PRId64 ",%" PRId64 "\n",
                           category,
                           holding->quantity,
                           holding->average_purchase_price_cents,
                           holding->current_price_cents
            ) < 0)
        {
            return false;
        }
    }

    return true;
}

PersistenceResult portfolio_save_csv(
    const Portfolio *portfolio,
    const char *path
)
{
    if (portfolio == NULL || path == NULL || path[0] == '\0')
    {
        return PERSISTENCE_INVALID_ARGUMENT;
    }

    if (!portfolio->is_created)
    {
        return PERSISTENCE_NOT_CREATED;
    }

    // Reject invalid data before creating a destination file.
    if (!portfolio_is_savable(portfolio))
    {
        return PERSISTENCE_INVALID_DATA;
    }

    // "wx" creates a new file without overwriting an existing one.
    FILE *file = fopen(path, "wx");

    if (file == NULL)
    {
        return PERSISTENCE_OPEN_ERROR;
    }

    bool written = write_portfolio_csv(file, portfolio);

    // Always close the stream, even when writing failed.
    int close_result = fclose(file);

    if (!written || close_result == EOF)
    {
        // Attempt to remove the incomplete file created by this call.
        remove(path);
        return PERSISTENCE_WRITE_ERROR;
    }

    return PERSISTENCE_OK;
}