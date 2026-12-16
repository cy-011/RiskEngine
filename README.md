# RiskEngine

A portfolio risk analysis and management engine developed progressively
with C and Python.

## Current status

Phase 1 — Core Portfolio Management System is in development.

The current application displays a startup message and provides a
working build workflow. Portfolio management features are not yet
implemented.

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

Current verification:

    make clean
    make
    make run

The application should compile without warnings and display:

    RiskEngine - Portfolio Risk Analysis and Management
    Phase 1: Core Portfolio Management

Testing conventions:

- Place C test files in tests/ using the name test_<module>.c.
- Test normal behaviour, invalid inputs and boundary conditions.
- Add automated tests alongside implemented functionality.
- Run existing tests after relevant changes.
- Introduce make test when the first automated tests are added.

No automated tests are implemented yet.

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