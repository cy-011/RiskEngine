# RiskEngine - Algorithm

This document descriobes implemented program logic.
New algorithm will be added as features are developed.

## 1. Application Startup

### Objective

Display the applciation name and current development phase.

### Input

None.

### Output

RiskEngine - Portfolio Risk Analysis and Management
Phase 1: Core Portfolio Management

### Algorithm

1. Start execution in main.
2. Print the application name.
3. Print the current development phase.
4. Return 0 to indicate successful completion.

### Edge cases

No user input or portfolio data is processed at this stage.

### Complexity

Time: 0(1).
Space: 0(1).

## 2. Integer input validation

### Objective

Read one integer safely, rejecting invalid input without changing
the caller's stored value.

### Input

- An optional prompt
- A pointer to a valid int variable
- One line from standard input

### Output

- INPUT_OK: a valid integer was stored.
- INPUT_INVALID: the input was rejected.
- INPUT_END: no line could be read.

### Algorithm

1. Display and flush the prompt if supplied.
2. Read input into a fixed-size buffer using fgets.
3. Return INPUT_END if fgets returns NULL.
4. If no newline is present and EOF has not been detected,
   discard the rest of the line and return INPUT_INVALID.
5. Reset errno and convert the text using strtol in base 10.
6. Reject input if no digits were converted.
7. Reject conversion overflow or a value outside the int range.
8. Skip whitespace after the converted number.
9. Reject any remaining non-whitespace characters.
10. Store the validated value and return INPUT_OK.

### Edge cases

- Empty and whitespace-only input
- Non-numeric input and trailing characters
- Positive and negative integer boundaries
- Values outside the int and long ranges
- Oversized lines
- End-of-file without a final newline
- Recovery after rejected input

### Assumptions and limitations

- The output pointer must refer to a valid int variable.
- The buffer holds 127 characters plus the string terminator.
- A line that fills the buffer without a newline is rejected
  unless EOF has already been detected.
- INPUT_END currently covers both EOF and stream read errors.
- Embedded null bytes are outside the supported text-input format.

### Complexity

Time: O(n), where n is the number of characters read or discarded.

Extra space: O(1), because the buffer has a fixed size.

### Validation

Automated tests verify valid input, rejected input, numeric boundaries,
oversized-line recovery and EOF. Manual tests verify menu integration.

## 3. Main menu

### Objective

Repeat the menu until the user selects Exit or input ends.

### Algorithm

1. Initialise the portfolio before entering the menu loop.
2. Display the eight menu options.
3. Read the menu choice using read_int.
4. Exit cleanly if menu input ends.
5. Display an error and repeat if menu input is invalid.
6. Choice 1 calls cli_create_portfolio.
7. Choice 2 calls cli_add_holding.
8. Choice 3 calls cli_display_holdings.
9. Choice 4 calls cli_find_holding.
10. Choice 5 calls cli_update_holding.
11. Choice 6 calls cli_remove_holding.
12. Choice 7 calls cli_display_valuation.
13. Choice 8 calls cli_save_portfolio.
14. Choice 9 calls cli_load_portfolio.
15. Choice 10 exits.
16. Unsupported choices display an error.
17. If a CLI action returns INPUT_END, exit cleanly.
18. Otherwise, display the menu again.

## 4. Decimal input validation
  
### Objective

 Read a finite double without changing the caller's value on failure.

 ### Input

 An optional prompt, a valid double pointer and standard input.

 ### Output

 INPUT_OK, INPUT_INVALID, INPUT_END.

 ### Algorithm

1. Display and flush the optional prompt.
2. Read a line into a fixed-size buffer.
3. Return INPUT_END if no line can be read.
4. Reject oversized input and discard the remaining line.
5. Reset errno and convert using strtod.
6. Reject missing numbers, ERANGE, NaN and infinity.
7. Skip trailing whitespace.
8. Reject remaining non-whitespace characters.
9. Store the result and return INPUT_OK.

### Assumptions and limitations

- The output pointer must refer to a valid double.
- Conversion follows strtod syntax, including scientific and
  hexadecimal floating-point notation.
- Negative values and zero are permitted; price rules are separate.
- Floating-point values have limited precision.
- The buffer and EOF handling follow the integer reader.
- INPUT_END covers both EOF and read errors.
- Embedded null bytes are outside the supported text-input format.

### Complexity

Time: O(n), including characters discarded from oversized input.
Extra space: O(1), using a fixed-size buffer.

### Validation

Automated tests cover decimals, negative values, whitespace,
scientific notation, invalid text, trailing characters, empty input,
NaN, infinity, overflow, underflow, oversized-line recovery, EOF
and preservation of the previous value on failure.

## 5. String input validation

### Objective

Read non-empty text, trim surrounding whitespace and preserve the
destination on failure.

### Input

An optional prompt, a destination array and its capacity in bytes.

### Output

INPUT_OK, INPUT_INVALID or INPUT_END.

### Algorithm

1. Reject a null destination or capacity below two bytes.
2. Display and flush the optional prompt.
3. Read a line into a fixed-size buffer.
4. Return INPUT_END if no line can be read.
5. Reject oversized input and discard the remaining line.
6. Advance the start pointer past leading whitespace.
7. Move the end pointer backwards past trailing whitespace.
8. Calculate the trimmed length.
9. Reject empty text or insufficient destination capacity.
10. Copy the text, append a null terminator and return INPUT_OK.

### Assumptions and limitations

- Capacity must accurately describe the destination array.
- Capacity and length are measured in bytes.
- Internal whitespace is preserved.
- The input buffer holds 127 bytes plus a null terminator.
- Full-buffer lines without a newline are rejected unless EOF
  has already been detected.
- INPUT_END covers both EOF and read errors.
- Embedded null bytes are outside the supported text-input format.
- Ticker-specific validation is handled separately.

### Complexity

Time: O(n), including reading and discarding input.
Extra space: O(1), using a fixed-size buffer.

### Validation

Automated tests cover trimming, empty input, invalid destinations,
capacity boundaries, oversized-line recovery, final input without
a newline, EOF and preservation of the previous value on failure.

## 6. Portfolio data model

- Asset contains a ticker, display name and category.
- Holding embeds an Asset, whole-share quantity, average purchase
  price in cents and current price in cents.
- Portfolio contains a name, base currency, fixed holding array,
  active holding count and creation flag.

### Design conventions

- Tickers will be normalised to uppercase and unique per portfolio.
- Ticker capacity: 15 bytes plus the null terminator.
- Asset and portfolio name capacity: 63 bytes plus the terminator.
- Portfolio capacity: 100 holdings.
- Active holdings occupy indices zero through holding_count minus one.
- Phase 1 uses USD and whole-share, long-only positions.
- Prices use int64_t cents.
- Holding-management functions will enforce quantity and price rules.
- Arithmetic overflow checks will be added with valuation.
- Average purchase prices are initially limited to whole cents.

## 7. Portfolio initialisation

### Objective

Reset a valid Portfolio object to an empty, uncreated state.

### Input

A pointer to a valid Portfolio object.

### Output

An empty name, zero holdings, USD base currency and is_created false.

### Algorithm

1. Assign a zero-initialised Portfolio value to the object.
2. Explicitly set the base currency to USD.
3. Explicitly mark the portfolio as uncreated.

### Assumptions and limitations

- The pointer must refer to a valid Portfolio.
- Initialisation clears any previously stored data.
- An uncreated portfolio differs from a created portfolio with
  no holdings.

### Complexity

Time: O(H), where H is the allocated holding capacity.
With the fixed capacity of 100, this is constant relative to the
number of active holdings.

The initialisation expression uses a fixed-size temporary value;
no dynamic allocation is required.

### Validation

Automated tests verify initial state and resetting a portfolio
that previously contained a name and holding.

## 8. Portfolio creation

### Objective

Create one named portfolio without replacing an existing portfolio.

### Input

A pointer to an initialised Portfolio and a null-terminated name.

### Output

PORTFOLIO_OK, PORTFOLIO_INVALID_NAME,
PORTFOLIO_ALREADY_CREATED or PORTFOLIO_INVALID_ARGUMENT.

### Algorithm

1. Reject null arguments.
2. Reject creation if the portfolio already exists.
3. Locate the name boundaries after excluding surrounding whitespace.
4. Reject empty text or a name exceeding the destination capacity.
5. Copy the trimmed name and append its null terminator.
6. Mark the portfolio as created.
7. Return PORTFOLIO_OK.

### Assumptions and limitations

- The portfolio must be initialised before creation.
- The name must be a valid null-terminated string.
- Names support up to 63 bytes plus the terminator.
- Internal whitespace is preserved.
- Failure leaves the portfolio unchanged.
- Holdings remain empty and the base currency remains USD.
- Data is not yet persisted between application runs.

### Complexity

Time: O(n), where n is the supplied name length.
Extra space: O(1).

### Validation

Automated tests verify invalid arguments, invalid names, trimming,
name-length boundaries, creation and prevention of replacement.
Manual tests verify menu integration and EOF at the name prompt.

## 9. Holding addition

### Objective

Add a validated holding without replacing an existing holding or
changing the portfolio on failure.

### Input

A valid, initialised Portfolio pointer and a Holding pointer.
Prices are supplied as integer cents.

### Output

PORTFOLIO_OK or a specific validation failure status.

### Algorithm

1. Reject null arguments.
2. Reject an uncreated portfolio.
3. Reject additions at full capacity.
4. Validate the ticker within its fixed array and uppercase it.
5. Validate the asset name within its fixed array.
6. Identify the asset name without surrounding whitespace.
7. Validate the category, quantity and prices.
8. Search active holdings for a duplicate normalised ticker.
9. Prepare a local copy with the normalised ticker and trimmed name.
10. Store it in the next available slot and increment holding_count.

### Validation rules

- Tickers start with an ASCII letter.
- Remaining ticker characters may be ASCII letters, digits,
  periods or hyphens.
- Tickers must fit within 15 bytes plus the null terminator.
- Asset names must be terminated within their array and contain
  non-whitespace text.
- Categories must be equity, ETF or other.
- Quantities and average purchase prices must be positive.
- Current prices may be zero but cannot be negative.
- Duplicate tickers are rejected regardless of input letter case.

### Assumptions and limitations

- The portfolio must have been initialised.
- Existing holdings must maintain the data model's invariants.
- The caller's Holding is not modified.
- Full capacity is checked before individual holding fields.
- Ticker conventions are project-specific and omit exchange identity.
- Prices are already integer cents; text conversion is separate.
- Valuation overflow checks belong to later calculation functions.

### Complexity

Time: O(h), where h is the number of active holdings.
Ticker and name scans have fixed maximum lengths.

Extra space: O(1), using fixed-size local storage.

### Validation

Automated tests cover addition, normalisation, trimming, duplicates,
invalid fields, uncreated portfolios, capacity limits and recovery
after rejected additions.

## 10. Monetary input

### Objective

Read a non-negative monetary amount directly into int64_t cents.

### Input

An optional prompt, a valid output pointer and a line of text.

### Output

INPUT_OK, INPUT_INVALID or INPUT_END.

### Algorithm

1. Reject a null output pointer.
2. Read and trim text using read_string.
3. Require at least one whole-dollar digit.
4. Accumulate dollar digits, checking overflow before each operation.
5. If a decimal point exists, require one or two fractional digits.
6. Convert fractional digits into cents.
7. Reject remaining characters.
8. Check that dollars multiplied by 100 plus cents fits int64_t.
9. Store the result only after all checks succeed.

### Assumptions and limitations

- Accepts whole dollars or one or two fractional digits.
- Rejects signs, currency symbols, commas and scientific notation.
- Requires a digit before the decimal point.
- Surrounding whitespace is permitted.
- Zero is valid input; purchase-price rules are enforced separately.
- Inherits the string reader's line-length and EOF behaviour.
- Failure preserves the caller's previous value.

### Complexity

Time: O(n), including reading or discarding input.
Extra space: O(1).

### Validation

Automated tests cover valid forms, zero, whitespace, INT64_MAX cents,
overflow, invalid formats, oversized-line recovery and EOF.

## 11. CLI holding entry

### Objective

Collect a holding and attempt addition without storing partial input.

### Algorithm

1. Reject an unavailable, uncreated or full portfolio before prompting.
2. Collect ticker, name, category, quantity and prices into a local Holding.
3. Cancel entry on invalid input and propagate EOF to main.
4. Call portfolio_add_holding after input collection succeeds.
5. Display the operation result.
6. Return control to the menu.

### Responsibilities

- main.c controls the menu and application exit.
- cli.c handles prompts and result messages.
- input.c parses reusable input types.
- portfolio.c validates and modifies portfolio data.

### Assumptions and limitations

- Duplicate checking currently occurs after all fields are entered.
- Invalid input cancels the current addition.
- INPUT_OK means interaction completed, not necessarily that addition
  succeeded; PortfolioResult determines the operation outcome.

### Validation

Manual checks cover successful addition, duplicates, invalid money,
zero quantity, retry after rejection, zero current price and EOF.

## 12. Holding lookup

### Objective

Find a stored holding using a case-insensitive ticker.

### Input

A valid portfolio pointer and a ticker string.

### Output

A const pointer to the matching holding, or NULL.

### Algorithm

1. Reject null arguments or an uncreated portfolio.
2. Validate and normalise the ticker using normalise_ticker.
3. Compare the normalised ticker against each active holding.
4. Return the matching holding's address.
5. Return NULL if no match exists.

### Assumptions and limitations

- NULL represents invalid input, unavailable state or no match.
- The returned pointer refers to portfolio-owned storage.
- The caller must not free the returned pointer.
- Removal or rearrangement may change which holding occupies a slot.
- Lookup does not modify portfolio or query data.

### Complexity

Time: O(h), where h is the active holding count.
Extra space: O(1).

### Validation

Automated tests cover matching, case normalisation, missing tickers,
invalid input, empty and uncreated portfolios, returned addresses
and preservation of existing data.

## 13. Holding display and CLI search

### Objective

Display stored holding fields and allow interactive ticker lookup.

### Algorithm

1. Reject unavailable or uncreated portfolios.
2. Report an empty portfolio without requesting a search ticker.
3. For full display, visit each active holding.
4. For search, read a ticker and propagate EOF to main.
5. Call portfolio_find_holding and report an unsuccessful lookup.
6. Display matching data using the shared display_holding helper.

### Display fields

Ticker, asset name, category, quantity, average purchase price
and current price.

### Monetary formatting

Whole dollars = price_cents / 100.
Remaining cents = price_cents % 100.

Print cents with two digits using PRId64-compatible formatting.

Stored-price displays and valuation reports use the shared print_money
helper so currency, signs and cents follow one formatting convention.

### Assumptions and limitations

- Stored prices are non-negative integer cents.
- Display does not calculate valuation or profit and loss.
- Invalid ticker format and missing holdings share a lookup message.
- These operations do not modify portfolio data.

### Complexity

Full display: O(h).
Interactive lookup: O(h), plus input processing.
Extra space: O(1).

### Validation

Manual checks cover uncreated and empty portfolios, populated display,
two-decimal price formatting, mixed-case lookup, invalid and missing
tickers, empty input and EOF.

## 14. Holding updates

### Objective

Replace a holding's quantity and per-share prices without changing
its asset identity or partially applying an invalid update.

### Input

An initialised portfolio, a ticker, a replacement quantity,
average purchase price in cents and current price in cents.

### Output

PORTFOLIO_OK or a specific validation or lookup failure status.

### Algorithm

1. Reject null arguments.
2. Reject an uncreated portfolio.
3. Validate and normalise the ticker.
4. Require a positive quantity and average purchase price.
5. Require a non-negative current price.
6. Search active holdings for the normalised ticker.
7. If found, replace all three numeric fields and return PORTFOLIO_OK.
8. Otherwise, return PORTFOLIO_NOT_FOUND.

### CLI workflow

1. Check that a portfolio exists and contains holdings.
2. Read the ticker and locate the holding.
3. Display its existing values.
4. Collect replacement values into local variables.
5. Cancel on invalid input or propagate EOF without modifying data.
6. Call portfolio_update_holding and display the result.

### Assumptions and limitations

- Updates are manual snapshot corrections, not transactions.
- Ticker, name, category and holding count remain unchanged.
- Other holdings and portfolio metadata remain unchanged.
- Numeric validation occurs before lookup in the update function.
- Failure leaves stored data unchanged.
- Zero quantity is rejected; removal is a separate operation.

### Complexity

Time: O(h), where h is the active holding count.
Extra space: O(1).

### Validation

Automated tests cover invalid arguments, uncreated and empty portfolios,
missing and invalid tickers, invalid numeric values, mixed-case matching,
successful updates and preservation of existing data.

Manual CLI checks cover successful updates, rejected updates, unchanged
values after failure, missing holdings and EOF at the quantity prompt.

## 15. Holding removal

### Objective

Remove a holding while preserving the order and data of remaining
holdings.

### Input

An initialised portfolio and a ticker string.

### Output

PORTFOLIO_OK or a validation or lookup failure status.

### Algorithm

1. Reject null arguments.
2. Reject an uncreated portfolio.
3. Validate and normalise the ticker.
4. Search active holdings for a match.
5. If found, shift subsequent holdings one position left.
6. Decrease holding_count.
7. Clear the newly unused final slot.
8. Return PORTFOLIO_OK.
9. Return PORTFOLIO_NOT_FOUND if no match exists.

### CLI workflow

1. Check that the portfolio exists and contains holdings.
2. Read the ticker and locate the holding.
3. Display the holding.
4. Request integer confirmation.
5. Propagate EOF or reject invalid input without removal.
6. Cancel unless confirmation equals 1.
7. Call portfolio_remove_holding and display the result.

### Assumptions and limitations

- Removal changes the portfolio snapshot; it is not a sale.
- No realised profit is calculated.
- Failure leaves the portfolio unchanged.
- Removing the final holding preserves the created portfolio.
- Compaction may change which holding occupies an array slot.
- Callers must look up holdings again after removal rather than rely
  on previously returned pointers identifying the same holding.

### Complexity

Time: O(h), covering search and shifting.
Extra space: O(1).

### Validation

Automated tests cover invalid arguments, uncreated and empty portfolios,
missing and invalid tickers, mixed-case matching, middle, first, last
and only-holding removal, cleared storage and reuse after removal.

Manual checks cover confirmation, cancellation, invalid confirmation,
missing tickers, empty state, re-adding a holding and EOF.

## 16. Holding valuation

### Objective

Calculate market value, cost basis and unrealised profit/loss in cents.

### Input

A Holding pointer and a HoldingValuation output pointer.

### Output

VALUATION_OK, VALUATION_INVALID_ARGUMENT,
VALUATION_INVALID_HOLDING or VALUATION_OVERFLOW.

### Formulas

Market value = quantity × current price.

Cost basis = quantity × average purchase price.

Unrealised P&L = market value − cost basis.

### Algorithm

1. Reject null pointers.
2. Require positive quantity and average purchase price.
3. Require a non-negative current price.
4. Check each price against INT64_MAX divided by quantity.
5. Reject overflow before performing multiplication.
6. Calculate market value and cost basis locally.
7. Subtract cost basis from market value.
8. Copy the results to the output only after all checks succeed.

### Assumptions and limitations

- Prices are integer cents per share.
- Quantity represents whole shares.
- Both calculated totals must fit within int64_t.
- Their difference fits because both totals are non-negative
  and no greater than INT64_MAX.
- Asset identity is not needed for these arithmetic calculations.
- Failure preserves the output; the holding is never modified.
- Fees, taxes, dividends and currency conversion are excluded.
- These are holdings-based unrealised values, not historical returns.

### Complexity

Time: O(1).
Extra space: O(1).

### Validation

Automated tests cover gains, losses, unchanged prices, zero current
value, invalid arguments and numeric inputs, exact multiplication
boundaries, overflow and preservation of output on failure.

## 17. Portfolio valuation totals

### Objective

Calculate total market value, cost basis and unrealised profit/loss.

### Input

A Portfolio pointer and a PortfolioValuation output pointer.

### Output

VALUATION_OK or a validation, state or overflow failure status.

### Formulas

Total market value = sum of holding market values.

Total cost basis = sum of holding cost bases.

Total unrealised P&L = total market value − total cost basis.

### Algorithm

1. Reject null pointers.
2. Reject an uncreated portfolio.
3. Reject a holding count exceeding portfolio capacity.
4. Initialise local totals to zero.
5. Calculate each active holding using holding_calculate_valuation.
6. Propagate any holding calculation failure.
7. Check available int64_t capacity before adding each value.
8. Accumulate market value and cost basis.
9. Calculate total unrealised P&L from the completed totals.
10. Copy the results to the caller only after every check succeeds.

### Assumptions and limitations

- A created, empty portfolio produces zero totals.
- Both accumulated totals must fit within int64_t.
- Their difference fits because both totals are non-negative
  and no greater than INT64_MAX.
- Failure preserves the output object.
- Portfolio data is not modified.
- Fees, taxes, dividends and currency conversion are excluded.
- Percentage returns and allocation are separate calculations.

### Complexity

Time: O(h), where h is the active holding count.
Extra space: O(1).

### Validation

Automated tests cover empty portfolios, mixed gains and losses,
zero market value, unchanged-price totals, invalid arguments,
invalid counts, invalid holdings, multiplication overflow,
exact accumulation boundaries and accumulation overflow.

## 18. Unrealised percentage return

### Objective

Express unrealised profit or loss as a percentage of cost basis.

### Input

Unrealised P&L in cents, cost basis in cents and an output pointer.

### Output

VALUATION_OK, VALUATION_INVALID_ARGUMENT or
VALUATION_ZERO_DENOMINATOR.

### Formula

Return percentage = (unrealised P&L / cost basis) × 100.

### Algorithm

1. Reject a null output pointer or negative cost basis.
2. Return VALUATION_ZERO_DENOMINATOR for zero cost basis.
3. Reject losses greater than the full cost basis.
4. Convert operands to double before division.
5. Divide P&L by cost basis, then multiply by 100.
6. Store the percentage only after validation succeeds.

### Assumptions and limitations

- Inputs describe a long-only holdings snapshot.
- Losses cannot exceed 100%; gains may exceed 100%.
- The result is not annualised or time-series performance.
- Callers supply consistent P&L and cost-basis values.
- Results use approximate double arithmetic.
- Failure preserves the output.

### Complexity

Time: O(1).
Extra space: O(1).

### Validation

Tests cover gains, losses, zero return, total loss, gains above 100%,
fractional results, large inputs, invalid arguments, zero cost basis
and output preservation.

## 19. Holding allocation weight

### Objective

Calculate a holding's fraction of total portfolio market value.

### Input

Holding and portfolio market values in cents and an output pointer.

### Output

VALUATION_OK, VALUATION_INVALID_ARGUMENT or
VALUATION_ZERO_DENOMINATOR.

### Formulas

Weight = holding market value / portfolio market value.

Allocation percentage = weight × 100.

### Algorithm

1. Reject a null output pointer or negative market values.
2. Return VALUATION_ZERO_DENOMINATOR for zero portfolio value.
3. Reject a holding value greater than the portfolio value.
4. Convert operands to double before division.
5. Store the resulting weight.

### Assumptions and limitations

- Market values describe a long-only portfolio.
- Successful weights lie between zero and one.
- A zero-valued holding has zero weight in a positive-valued portfolio.
- Weights are undefined when the whole portfolio is worth zero.
- Callers supply consistent holding and portfolio values.
- Allocation measures value concentration, not risk contribution.
- Results use approximate double arithmetic.
- Failure preserves the output.

### Complexity

Time: O(1).
Extra space: O(1).

### Validation

Tests cover zero, partial and full allocation, fractional results,
large inputs, approximately unit-sum weights, invalid arguments,
zero total value and output preservation.

## 20. CLI valuation report

### Objective

Display holding valuations, percentage returns, allocation and
portfolio totals without modifying portfolio data.

### Algorithm

1. Reject an unavailable or uncreated portfolio.
2. Calculate and validate portfolio totals before printing the report.
3. Report overflow or invalid data if calculation fails.
4. Display the portfolio name and active holding count.
5. Display each holding's ticker, name, category, quantity, per-share
   prices, market value, cost basis and unrealised P&L.
6. Calculate and display each holding's return and allocation.
7. Display N/A with a reason when a ratio is undefined.
8. Display portfolio monetary totals and unrealised return.

### Monetary formatting

1. Record whether the integer-cent amount is negative.
2. Calculate its unsigned magnitude without directly negating INT64_MIN.
3. Divide by 100 for whole dollars and use remainder for cents.
4. Print the sign separately and cents with two digits.

### Assumptions and limitations

- Financial calculations remain in valuation.c.
- Display uses two decimal places; underlying ratios are not rounded
  before formatting.
- Displayed allocation percentages may not sum to exactly 100%
  because each is rounded independently.
- Empty portfolios have zero totals and undefined percentage return.
- Zero total market value makes allocation undefined.
- Reports do not modify stored data.

### Complexity

Time: O(h), where h is the active holding count.
Extra space: O(1).

### Validation

Manual checks cover complete report fields, mixed gains and losses,
portfolio totals, percentage returns, allocation, uncreated and empty
portfolios, zero market value, sub-dollar losses and overflow reporting.

tests/test_report.sh runs the application with known input and checks
complete output lines for holding details, monetary results, return,
allocation and the portfolio totals heading.

The Makefile builds the application before running the integration test.
Additional CLI scenarios remain planned for the testing milestone.

## 21. CSV saving

### Objective

Save portfolio source data without modifying the portfolio or
overwriting an existing file.

### Input

A Portfolio pointer and a destination path.

### Output

PERSISTENCE_OK or an argument, state, validation, open or write error.

### File format

1. Format identifier and version: RiskEngine,1.
2. Portfolio record containing the quoted name and USD currency.
3. Holding column headers.
4. One record per active holding.

Holdings store ticker, name, category, quantity, average purchase
price in cents and current price in cents.

Text fields are quoted. Embedded quotation marks are doubled.
Categories use EQUITY, ETF or OTHER. Derived valuations are not saved.

### Algorithm

1. Reject null arguments and an empty path.
2. Reject an uncreated portfolio.
3. Check currency, holding count and string termination.
4. Rebuild a temporary portfolio using existing validation functions.
5. Reject duplicates, invalid fields or non-canonical stored text.
6. Open the destination using wx to prevent overwriting.
7. Write format metadata, portfolio metadata and column headers.
8. Write each holding, escaping text fields.
9. Close the stream and check for buffered-write failures.
10. On write or close failure, attempt to remove the incomplete file.
11. Return the operation status.

### CLI workflow

1. Require a created portfolio.
2. Read and trim the destination path.
3. Propagate EOF or reject invalid input without saving.
4. Call portfolio_save_csv.
5. Display the result and return to the menu.

### Assumptions and limitations

- The parent directory must already exist.
- Existing files are never overwritten.
- Relative paths use the application's working directory.
- Empty portfolios can be saved.
- Saved prices are exact integer cents.
- Saving does not require successful valuation calculations.
- CLI path input uses the existing fixed-size string reader.
- Write-failure cleanup can fail and leave an incomplete file.
- Successful closing does not guarantee durability after power loss.
- Loading is not yet implemented.

### Complexity

Time: O(h²), because validation checks each holding against previously
validated holdings for duplicate tickers. CSV writing itself is O(h)
with bounded field lengths.

Extra space: O(H), where H is the allocated portfolio capacity,
because validation builds a temporary portfolio. H is fixed at 100.

### Validation

Automated tests cover exact contents, commas and quotes, empty
portfolios, invalid arguments and data, overwrite protection,
open errors and preservation of source data.

Manual CLI checks cover successful saving, existing destinations,
empty path input, missing directories and EOF.

Storage write and close failures have not been simulated.

## 22. CSV loading

### Objective

Load a complete, validated portfolio without changing active data
when parsing, validation or file operations fail.

### Input

A destination Portfolio pointer and a source path.

### Output

PERSISTENCE_OK or an argument, open, read, format or data error.

### Algorithm

1. Reject null arguments and an empty path.
2. Open the source for reading.
3. Initialise a temporary portfolio.
4. Read and validate the format identifier and version.
5. Read portfolio metadata, require USD and validate the name.
6. Require the six documented column headers in order.
7. Read each holding record using the CSV state machine.
8. Convert numeric fields using checked integer arithmetic.
9. Validate categories, text lengths and quantity range.
10. Add holdings using existing portfolio validation.
11. Reject duplicates and capacity overflow.
12. Close the input stream.
13. Replace the destination only if all operations succeeded.

### CSV parsing states

- FIELD_START: beginning a field.
- UNQUOTED_FIELD: reading unquoted text.
- QUOTED_FIELD: commas and line breaks belong to the field.
- AFTER_QUOTE: accept an escaped quote, delimiter or record ending.

### Assumptions and limitations

- Format version 1 and USD are supported.
- Records contain at most six fields.
- Decoded fields support up to 127 bytes plus the null terminator.
- Portfolio and asset text must also satisfy their smaller limits.
- LF and CRLF record endings are accepted.
- A complete final record does not require a newline.
- Standalone CR outside quotes and embedded null bytes are rejected.
- Blank records are rejected.
- Numeric fields contain decimal digits only.
- Imported tickers are uppercased and names are trimmed.
- A successful load replaces the destination portfolio.

### Complexity

Time: O(b + h²), where b is the input size and h is the holding count.
Duplicate validation scans previously added holdings.

Extra space: O(H + F), for the temporary portfolio and fixed record
buffer. Portfolio capacity and field storage are fixed.

### Validation

Tests cover save/load round trips, quoted commas, escaped quotes,
embedded newlines, categories, empty portfolios, CRLF, final records
without newlines, malformed files, invalid numeric data, duplicates,
capacity, field limits and preservation of active data on failure.

Actual stream read and close failures have not been simulated.

## 23. CLI loading and replacement confirmation

### Objective

Load a validated portfolio while preserving active data on failure,
cancellation, invalid confirmation or EOF.

### Algorithm

1. Reject a null portfolio pointer.
2. Read the source path and handle invalid input or EOF.
3. Load the file into a local portfolio.
4. Display an error if loading fails.
5. Display the imported portfolio name and holding count.
6. If an active portfolio exists, request replacement confirmation.
7. Propagate EOF or reject invalid confirmation without replacement.
8. Cancel unless confirmation equals 1.
9. Assign the loaded portfolio to the active portfolio.
10. Display success and return to the menu.

### Assumptions and limitations

- The complete file is validated before replacement confirmation.
- Loading without an existing portfolio needs no confirmation.
- Only confirmation 1 replaces an existing portfolio.
- No changes are autosaved before replacement.
- Path input uses the existing fixed-size string reader.

### Complexity

Time: O(b + h²), including backend parsing and duplicate validation.
Extra space: fixed-capacity temporary portfolio and parser storage.

### Validation

Automated CLI tests cover cross-process saving/loading, overwrite
rejection, cancelled replacement and confirmed replacement.

Manual checks cover missing files, invalid confirmation, preserved
active data and EOF at the replacement prompt.