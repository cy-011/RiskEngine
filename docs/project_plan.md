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

#### Portfolio creation

- [x] Create a named portfolio through the CLI.
- [x] Validate and trim portfolio names.
- [x] Prevent replacement of an existing portfolio.

#### Holding addition and validation

- [x] Add holdings through the CLI.
- [x] Validate and normalise ticker symbols.
- [x] Validate and trim asset names.
- [x] Validate asset categories, quantities and prices.
- [x] Parse monetary input directly into integer cents.
- [x] Reject duplicate tickers regardless of letter case.
- [x] Reject additions before portfolio creation or at full capacity.
- [x] Preserve existing data when an addition fails.

#### Search and display

- [x] Search holdings by ticker regardless of letter case.
- [x] Display holding details with two-decimal USD prices.
- [x] Handle missing tickers and invalid search input.
- [x] Handle uncreated and empty portfolios.

#### Holding updates

- [x] Update quantity, average purchase price and current price.
- [x] Preserve asset identity, other holdings and portfolio metadata.
- [x] Reject invalid updates without changing stored data.
- [x] Connect updates to the CLI.
- [x] Handle uncreated portfolios, empty portfolios and missing tickers.

#### Holding removal

- [x] Remove a holding by ticker.
- [x] Preserve remaining holdings and maintain the active count.
- [x] Connect removal to the CLI.
- [x] Handle uncreated portfolios, empty portfolios and missing tickers.

#### Automated testing

- [x] Test portfolio creation and invalid names.
- [x] Test holding addition, validation, duplicates and capacity.
- [x] Test monetary formats, overflow boundaries and input recovery.
- [x] Test lookup, case normalisation and invalid arguments.
- [x] Test updates and preservation of existing data.
- [x] Test removal and preservation of remaining holdings.
- [x] Complete holding-management regression testing.

#### CLI verification and milestone review

- [x] Verify portfolio creation and holding addition.
- [x] Verify search, display and price formatting.
- [x] Verify updates and recovery after rejected input.
- [x] Verify EOF handling in implemented input flows.
- [x] Verify holding removal.
- [x] Complete Milestone 4 review.

### Milestone 5 — Portfolio valuation

#### Holding calculations

- [x] Calculate holding market value.
- [x] Calculate holding cost basis.
- [x] Calculate holding unrealised profit and loss.
- [x] Reject invalid numeric inputs.
- [x] Detect multiplication overflow before calculation.
- [x] Preserve output values when calculation fails.

#### Portfolio calculations

- [x] Calculate total market value and cost basis.
- [x] Calculate total unrealised profit and loss.
- [x] Detect overflow when accumulating totals.
- [x] Calculate unrealised percentage returns.
- [x] Calculate holding weights and allocation percentages.
- [x] Return zero totals for a created, empty portfolio.
- [x] Handle division by zero in returns and allocation.

#### Testing and integration

- [x] Test holding gains, losses, unchanged prices and zero value.
- [x] Test invalid arguments, numeric inputs and overflow boundaries.
- [x] Test portfolio totals, invalid state and accumulation overflow.
- [x] Test percentage returns and allocation.
- [x] Connect valuation results to the CLI.
- [x] Verify report totals, returns and allocation manually.
- [x] Verify empty portfolios, zero-value allocation and overflow reporting.
- [x] Complete Milestone 5 review.

### Milestone 6 — Portfolio display and reporting

#### Report content

- [x] Display portfolio name and holding count.
- [x] Display ticker, asset name and category.
- [x] Display quantities and per-share purchase and current prices.
- [x] Display holding market values and cost bases.
- [x] Display holding unrealised P&L and percentage returns.
- [x] Display allocation percentages.
- [x] Display portfolio monetary totals and percentage return.

#### Formatting and exceptional states

- [x] Format monetary values consistently with two decimal places.
- [x] Preserve negative signs for sub-dollar losses.
- [x] Standardise report labels.
- [x] Handle uncreated and empty portfolios.
- [x] Display N/A for undefined ratios.
- [x] Report valuation overflow without printing financial results.

#### Verification

- [x] Manually verify the complete report.
- [x] Add an automated CLI report integration test.
- [x] Complete Milestone 6 review.

### Milestone 7 — CSV persistence

#### Format and saving

- [x] Define a versioned CSV format.
- [x] Store portfolio metadata and holding source data.
- [x] Quote text fields and escape embedded quotation marks.
- [x] Validate portfolio data before creating a file.
- [x] Save created portfolios, including empty portfolios.
- [x] Prevent overwriting existing files.
- [x] Check write and close results.
- [x] Attempt removal of incomplete files after write failure.
- [x] Connect saving to the CLI.

#### Loading

- [x] Read and validate the format version and headers.
- [x] Parse quoted fields and escaped quotation marks.
- [x] Validate portfolio metadata and holding records.
- [x] Reject duplicate holdings and capacity overflow.
- [x] Handle missing, malformed and unreadable files.
- [x] Build loaded data separately before changing the active portfolio.
- [x] Connect loading to the CLI.

#### Verification

- [x] Test exact saved contents and CSV escaping.
- [x] Test empty portfolios and invalid source data.
- [x] Test overwrite protection and file-open errors.
- [x] Verify CLI save success, rejected paths and EOF.
- [x] Add automated CLI save coverage.
- [x] Test save/load round trips and malformed imports.
- [x] Test CLI loading, replacement confirmation and cancellation.
- [x] Verify invalid confirmation, missing files and EOF manually.
- [x] Complete Milestone 7 review.

### Milestone 8 — Testing and coverage review

- [x] Review existing input, portfolio, valuation and persistence tests.
- [x] Automate CLI missing-file and malformed-file handling.
- [x] Verify failed loading does not request replacement confirmation.
- [x] Verify invalid confirmation preserves a populated portfolio.
- [x] Check preserved data through a saved CSV snapshot.
- [x] Automate EOF at replacement confirmation.
- [x] Check portfolio report totals independently of holding output.
- [x] Test sub-dollar loss formatting and undefined allocation.
- [x] Run all tests with AddressSanitizer and UndefinedBehaviorSanitizer.
- [x] Restore and verify the normal build.
- [x] Document coverage limits and complete Milestone 8 review.

### Milestone 9 — Refactoring and documentation

- [x] Review module responsibilities and function boundaries.
- [x] Reuse the shared monetary formatter for holding display.
- [x] Review public names and correct header-comment typos.
- [x] Document input-reader requirements and failure behaviour.
- [x] Document portfolio invariants and pointer lifetime.
- [x] Document valuation output preservation and zero denominators.
- [x] Review file-stream handling and storage ownership.
- [x] Update README status, module descriptions and testing information.
- [x] Review numbered algorithm documentation.
- [x] Verify the final build and regression suite.
- [x] Complete Milestone 9 review.

### Milestone 10 — Phase 1 release

- [x] Organise README for the Phase 1 release.
- [x] Verify README preview and formatting.
- [x] Build and test from a clean source snapshot.
- [x] Verify the documented example workflow.
- [x] Complete the Phase 1 portfolio-readiness review.
- [x] Prepare v0.1.0 release notes.
- [x] Finalise version and release documentation.
- [ ] Commit and push the release preparation.
- [ ] Create and push the annotated v0.1.0 tag.
- [ ] Verify the published tag.

## Phase completion review

Conduct this review at the end of every phase:

- [x] Functionality and correctness
- [x] Code quality
- [x] Automated testing
- [x] Documentation
- [x] Reproducibility
- [x] Project presentation
- [x] Career relevance
- [ ] Stable release readiness

Stable release readiness will be finalised after tag verification.