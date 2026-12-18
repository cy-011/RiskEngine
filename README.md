# RiskEngine

A portfolio risk analysis and management engine developed progressively
with C and Python.

## Current status

Phase 1 — Core Portfolio Management System is in development.

The current application provides a minimal command-line menu with an
exit option and strict integer input validation. It handles invalid
input, numeric overflow, oversized lines and end-of-file.

A reusable decimal input reader is also implemented and tested.
It is not yet connected to a portfolio-entry menu.

A reusable string reader trims surrounding whitespace, preserves
internal spaces and rejects empty or oversized input. Portfolio
name and ticker entry are not yet connected to the menu.

Asset, Holding and Portfolio data structures are implemented.
Portfolio initialisation and reset behaviour are tested.
Portfolio creation and holding management are not yet connected
to the menu.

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

The current boundary fixtures assume a 32-bit int, as used by the
macOS development environment.

To verify the application manually:

    make run

Check that invalid input displays an error, unsupported menu choices
are rejected, and selecting 1 exits. At an empty prompt, Ctrl + D
should exit cleanly.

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