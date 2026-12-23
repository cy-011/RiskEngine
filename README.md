# RiskEngine

A portfolio management and risk analysis project, starting with a C
command-line application and planned Python analytics.

## Current status

Phase 1 — Core Portfolio Management System is in development.
The first release, v0.1.0, has not yet been published.

### Implemented features

- Create one named USD portfolio.
- Prevent replacement of an existing portfolio.
- Add validated holdings.
- Normalise tickers to uppercase and reject duplicates.
- Display all holdings.
- Find a holding by ticker, ignoring letter case.
- Handle uncreated and empty portfolios.
- Validate integer, decimal, string and monetary input.
- Handle invalid input, numeric overflow, oversized lines and EOF.
- Update a holding's quantity, average purchase price and current price.
- Preserve existing data when an update is rejected.
- Remove a holding after explicit confirmation.
- Preserve the order and data of remaining holdings.
- Calculate holding market value, cost basis and unrealised profit/loss.
- Reject invalid valuation inputs and detect multiplication overflow.
- Calculate holdings-based unrealised percentage returns.
- Calculate holding weights and allocation percentages.
- Report undefined ratios when the denominator is zero.
- Display holding valuations and portfolio totals through the CLI.
- Show unrealised returns and allocation percentages.
- Display N/A for undefined ratios and report valuation overflow.
- Display complete holding details alongside calculated valuation results.
- Save portfolio source data to versioned CSV files.
- Preserve commas and quotation marks in saved names.
- Reject invalid source data and prevent overwriting existing files.
- Load and validate CSV portfolios through the CLI.
- Require confirmation before replacing an existing portfolio.
- Preserve the active portfolio if loading fails.
- Support quoted text, escaped quotes, embedded newlines and CRLF records.

Active data is held in memory. Save changes to CSV before exiting;
saved portfolios can be loaded in a later run.

### Remaining Phase 1 features

- Complete the final code/documentation review and release verification.

## Core roadmap

| Phase | Focus | Technology | Target release |
|---|---|---|---|
| 1 | Core portfolio management | C | v0.1.0 |
| 2 | Historical market data processing | Python | v0.2.0 |
| 3 | Statistical risk analysis | C and Python | v0.3.0 |

Phases 1–3 define the initial project scope. Later phases remain optional
extensions, considered after the core is complete, tested and documented.

## Requirements

- Clang with C11 support
- Make
- Git, for cloning and version control

The current build workflow targets macOS. Integer boundary test fixtures
assume a 32-bit int.

## Build and run

From the repository root:

```bash
make
make run
```

Run all automated tests:

```bash
make test
```

Remove generated application and test executables:

```bash
make clean
```

Compiled executables are generated in build/, which is created
automatically and ignored by Git. The clean command leaves the directory
itself in place.

## Usage

The current menu provides:

```text
1. Create Portfolio
2. Add Holding
3. Display Holdings
4. Find Holding
5. Update Holding
6. Remove Holding
7. Portfolio Valuation
8. Save Portfolio
9. Load Portfolio
10. Exit
```

Create a portfolio before adding holdings.

Holding entry requests:

- Ticker
- Asset name
- Category: Equity, ETF or Other
- Whole-share quantity
- Average purchase price per share in USD
- Current price per share in USD

Select Display Holdings to inspect all stored holdings, or Find Holding
to search for one ticker.

Select Update Holding to find an existing ticker and replace its
quantity, average purchase price and current price. Asset identity
remains unchanged.

Updates are manual corrections to the portfolio snapshot, not trade
transactions. They do not calculate realised profit or automatically
recompute average purchase prices.

Select Remove Holding to find and display a holding before confirming
removal. Enter 1 to confirm; other integers cancel. Invalid confirmation
or EOF does not remove the holding.

Removal deletes the holding from the portfolio snapshot. It does not
represent a sale or calculate realised profit.

Select Portfolio Valuation to display each holding's market value,
cost basis, unrealised P&L, return percentage and allocation, followed
by portfolio totals.

Empty portfolios have zero monetary totals and an undefined return.
Allocation is undefined when total market value is zero. Undefined
ratios display as N/A. Arithmetic overflow prevents report generation.

### Example holding

| Field | Example |
|---|---|
| Ticker | AAPL |
| Asset name | Apple |
| Category | Equity |
| Quantity | 10 |
| Average purchase price | 150.05 |
| Current price | 165.00 |

Searches for AAPL, aapl and AaPl identify the same holding.

### Input behaviour

- Surrounding whitespace is trimmed from names and input text.
- Internal spaces in names are preserved.
- Invalid field input cancels the current holding entry.
- Rejected additions do not store partial holdings.
- Duplicate checking currently occurs after all fields are entered.
- Ctrl + D at an empty input prompt exits cleanly.

### Saving a portfolio

Select 8 and enter a new destination, such as build/portfolio.csv.
Relative paths are resolved from the application's working directory.
The parent folder must already exist.

Existing files are never overwritten. Save to a different filename
to create another snapshot.

Select 9 to load a saved portfolio. The file is fully validated before
any active data is replaced. If a portfolio already exists, enter 1
to confirm replacement; other integers cancel.

Invalid files, cancelled replacement, invalid confirmation and EOF
leave the active portfolio unchanged.

The CSV contains format metadata, portfolio metadata, a column header
and one record per holding:

```csv
RiskEngine,1
portfolio,"Main",USD
ticker,name,category,quantity,average_purchase_price_cents,current_price_cents
"AAPL","Apple",EQUITY,10,15000,16500
```

Prices are integer cents. Text fields are quoted, and quotation marks
inside text are doubled. Derived valuations are not stored.

A write or close failure triggers an attempt to remove the incomplete
file. Cleanup can fail, so an unsuccessful save may leave a partial file.

## Data model and validation

| Component | Responsibility |
|---|---|
| Asset | Ticker, display name and asset category |
| Holding | Asset, quantity, average purchase price and current price |
| Portfolio | Name, USD base currency and up to 100 holdings |

Phase 1 uses a single portfolio, long-only positions, whole shares and
manually entered prices.

### Ticker rules

- Up to 15 ASCII characters.
- The first character must be a letter.
- Remaining characters may be letters, digits, periods or hyphens.
- Stored tickers are uppercase and unique within the portfolio.

These are project-specific conventions. Exchange identity is not yet
represented, so tickers are assumed to identify assets within the
selected dataset.

### Names

Asset and portfolio names support up to 63 bytes plus the null
terminator. Empty and whitespace-only names are rejected.

### Quantities and prices

- Quantities must be positive whole numbers.
- Average purchase prices must be greater than zero.
- Current prices may be zero but cannot be negative.
- Prices are stored as signed 64-bit integer cents.

Monetary input is converted directly from text without floating-point
conversion.

| Accepted input | Stored cents |
|---|---:|
| 150 | 15000 |
| 150.5 | 15050 |
| 150.05 | 15005 |
| 0.00 | 0 |

Monetary input rejects signs, currency symbols, commas, scientific
notation, missing whole-dollar digits and more than two fractional
digits. Values exceeding the int64_t cents range are rejected.

The separate decimal reader supports general finite double values;
monetary entry uses the stricter integer-cent parser.

## Verification and testing

Seven C test programs and two CLI integration scripts run through make test:

| Test file | Coverage |
|---|---|
| tests/test_input.c | Integer parsing, boundaries, overflow, invalid input, oversized-line recovery and EOF |
| tests/test_double.c | Decimal parsing, scientific notation, finite-value checks, range errors and recovery |
| tests/test_string.c | Whitespace trimming, empty input, destination capacity, oversized input and EOF |
| tests/test_money.c | Exact cents conversion, supported formats, overflow boundaries, rejected formats and recovery |
| tests/test_portfolio.c | Initialisation, creation, holding validation, duplicates, capacity and ticker lookup |
| tests/test_valuation.c | Holding and portfolio values, arithmetic boundaries, overflow, percentage returns, allocation weights, zero denominators and output preservation |
| tests/test_persistence.c | CSV saving, escaping, overwrite protection, loading round trips, malformed imports, field limits, capacity and preservation on failure |

A shell integration test, tests/test_report.sh, runs the application
through portfolio creation, holding entry and valuation reporting.
It checks expected report fields, monetary values and percentages.

make test runs all seven C test programs and two CLI integration scripts.

tests/test_cli_persistence.sh checks saving, overwrite rejection,
cross-process loading, replacement confirmation and cancellation,
missing and malformed files, invalid confirmation, preserved saved
data and EOF during replacement confirmation.

tests/test_report.sh checks report fields, portfolio totals separately
from holding output, sub-dollar losses and undefined allocation.

The integration scripts require a POSIX shell, grep, sed and mktemp.

Tests also check preservation of previous values on rejected input,
caller-owned holding data during normalisation, and stored holdings
when capacity is exceeded.

### Runtime checks

The suite has also passed with Clang AddressSanitizer and
UndefinedBehaviorSanitizer enabled.

Run from a clean build:

```bash
make clean
make test CFLAGS="-std=c11 -Wall -Wextra -Wpedantic -Iinclude -g -O1 -fsanitize=address,undefined -fno-sanitize-recover=all -fno-omit-frame-pointer"
```

Restore the normal build afterward:

```bash
make clean
make
make test
```

### Coverage limits

Tests cover selected normal, invalid and boundary cases. No numerical
line or branch coverage percentage has been measured.

Actual storage write failures and stream read/close failures have not
been simulated. Some CLI interactions remain manually verified.
Sanitizer success applies only to the execution paths exercised.

### Manual CLI verification

Verify these behaviours with make run:

- Search and display before portfolio creation request creation first.
- A created portfolio with no holdings reports its empty state.
- Valid holding entry succeeds.
- Duplicate tickers are rejected regardless of letter case.
- Invalid entry does not store a partial holding.
- Display formats prices with exactly two decimal places.
- Search handles matching, missing and invalid tickers.
- EOF during an input prompt exits cleanly.
- Updates change only the selected holding's quantity and prices.
- Invalid updates preserve existing values.
- Updating an uncreated or empty portfolio reports its state.
- Removal requires confirmation and preserves remaining holdings.
- Cancelled or invalid confirmation leaves the portfolio unchanged.
- Removing the final holding leaves a usable, empty portfolio.
- The valuation report matches manually calculated holding and portfolio values.
- Small losses retain their sign and two-decimal formatting.
- Empty and zero-valued portfolios display appropriate N/A ratios.
- Overflow displays an error instead of financial results.
- Saving creates a correctly formatted CSV without changing the portfolio.
- Saving to an existing destination is rejected.
- Empty paths and missing directories produce errors.
- EOF at the save-path prompt exits cleanly.

CLI interaction and output formatting have been checked manually.
Automated integration tests cover report results, persistence workflows
and selected failure paths. Additional scenarios remain possible;
see Coverage limits for the current testing boundaries.

### Testing conventions

- Place C test sources in tests/ using test_<module>.c names.
- Test normal behaviour, invalid inputs and boundaries.
- Add tests alongside implemented functionality.
- Run make test after relevant changes.

## Project structure

| Location | Purpose |
|---|---|
| src/main.c | Application startup, menu dispatch and exit handling |
| src/cli.c | User prompts and display functions |
| src/input.c | Reusable input readers |
| src/portfolio.c | Portfolio operations and validation |
| src/valuation.c | Financial calculations and arithmetic validation |
| src/persistence.c | CSV saving, loading, parsing and validation |
| include/ | Public declarations and data structures |
| tests/ | Automated C test sources |
| docs/ | Project plan, algorithms and development log |
| build/ | Generated executables, ignored by Git |
| Makefile | Build, run, test and cleanup commands |

## Documentation

- [Project plan](docs/project_plan.md)
- [Algorithms](docs/algorithm.md)
- [Development log](docs/dev_log.md)

## Current limitations

- Only one USD portfolio is supported.
- Holdings use whole-share quantities and prices in whole cents.
- Saving and loading are manual operations; changes are not autosaved.
- Prices are entered manually.
- Valuation reports are not exported to disk.
- CLI paths use a fixed-size input buffer and surrounding whitespace
  is trimmed.
- Percentage returns describe unrealised gain or loss against current
  holdings' cost basis, not annualised or historical performance.
- Ratios use double precision and may contain small rounding differences.
- Calculations exclude fees, taxes, dividends and currency conversion.
- Fixed-size arrays limit the portfolio to 100 holdings.
- Input readers use fixed-size buffers.
- The application is an educational project and does not provide
  investment advice.

## License

[MIT License](LICENSE)