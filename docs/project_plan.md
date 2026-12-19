# RiskEngine - Project Plan

## Development priorities

Phases 1–3 define the initial release scope:
- Core portfolio management
- Market data processing
- Statistical risk analysis

Later phases are optional extensions, considered after the core
functionality is complete, tested and documented.

## Core roadmap

- [ ] Phase 1 - Core Portfolio Management System
- [ ] Phase 2 - Market Data Processing
- [ ] Phase 3 - Statistical Risk Analysis

## Phase 1

target release: v0.1.0
Current version: Unreleased

Goal: Build a tested, documented C command-line application for
managing, valuingm saving and loading one investment portfolio.

Scope:
- One portfolio
- Long-only positions
- Whole-share quantities
- USD as the base currency
- Manually entered prices
- Portfolio valuation and allocation
- Unrealised profit and loss
- CSV saving and loading

### Milestone 1 - Project setup

- [x] Create GitHub repository.
- [x] Clone repository locally.
- [x] Create initial directory structure.
- [x] Document the project in README.md.
- [x] Create and verify Makefile.
- [x] Configure .gitignore.
- [x] Create project_plan.md.
- [x] Create algorithm.md.
- [x] Create dev_log.md.
- [x] Verify build and run commands.
- [x] Establish testing conventions.
- [x] Commit and push the initial setup.

### Milestone 2 — CLI and input validation

- [x] Implement initial menu with an exit option.
- [x] Implement menu navigation and invalid-choice handling.
- [x] Implement strict integer input validation.
- [x] Reject empty and non-numeric input.
- [x] Reject trailing non-whitespace characters.
- [x] Accept surrounding whitespace.
- [x] Reject excessively long input and discard the remaining line.
- [x] Detect numeric overflow.
- [x] Handle end-of-file.
- [x] Add automated integer validation tests.
- [x] Establish make test.
- [x] Implement decimal validation.
- [x] Add automated decimal validation tests.
- [x] Implement string validation.
- [x] Add automated string validation tests.
- [x] Complete Milestone 2 review.

### Milestone 3 — Core data structures

- [x] Define Asset, Holding and Portfolio structures.
- [x] Define asset categories.
- [x] Establish ticker identifier conventions.
- [x] Store prices as signed 64-bit integer cents.
- [x] Use int for whole-share quantities.
- [x] Set portfolio capacity to 100 holdings.
- [x] Initialise an empty, uncreated portfolio.
- [x] Test initialisation and resetting existing data.
- [x] Complete Milestone 3 review.

### Milestone 4 — Portfolio and holding management

- [x] Create a named portfolio.
- [x] Validate and trim portfolio names.
- [x] Prevent replacement of an existing portfolio.
- [x] Connect portfolio creation to the CLI.
- [x] Test creation, invalid names and duplicate creation.
- [x] Add holdings.
- [x] Search holdings by ticker.
- [x] Display holdings.
- [ ] Update holdings.
- [ ] Remove holdings.
- [x] Reject duplicate holdings.
- [x] Validate ticker symbols, quantities and prices.
- [x] Reject additions before portfolio creation and at full capacity.
- [ ] Handle empty portfolios when updating and removing holdings.
- [ ] Test holding management.
- [x] Test lookup, case normalisation, missing tickers and invalid arguments.
- [x] Handle uncreated and empty portfolios during search and display.
- [x] Test holding addition, invalid fields, duplicates and capacity.
- [x] Connect holding addition to the CLI.
- [x] Parse monetary input directly into integer cents.
- [x] Test monetary format validation and overflow boundaries.
- [x] Verify CLI addition, duplicate rejection, invalid input and EOF.
- [ ] Complete Milestone 4 review.

- [ ] Milestone 5 - Portfolio valuation
- [ ] Milestone 6 - Portfolio display and reporting
- [ ] Milestone 7 - CSV persistence
- [ ] Milestone 8 - Testing
- [ ] Milestone 9 - Refractoring and documentation
- [ ] Milestone 10 - Phase 1 release

## Phase completion review

Conduct this review at the end of every phase:

- [ ] Functionality and correctness
- [ ] Code quality
- [ ] Automated testing
- [ ] Documentation
- [ ] Reproducibility
- [ ] Project presentation
- [ ] Career relevance
- [ ] Interview readiness
- [ ] Stable release readiness