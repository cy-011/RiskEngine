# RiskEngine

A portfolio risk analysis and management engine developed progressively
with C and Python.

## Current status

Phase 1 — Core Portfolio Management System is in development.

The CLI supports creating one named USD portfolio and prevents
replacement of an existing portfolio. Portfolio names are trimmed
and validated.

Reusable integer, decimal and string input readers are implemented
and tested. Asset, Holding and Portfolio structures are defined,
with tested initialisation and reset behaviour.

The CLI supports creating one named USD portfolio and adding holdings.
Holding entry validates tickers, names, categories, whole-share
quantities and prices. Duplicate tickers are rejected.

Monetary input is converted directly from text into integer cents,
without floating-point conversion. Supported forms include 150,
150.5 and 150.50, with surrounding whitespace permitted.

Searching, displaying, updating and removing holdings, valuation and
CSV persistence remain planned. Data lasts only for the running process.

Holding entry is not yet connected to the CLI. Searching, displaying,
updating and removing holdings, valuation and CSV persistence remain
planned.

Portfolio management features are not yet implemented.

## Core roadmap

1. Core portfolio management — C
2. Market data processing — Python
3. Statistical risk analysis — C and Python

These three phases define the initial project scope.
Further extensions will be considered after the core is complete.

## Planned Phase 1 features

- Create and manage a single portfolio
- Add, update and remove holdings
- Calculate portfolio value and allocation
- Calculate unrealised profit and loss
- Save and load portfolio data using CSV files

Initial assumptions: long-only positions, whole-share quantities,
USD as the base currency and manually entered prices.

## Requirements

- Clang with C11 support
- Make
- Git

The initial build workflow targets macOS.

## Build and run
Compiled application and test executables are generated in build/.
Use make run to launch the application and make test to run tests.
The build directory is ignored by Git.

From the repository root:

    make
    make run

Remove the compiled executable:

    make clean

## Verification and testing

Build and run the automated input tests:

    make test

The tests cover:

- Valid positive and negative integers
- Surrounding whitespace
- Non-numeric input
- Trailing non-whitespace characters
- Empty input
- Minimum and maximum int values
- Values outside the int and long ranges
- Oversized input and recovery on the next line
- End-of-file
- Preservation of the previous value when input is rejected

Decimal tests additionally cover scientific notation, NaN, infinity,
overflow, underflow and recovery after oversized input.

String tests cover ordinary text, whitespace trimming, empty input,
invalid destinations, destination capacity boundaries, oversized-line
recovery, a final line without a newline and EOF. Rejected input
leaves the previous string unchanged.

Portfolio tests verify empty initial state and resetting previously
populated data. Prices are represented as signed 64-bit integer cents,
with fixed storage for up to 100 holdings.

Holding tests cover successful addition, ticker normalisation,
asset-name trimming, preservation of caller input, invalid fields,
case-insensitive duplicate rejection, zero current prices and full
capacity. Capacity tests verify that rejected additions preserve
existing holdings.

The current boundary fixtures assume a 32-bit int, as used by the
macOS development environment.

To verify the application manually:

    make run

Select 1 to create a portfolio, 2 to add a holding and 3 to exit.
Verify successful addition, duplicate rejection and recovery after
invalid entry. Ctrl + D at an empty input prompt should exit cleanly.

Five automated test programs cover integer, decimal, string, monetary
input and portfolio operations. Monetary tests include exact int64_t
boundaries, invalid formats, oversized-line recovery and EOF.

Ctrl + D at an empty menu or portfolio-name prompt should exit cleanly.

Creation tests cover invalid arguments, empty and oversized names,
whitespace trimming, maximum name length, successful creation and
prevention of replacement.

Testing conventions:

- Place C test files in tests/ using the name test_<module>.c.
- Test normal behaviour, invalid inputs and boundary conditions.
- Add automated tests alongside implemented functionality.
- Run make test after relevant changes.

## Project structure

- src/ — C source files
- include/ — C header files
- tests/ — Automated tests
- docs/ — Project plan, algorithms and development log
- Makefile — Build, run and clean commands
- build/ — Generated executables; created automatically and ignored by Git

Git does not track empty directories. Some directories will appear
in fresh clones only after files are added.

## Documentation

- [Project plan](docs/project_plan.md)
- [Algorithms](docs/algorithm.md)
- [Development log](docs/dev_log.md)

## Limitations

RiskEngine is an educational project under active development.
It is not intended to provide investment advice.

## License

[MIT License](LICENSE)