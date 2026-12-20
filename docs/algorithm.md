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
2. Display the six menu options.
3. Read the menu choice using read_int.
4. Exit cleanly if menu input ends.
5. Display an error and repeat if menu input is invalid.
6. Choice 1 calls cli_create_portfolio.
7. Choice 2 calls cli_add_holding.
8. Choice 3 calls cli_display_holdings.
9. Choice 4 calls cli_find_holding.
10. Choice 5 calls cli_update_holding.
11. Choice 6 exits.
12. Unsupported choices display an error.
13. If a CLI action returns INPUT_END, exit cleanly.
14. Otherwise, display the menu again.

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