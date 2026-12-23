# RiskEngine

A C command-line application for managing investment holdings,
calculating portfolio valuations and saving/loading portfolio snapshots.

RiskEngine is an educational portfolio project. Historical market-data
processing and statistical risk analysis are planned for later releases.

## Version

v0.1.0 — Core Portfolio Management.

This version implements standalone portfolio management, valuation
and CSV persistence in C.

## Features

### Portfolio management

- Create one named USD portfolio.
- Add, search, display, update and remove holdings.
- Support equity, ETF and other asset categories.
- Normalise tickers to uppercase and reject duplicates.
- Confirm removal and replacement of an active portfolio.

### Valuation and allocation

- Calculate holding and portfolio market value and cost basis.
- Calculate unrealised profit/loss and percentage returns.
- Calculate holding allocation weights.
- Display complete holding details and portfolio totals.
- Detect arithmetic overflow and show N/A for undefined ratios.

### CSV persistence

- Save and load versioned portfolio snapshots.
- Preserve quoted text, commas and embedded newlines.
- Validate file structure, fields, duplicates and capacity.
- Prevent overwriting existing files.
- Preserve active data when loading fails or replacement is cancelled.

Prices are stored as signed 64-bit integer cents. Monetary input is
parsed directly from text without floating-point conversion.
Percentage calculations use double precision.

## Requirements

- Clang with C11 support
- Make
- Git
- POSIX shell, grep, sed and mktemp for integration tests

The build and tests have been exercised on macOS with Apple Silicon.
Integer boundary fixtures assume a 32-bit int.

## Quick start

```bash
git clone https://github.com/cy-011/RiskEngine.git
cd RiskEngine
make
make run
```

Run the complete test suite:

```bash
make test
```

Remove generated executables:

```bash
make clean
```

Executables are created automatically in build/ and ignored by Git.
make clean removes known executables and leaves the directory in place.

## Usage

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

Create a portfolio or load an existing CSV before managing holdings.

### Example workflow

1. Select 1 and create a portfolio named Main.
2. Select 2 and enter:
   - Ticker: AAPL
   - Asset name: Apple
   - Category: 1 (Equity)
   - Quantity: 10
   - Average purchase price: 150.05
   - Current price: 165
3. Select 7 to view the valuation report.
4. Select 8 and save to a new destination.
5. Select 10 to exit.
6. In a later run, select 9 to load the saved file.

For the example holding:

| Measure | Result |
|---|---:|
| Market value | USD 1,650.00 |
| Cost basis | USD 1,500.50 |
| Unrealised P&L | USD 149.50 |
| Unrealised return | 9.96% |
| Allocation | 100.00% |

### Input and editing

- Ticker lookup ignores letter case.
- Names have surrounding whitespace trimmed; internal spaces are preserved.
- Invalid field input cancels the current holding entry.
- Duplicate checking occurs after holding fields are collected.
- Updates replace quantity and per-share prices while preserving asset identity.
- Updates and removals modify a snapshot; they are not trade transactions.
- Removal requires confirmation 1; other integers cancel.
- Ctrl + D at an empty input prompt exits cleanly.

Changes are not autosaved. Save before exiting or replacing active data.

## Saving and loading

Select 8 to save to a new path. Relative paths use the application's
working directory, and the parent folder must already exist.

Existing files are never overwritten. Choose another filename to save
a newer snapshot.

Select 9 to load a file. The complete file is validated before active
data can change. Replacing an existing portfolio requires confirmation 1.

A CSV snapshot looks like:

```csv
RiskEngine,1
portfolio,"Main",USD
ticker,name,category,quantity,average_purchase_price_cents,current_price_cents
"AAPL","Apple",EQUITY,10,15005,16500
```

- The first record identifies format version 1.
- Prices are integer cents; derived valuations are recalculated.
- Categories are EQUITY, ETF or OTHER.
- Text fields are quoted; embedded quotation marks are doubled.
- LF and CRLF record endings are supported.
- A complete final record does not require a newline.
- Blank records, malformed fields and unsupported versions are rejected.

Write or close failure triggers an attempt to remove the incomplete
output. Cleanup can fail and leave a partial file. Successful closing
does not guarantee durability after power loss.

## Data model and rules

| Component | Stored information |
|---|---|
| Asset | Ticker, name and category |
| Holding | Asset, quantity and per-share purchase/current prices |
| Portfolio | Name, USD base currency and up to 100 holdings |

### Identifiers and names

- Tickers support up to 15 ASCII characters.
- The first ticker character must be a letter.
- Remaining characters may be letters, digits, periods or hyphens.
- Tickers are stored uppercase and unique within the portfolio.
- Asset and portfolio names support up to 63 bytes plus a terminator.
- Empty and whitespace-only names are rejected.

Ticker conventions are project-specific. Exchange identity is not
represented; tickers identify assets within the selected dataset.

### Quantities and prices

- Quantities are positive whole shares.
- Average purchase prices must be positive.
- Current prices may be zero but cannot be negative.
- Monetary input accepts forms such as 150, 150.5 and 150.05.
- Signs, currency symbols, commas, scientific notation and more than
  two fractional digits are rejected for monetary entry.

## Financial calculations

| Measure | Formula |
|---|---|
| Holding market value | Quantity × current price |
| Holding cost basis | Quantity × average purchase price |
| Unrealised P&L | Market value − cost basis |
| Unrealised return (%) | P&L ÷ cost basis × 100 |
| Allocation (%) | Holding market value ÷ portfolio market value × 100 |

Portfolio market value and cost basis are sums of holding values.
Portfolio unrealised P&L is the difference between those totals.

A created, empty portfolio has zero monetary totals. Returns are
undefined at zero cost basis; allocation is undefined at zero total
market value. The report displays N/A for these cases.

These are holdings-based unrealised returns, not annualised or
historical performance. Allocation measures value concentration,
not risk contribution. Displayed percentages may not sum to exactly
100% because of rounding.

## Testing

make test runs seven C test programs and two CLI integration scripts.

| Test | Main coverage |
|---|---|
| test_input.c | Integer parsing, boundaries, overflow and EOF |
| test_double.c | Finite decimals, range errors and recovery |
| test_string.c | Trimming, capacity, invalid input and EOF |
| test_money.c | Exact cents parsing, formats and overflow |
| test_portfolio.c | Creation, addition, lookup, updates, removal and capacity |
| test_valuation.c | Values, totals, returns, allocation and arithmetic boundaries |
| test_persistence.c | Saving/loading, escaping, malformed imports and data preservation |
| test_report.sh | Report fields, separate totals checks and small losses |
| test_cli_persistence.sh | Cross-process persistence, confirmation and failure paths |

Tests use isolated temporary files for persistence checks.

### Runtime checks

The suite has passed with Clang AddressSanitizer and
UndefinedBehaviorSanitizer enabled:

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

Clean between flag changes: Make does not track changes to compiler
options as file dependencies.

### Coverage limits

No numerical line or branch coverage percentage has been measured.
Actual storage write failures and stream read/close failures have not
been simulated. Some CLI scenarios remain manually verified.
Sanitizer success applies only to exercised execution paths.

## Project structure

| Location | Responsibility |
|---|---|
| src/main.c | Startup, menu dispatch and exit handling |
| src/cli.c | Prompts, result messages and reports |
| src/input.c | Reusable input parsing |
| src/portfolio.c | Portfolio management and validation |
| src/valuation.c | Financial calculations and overflow checks |
| src/persistence.c | CSV parsing, saving and loading |
| include/ | Public interfaces and data structures |
| tests/ | C tests and shell integration scripts |
| docs/ | Project plan, algorithms and development log |
| build/ | Generated executables; ignored by Git |
| Makefile | Build, run, test and cleanup commands |

## Limitations

- One USD portfolio, long-only positions and whole-share quantities.
- Manually entered prices stored in whole cents.
- Fees, taxes, dividends and currency conversion are excluded.
- No transaction ledger or realised profit calculation.
- No live prices, historical performance or statistical risk models yet.
- Manual saving/loading; no autosave or report export.
- Fixed capacity of 100 holdings and fixed-size text buffers.
- CLI paths have surrounding whitespace trimmed.
- Ratio results use approximate double arithmetic.

RiskEngine is educational software and does not provide investment advice.

## Roadmap

| Phase | Focus | Target |
|---|---|---|
| 1 | Core portfolio management in C | v0.1.0 |
| 2 | Historical market-data processing in Python | v0.2.0 |
| 3 | Statistical risk analysis | v0.3.0 |

Phases 1–3 define the initial scope. Further extensions remain optional.

## Documentation

- [Project plan](docs/project_plan.md)
- [Algorithms](docs/algorithm.md)
- [Development log](docs/dev_log.md)

## License

[MIT License](LICENSE)