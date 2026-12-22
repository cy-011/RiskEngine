#include <inttypes.h>
#include <stdio.h>
#include <string.h>
#include <limits.h>

#include "persistence.h"

#define CSV_MAX_FIELDS 6
#define CSV_FIELD_CAPACITY 128

typedef struct {
    char fields[CSV_MAX_FIELDS][CSV_FIELD_CAPACITY];
    size_t field_count;
} CsvRecord;

typedef enum{
    CSV_RECORD_OK,
    CSV_RECORD_END,
    CSV_RECORD_INVALID,
    CSV_RECORD_READ_ERROR
} CsvRecordResult;

typedef enum{
    CSV_FIELD_START,
    CSV_UNQUOTED_FIELD,
    CSV_QUOTED_FIELD,
    CSV_AFTER_QUOTE
} CsvParseState;

// Append one decoded character while reserving room for '\0'.
static bool csv_append_character(
    CsvRecord *record,
    size_t field_index,
    size_t *length,
    int ch
)
{
    // Embedded null bytes are outside the supported text format.
    if (ch == '\0' ||
        field_index >= CSV_MAX_FIELDS ||
        *length >= CSV_FIELD_CAPACITY - 1)
    {
        return false;
    }

    record->fields[field_index][*length] = (char)ch;
    (*length)++;

    record->fields[field_index][*length] = '\0';

    return true;
}

// Read one CSV record, decoding quoted fields and escaped quotes.
static CsvRecordResult read_csv_record(FILE *file, CsvRecord *record)
{
    *record = (CsvRecord){0};

    CsvParseState state = CSV_FIELD_START;
    size_t field_index = 0;
    size_t length = 0;
    bool started = false;

    while (true)
    {
        int ch = fgetc(file);

        if (ch == EOF)
        {
            if (ferror(file))
            {
                return CSV_RECORD_READ_ERROR;
            }

            // EOF before any characters means there is not next record.
            if (!started)
            {
                return CSV_RECORD_END;
            }

            // EOF cannot close an unfinished quoted field.
            if (state == CSV_QUOTED_FIELD)
            {
                return CSV_RECORD_INVALID;
            }

            // Accept a complete final record without a newline.
            record->field_count = field_index + 1;
            return CSV_RECORD_OK;
        }

        started = true;

        // Inside quotes, commas and line breaks are ordinary text.
        if (state == CSV_QUOTED_FIELD)
        {
            if (ch == '"')
            {
                state = CSV_AFTER_QUOTE;
            }
            else if (!csv_append_character(record, field_index, &length, ch))
            {
                return CSV_RECORD_INVALID;
            }

            continue;
        }

        // Two consecutive quotes inside a quoted field represent one quote.
        if (state == CSV_AFTER_QUOTE && ch == '"')
        {
            if (!csv_append_character(record, field_index, &length, ch))
            {
                return CSV_RECORD_INVALID;
            }

            state = CSV_QUOTED_FIELD;
            continue;
        }

        // Outside quotes, support LF -> '\n' and CRLF -> '\r\n' record endings
        // A standalone CR -> '\r' is rejected.
        if (ch == '\r')
        {
            int next = fgetc(file);

            if (next == EOF && ferror(file))
            {
                return CSV_RECORD_READ_ERROR;
            }

            if (next != '\n')
            {
                return CSV_RECORD_INVALID;
            }

            ch = '\n';
        }

        // A comma finishes a field; a newline finishes the record.
        if (ch == ',' || ch == '\n')
        {
            if (ch == '\n')
            {
                record->field_count = field_index + 1;
                return CSV_RECORD_OK;
            }

            // Reject a seventh field before accessing its storafge.
            if (field_index + 1 >= CSV_MAX_FIELDS)
            {
                return CSV_RECORD_INVALID;
            }

            field_index++;
            length = 0;
            state = CSV_FIELD_START;
            continue;
        }

        // After a closing quote, only EOF is valid
        if (state == CSV_AFTER_QUOTE)
        {
            return CSV_RECORD_INVALID;
        }

        if (ch == '"')
        {
            // Quote may open a field only at its beginning.
            if (state != CSV_FIELD_START)
            {
                return CSV_RECORD_INVALID;
            }

            state = CSV_QUOTED_FIELD;
            continue;
        }

        if (!csv_append_character(record, field_index, &length, ch))
        {
            return CSV_RECORD_INVALID;
        }

        state = CSV_UNQUOTED_FIELD;
    }
}

// Parse decimal digits into a non-negative int64_t.
// Preserve the output if parsing fail.
static bool parse_csv_integer(const char *text, int64_t *value)
{
    if (text[0] == '\0')
    {
        return false;
    }

    int64_t parsed = 0;

    for (size_t i = 0; text[i] != '\0'; i++)
    {
        // Saved numeric fields contain digits only; no signs or spaces.
        if (text[i] < '0' || text[i] > '9')
        {
            return false;
        }

        int digit = text[i] - '0';

        // Check before appending the next digit to avoid overflow.
        if (parsed > (INT64_MAX - digit) / 10)
        {
            return false;
        }

        parsed = parsed * 10 + digit;
    }

    *value = parsed;
    return true;
}

// Convert the file's readable category name into its internal enum.
static bool parse_csv_category(
    const char *text,
    AssetCategory *category
)
{
    if (strcmp(text, "EQUITY") == 0)
    {
        *category = ASSET_EQUITY;
    }
    else if (strcmp(text, "ETF") == 0)
    {
        *category = ASSET_ETF;
    }
    else if (strcmp(text, "OTHER") == 0)
    {
        *category = ASSET_OTHER;
    }
    else
    {
        return false;
    }

    return true;
}

static PersistenceResult add_csv_holding(
    Portfolio *portfolio,
    const CsvRecord *record
)
{
    // index[0] = ticker, index[1] = asset name, index[2] = category
    // index[3] = quantity, index[4] = purchase price, index[5] = current price

    if (record->field_count != 6)
    {
        return PERSISTENCE_FORMAT_ERROR;
    }

    Holding holding = {0};

    size_t ticker_length = strlen(record->fields[0]);
    size_t name_length = strlen(record->fields[1]);

    if (ticker_length >= sizeof(holding.asset.ticker) ||
        name_length >= sizeof(holding.asset.name))
    {
        return PERSISTENCE_INVALID_DATA;
    }

    memcpy(holding.asset.ticker, record->fields[0], ticker_length + 1);
    memcpy(holding.asset.name, record->fields[1], name_length + 1);

    if (!parse_csv_category(record->fields[2], &holding.asset.category))
    {
        return PERSISTENCE_INVALID_DATA;
    }

    int64_t quantity;

    // Parse widely, then check the range before converting to int.
    if (!parse_csv_integer(record->fields[3], &quantity) ||
        quantity > INT_MAX)
    {
        return PERSISTENCE_INVALID_DATA;
    }

    holding.quantity = (int)quantity;
    if (!parse_csv_integer(record->fields[4], &holding.average_purchase_price_cents) ||
        !parse_csv_integer(record->fields[5], &holding.current_price_cents))
    {
        return PERSISTENCE_INVALID_DATA;
    }

    // Reuse field validation, normalisation, duplicate and capacity checks.
    PortfolioResult added = portfolio_add_holding(portfolio, &holding);

    if (added != PORTFOLIO_OK)
    {
        return PERSISTENCE_INVALID_DATA;
    }

    return PERSISTENCE_OK;
}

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

// Required records cannot be missing or malformed.
static PersistenceResult read_required_csv_record(
    FILE *file,
    CsvRecord *record
)
{
    CsvRecordResult result = read_csv_record(file, record);

    if (result == CSV_RECORD_READ_ERROR)
    {
        return PERSISTENCE_READ_ERROR;
    }

    if (result != CSV_RECORD_OK)
    {
        return PERSISTENCE_FORMAT_ERROR;
    }

    return PERSISTENCE_OK;
}

// Decode the file into a temp initialised portfolio.
static PersistenceResult read_portfolio_csv(
    FILE *file,
    Portfolio *loaded
)
{
    CsvRecord record;
    PersistenceResult result = read_required_csv_record(file, &record);

    if (result != PERSISTENCE_OK)
    {
        return result;
    }

    // Accept only the format version currently implemted.
    if (record.field_count != 2 ||
        strcmp(record.fields[0], "RiskEngine") != 0 ||
        strcmp(record.fields[1], "1") != 0)
    {
        return PERSISTENCE_FORMAT_ERROR;
    }

    result = read_required_csv_record(file, &record);

    if (result != PERSISTENCE_OK)
    {
        return result;
    }

    // Portfolio metadata contains record type, name and currency
    if (record.field_count != 3 ||
        strcmp(record.fields[0], "portfolio") != 0 ||
        strcmp(record.fields[2], "USD") != 0)
    {
        return PERSISTENCE_FORMAT_ERROR;
    }

    if (portfolio_create(loaded, record.fields[1]) != PORTFOLIO_OK)
    {
        return PERSISTENCE_INVALID_DATA;
    }

    result = read_required_csv_record(file, &record);

    if (result != PERSISTENCE_OK)
    {
        return result;
    }

    const char *expected_headers[] = {
        "ticker",
        "name",
        "category",
        "quantity",
        "average_purchase_price_cents",
        "current_price_cents"
    };

    if (record.field_count != CSV_MAX_FIELDS)
    {
        return PERSISTENCE_FORMAT_ERROR;
    }

    // Require documented column names and order.
    for (size_t i = 0; i < CSV_MAX_FIELDS; i++)
    {
        if (strcmp(record.fields[i], expected_headers[i]) != 0)
        {
            return PERSISTENCE_FORMAT_ERROR;
        }
    }

    while (true)
    {
        CsvRecordResult record_result = read_csv_record(file, &record);

        if (record_result == CSV_RECORD_END)
        {
            return PERSISTENCE_OK;
        }

        if (record_result == CSV_RECORD_READ_ERROR)
        {
            return PERSISTENCE_READ_ERROR;
        }

        if (record_result != CSV_RECORD_OK)
        {
            return PERSISTENCE_FORMAT_ERROR;
        }

        result = add_csv_holding(loaded, &record);
        if (result != PERSISTENCE_OK)
        {
            return result;
        }
    }
}

PersistenceResult portfolio_load_csv(
    Portfolio *portfolio,
    const char *path
)
{
    if (portfolio == NULL || path == NULL || path[0] == '\0')
    {
        return PERSISTENCE_INVALID_ARGUMENT;
    }

    FILE *file = fopen(path, "r");

    if (file == NULL)
    {
        return PERSISTENCE_OPEN_ERROR;
    }

    Portfolio loaded;
    portfolio_init(&loaded);

    PersistenceResult result = read_portfolio_csv(file, &loaded);

    int close_result = fclose(file);

    if (result != PERSISTENCE_OK)
    {
        return result;
    }

    if (close_result == EOF)
    {
        return PERSISTENCE_READ_ERROR;
    }

    *portfolio = loaded;

    return PERSISTENCE_OK;
}