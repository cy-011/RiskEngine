# RiskEngine — Development Log

## Session 1 — Initial project setup

### Phase and milestone

Phase 1 — Core Portfolio Management System
Milestone 1 — Project setup

### Objectives

Establish the repository structure, build workflow and documentation.

### Changes implemented

- Created and cloned the GitHub repository.
- Created src, include, tests and docs directories.
- Added a minimal C application entry point.
- Added a Makefile with build, run and clean commands.
- Configured Git to ignore the executable and macOS metadata.
- Documented project scope and milestone progress.
- Documented application startup logic.
- Updated README.md with build instructions and current limitations.
- Established conventions for future automated tests.

### Files created or modified

- src/main.c
- Makefile
- .gitignore
- docs/project_plan.md
- docs/algorithm.md
- docs/dev_log.md

### Verification completed

- Compiled with Clang using C11 and compiler warnings.
- Ran the application and confirmed the welcome output.
- Verified make clean, make and make run.
- Confirmed the executable does not appear in Git status.

### Concepts covered

- Source files and header directory organisation
- Makefile targets and dependencies
- Git ignore rules and file status
- Terminal commands for creating directories and files
- Constant time and space complexity

### Session outcome

Initial setup verified, committed and pushed.
Milestone 1 — Project setup completed.

### Next steps

Begin Milestone 2 — CLI and input validation.
Implement the initial menu and strict integer input validation.

### Release status

Unreleased. Phase 1 targets v0.1.0.

## Session 2 — Initial CLI and integer input validation

### Phase and milestone

Phase 1 — Core Portfolio Management System
Milestone 2 — CLI and input validation

### Objectives

Implement a minimal menu, reusable integer input validation and
automated input tests.

### Changes implemented

- Added an input module with explicit result statuses.
- Implemented integer parsing using fgets and strtol.
- Added checks for empty input, invalid characters and overflow.
- Added oversized-line rejection and input-stream recovery.
- Preserved the caller's value when input is rejected.
- Added a repeating menu with an exit option.
- Handled unsupported choices and end-of-file.
- Added automated input tests and the make test command.
- Updated project progress, usage instructions and algorithm notes.

### Files created or modified

- include/input.h
- src/input.c
- src/main.c
- tests/test_input.c
- Makefile
- .gitignore
- README.md
- docs/project_plan.md
- docs/algorithm.md
- docs/dev_log.md

### Tests completed

- Manual menu tests: exit, unsupported choices and invalid input.
- Manual EOF test using Ctrl + D.
- Automated valid integer and surrounding-whitespace tests.
- Automated empty-input and invalid-character tests.
- Automated int boundary and numeric overflow tests.
- Automated oversized-line rejection and recovery tests.
- Automated EOF and unchanged-value checks.

### Issues resolved

Corrected an INT_MAX assertion that should have used INT_MIN.
The boundary tests passed after the correction.

### Concepts covered

- Header guards and modular interfaces
- Enumerations and result statuses
- Pointers and output parameters
- Buffered output and fflush
- Line input, parsing and errno
- Integer range checks
- Assertions and automated tests
- Shell pipes and Makefile test recipes
- Time and space complexity

### Financial and mathematical concepts

No new financial models were introduced.
Integer bounds and numeric overflow were covered.

### Remaining work

- Decimal input validation
- String input validation
- Automated tests for both
- Final Milestone 2 review

### Release status

Unreleased. Phase 1 targets v0.1.0.
Milestone 2 remains in progress.

## Session 3 — Decimal input validation

### Phase and milestone

Phase 1 — Core Portfolio Management System
Milestone 2 — CLI and input validation

### Objectives and changes

- Added read_double to the input module.
- Used strtod for conversion and isfinite for finite-value checks.
- Rejected invalid text, range errors, NaN and infinity.
- Preserved the caller's value on rejected input and EOF.
- Added decimal tests and extended make test and make clean.
- Ignored the compiled decimal test executable.
- Updated project documentation.

### Files created or modified

- include/input.h
- src/input.c
- tests/test_double.c
- Makefile
- .gitignore
- README.md
- docs/project_plan.md
- docs/algorithm.md
- docs/dev_log.md

### Validation completed

Integer regression tests and decimal tests passed.
Decimal coverage includes valid values, whitespace, scientific
notation, invalid text, empty input, NaN, infinity, overflow,
underflow, oversized-line recovery and EOF.

### Issues resolved

- Corrected ffeof to feof.
- Restored the missing infinity test to match the supplied inputs.
- Reopened the repository after its folder location changed.

### Concepts learned

Floating-point conversion, finite-value checks, range errors,
test-input ordering and limited floating-point precision.
No new financial formulas were introduced.

### Remaining work

String input validation, its automated tests and Milestone 2 review.

### Release status

Unreleased. Phase 1 targets v0.1.0.
Milestone 2 remains in progress.

## Session 4 — String input validation

### Phase and milestone

Phase 1 — Core Portfolio Management System
Milestone 2 — CLI and input validation

### Objectives and changes

- Added read_string with destination capacity checks.
- Trimmed surrounding whitespace while preserving internal spaces.
- Rejected empty text and insufficient destination capacity.
- Added oversized-line rejection and recovery.
- Preserved the destination on failure and EOF.
- Added string tests to make test and make clean.
- Updated README, algorithm notes and project progress.

### Files created or modified

- include/input.h
- src/input.c
- tests/test_string.c
- Makefile
- .gitignore
- README.md
- docs/project_plan.md
- docs/algorithm.md
- docs/dev_log.md

### Tests completed

Integer, decimal and string tests passed.

String coverage includes valid text, whitespace trimming, empty
input, invalid destinations, capacity boundaries, oversized-line
recovery, a final line without a newline and EOF.

### Issues resolved

- Renamed text_string.c to test_string.c.
- Added the missing fgets call before inspecting the input buffer.

### Concepts learned

- size_t and stddef.h
- Pointer movement and subtraction
- Whitespace trimming
- String comparison using strcmp
- Copying bytes and adding the null terminator
- Reading input before inspecting buffer contents

### Financial concepts

No new financial concepts or formulas were introduced.

### Milestone review

Clean build, all three automated test programs, manual menu checks,
EOF handling and staged whitespace checks passed.
Milestone 2 — CLI and input validation completed.

### Next steps

Begin Milestone 3 — Core data structures.

### Release status

Unreleased. Phase 1 targets v0.1.0.

## Session 5 - Core data structures

### Phase and milestone

Phase 1 - Core Portfolio Management System
Milestone 3 - Core data structures

### Objective and changes

- Define Asset. Holding and Portfolio structures.
- Added equity, ETF and other asset categories.
- Selected whole-share quantities and int64_t prices in cents.
- Established USD as the base currency.
- Set fixed storage for 100 holdings.
- Added portfolio initialisation and reset behaviour.
- Added portfolio tests to the build and cleanup workflow.
- Updated design and testing documentation.

### Files created or modified

- include/asset.h
- include/holding.h
- include/portfolio.h
- src/portfolio.c
- tests/test_portfolio.c
- Makefile
- .gitignore
- README.md
- docs/project_plan.md
- docs/algorithm.md
- docs/dev_log.md

### Tests completed

- Existing integer, decimal and string tests passed.
- Portfolio initialisation tests passed.
- Resetting previously populated portfolio data passed.

### Issues resolved

Corrected currency, quantity and asset-category naming mismatches.

### Concepts learned

- Nested structures and fixed-size arrays
- Fixed-width integer types
- Boolean state flags
- Zero-initialisation using a compound literal
- Structure access through pointers
- Const pointers and static test helpers

### Financial concepts

Separated asset identity from ownership information.
Selected integer cents for stored prices and whole shares for quantities.
Valuation and overflow checks remain future work.

### Milestone review

Clean build, all four automated test programs and staged whitespace
checks passed. Milestone 3 — Core data structures completed.

### Next steps

Begin Milestone 4 — Portfolio and holding management.

### Release status

Unreleased. Phase 1 targets v0.1.0.

## Session 6 — Portfolio creation

### Phase and milestone

Phase 1 — Core Portfolio Management System
Milestone 4 — Portfolio and holding management

### Objectives and changes

- Added portfolio creation result statuses.
- Implemented name trimming and validation.
- Prevented replacement of an existing portfolio.
- Connected creation to the CLI.
- Changed the exit option to 2.
- Added automated creation tests.
- Updated documentation and numbered algorithm sections.

### Files created or modified

- include/portfolio.h
- src/portfolio.c
- src/main.c
- tests/test_portfolio.c
- README.md
- docs/project_plan.md
- docs/algorithm.md
- docs/dev_log.md

### Tests completed

- All four automated test programs passed.
- Creation tests covered invalid arguments, empty and oversized
  names, trimming, maximum name length and duplicate creation.
- Manual menu tests covered invalid names, successful creation,
  duplicate creation, unsupported choices and exit.
- EOF at the portfolio-name prompt exited cleanly.

### Concepts learned

- Separating application logic from terminal input
- Explicit result statuses
- Validation before changing state
- Preserving existing data on failure
- Switch-case scopes
- Constructing boundary test data with memset

### Financial concepts

Created a named USD portfolio with no holdings.
No valuation formulas were introduced.

### Remaining work

Add, search, display, update and remove holdings.
Implement holding validation and capacity checks.

### Release status

Unreleased. Phase 1 targets v0.1.0.
Milestone 4 remains in progress.

### Build output organisation

#### Changes

- Moved application and test executables into build/.
- Added automatic build-directory creation to the Makefile.
- Updated cleanup commands for the new executable locations.
- Organised .gitignore into build, compilation, macOS and editor rules.
- Retained ignore rules for legacy executable locations.
- Updated README build instructions and project structure.

#### Files modified

- Makefile
- .gitignore
- README.md
- docs/dev_log.md

## Session 7 — Adding holdings

### Phase and milestone

Phase 1 — Core Portfolio Management System
Milestone 4 — Portfolio and holding management

### Objectives and changes

- Added holding-addition result statuses and function declaration.
- Implemented bounded ticker validation and uppercase normalisation.
- Validated asset names, categories, quantities and prices.
- Trimmed surrounding whitespace from stored asset names.
- Rejected duplicate tickers and additions at full capacity.
- Preserved caller input by normalising a local copy.
- Added holding validation and capacity tests.
- Updated README, project progress and algorithm section 9.

### Files created or modified

- include/portfolio.h
- src/portfolio.c
- tests/test_portfolio.c
- README.md
- docs/project_plan.md
- docs/algorithm.md
- docs/dev_log.md

### Tests completed

All four test programs passed.

Holding coverage includes successful addition, text normalisation,
unchanged caller input, invalid arguments and fields, uncreated
portfolios, duplicate tickers, zero current prices, all 100 slots
and rejection beyond capacity.

### Issues resolved

- Restored the missing bounded ticker-length scan.
- Corrected trailing-name trimming to move name_end backwards.

### Concepts learned

- Bounded string validation
- ASCII ticker conventions
- Designated structure initialisers
- Validating before modifying state
- Case-insensitive duplicate detection through normalisation
- Generating test tickers with snprintf
- Capacity boundaries and failure-path testing

### Financial concepts

A holding represents ownership of an asset.
Tickers identify assets within the project's dataset.
Purchase prices must be positive; current prices may fall to zero.
Prices are stored in integer cents.

### Remaining work

- Safe monetary text conversion and CLI holding entry
- Holding search, display, update and removal
- Remaining Milestone 4 tests and review

### Release status

Unreleased. Phase 1 targets v0.1.0.
Milestone 4 remains in progress.

## Session 8 — Monetary input and CLI holding entry

### Phase and milestone

Phase 1 — Core Portfolio Management System
Milestone 4 — Portfolio and holding management

### Objectives and changes

- Added read_money to convert monetary text directly into int64_t cents.
- Added overflow checks before multiplication and addition.
- Added automated monetary input tests.
- Created cli.h and cli.c for terminal interaction.
- Moved portfolio-creation interaction from main into the CLI module.
- Connected holding entry to the menu.
- Updated menu options: 1 creates, 2 adds a holding, 3 exits.
- Updated README, project progress and algorithm sections 3, 9, 10 and 11.

### Files created or modified

- include/input.h
- src/input.c
- tests/test_money.c
- include/cli.h
- src/cli.c
- src/main.c
- Makefile
- README.md
- docs/project_plan.md
- docs/algorithm.md
- docs/dev_log.md

### Tests completed

All five automated test programs passed.

Monetary tests cover whole dollars, fractional digits, whitespace,
zero, INT64_MAX cents, overflow, invalid formats, oversized input
recovery and EOF.

Manual CLI checks passed for creation, successful holding addition,
duplicate rejection, invalid money, zero quantity, retry after
rejection, zero current price, exit and EOF during holding entry.

### Issues resolved

- Restored the optional decimal-point parsing block in read_money.
- Corrected cli_add_holding to propagate INPUT_END only when input ends.

### Concepts learned

- Exact monetary parsing without floating-point conversion
- Checking arithmetic bounds before performing operations
- Separating menu flow, CLI interaction and portfolio rules
- Propagating input statuses between functions
- Keeping partial entry local until validation succeeds

### Financial concepts

Monetary input supports up to two fractional digits.
Purchase prices must be positive; current prices may be zero.
Stored prices remain integer cents per share.

### Remaining work

- Holding search and display
- Holding updates and removal
- Remaining Milestone 4 tests and review
- Automated CLI integration tests

### Release status

Unreleased. Phase 1 targets v0.1.0.
Milestone 4 remains in progress.

### Version control

The tested implementation was committed and pushed as a checkpoint
before the documentation updates.

## Session 9 — Holding search and display

### Phase and milestone

Phase 1 — Core Portfolio Management System
Milestone 4 — Portfolio and holding management

### Objectives and changes

- Added case-insensitive holding lookup.
- Returned const pointers to portfolio-owned holdings.
- Added shared holding display and category-name helpers.
- Displayed prices directly from integer cents using PRId64.
- Connected holding display and search to the CLI.
- Changed Exit to menu option 5.
- Added lookup tests.
- Updated project progress and algorithm sections 3, 12 and 13.
- Reorganised README to remove repeated and outdated information.

### Files created or modified

- include/portfolio.h
- src/portfolio.c
- include/cli.h
- src/cli.c
- src/main.c
- tests/test_portfolio.c
- README.md
- docs/project_plan.md
- docs/algorithm.md
- docs/dev_log.md

### Tests completed

All five automated test programs passed.

Lookup tests covered matching, case normalisation, missing tickers,
invalid arguments, empty and uncreated portfolios, returned addresses
and preservation of portfolio and query data.

Manual checks covered search and display before creation, empty
portfolios, populated display, price formatting, matching and missing
tickers, invalid and empty search input, exit and EOF during search.

### Issues resolved

Corrected portfolio_finding_holding to portfolio_find_holding in
the header declaration and function definition.

### Concepts learned

- Returning pointers to existing structures
- Const access to portfolio-owned data
- Linear search
- Shared display helpers
- Portable int64_t formatting with inttypes.h and PRId64
- Formatting integer cents without floating-point conversion

### Financial concepts

Displayed stored per-share prices.
Valuation, allocation and profit/loss calculations remain future work.

### Remaining work

- Holding updates and removal
- Remaining Milestone 4 tests and review
- Automated CLI integration tests

### Release status

Unreleased. Phase 1 targets v0.1.0.
Milestone 4 remains in progress.

## Session 10 — Updating holdings

### Phase and milestone

Phase 1 — Core Portfolio Management System
Milestone 4 — Portfolio and holding management

### Objectives and changes

- Added PORTFOLIO_NOT_FOUND and portfolio_update_holding.
- Validated replacement quantities and prices before changing data.
- Preserved asset identity, other holdings and portfolio metadata.
- Added the CLI update flow with existing-value display.
- Kept replacement values local until entry completed.
- Changed Exit to menu option 6.
- Added automated update tests.
- Organised the Milestone 4 checklist.
- Documented updates in README and algorithm sections 3 and 14.

### Files created or modified

- include/portfolio.h
- src/portfolio.c
- include/cli.h
- src/cli.c
- src/main.c
- tests/test_portfolio.c
- README.md
- docs/project_plan.md
- docs/algorithm.md
- docs/dev_log.md

### Tests completed

All five automated test programs passed.

Update tests covered invalid arguments, uncreated and empty portfolios,
missing and invalid tickers, invalid quantities and prices,
mixed-case matching, successful updates and unchanged data on failure.

Manual CLI checks covered successful updates, zero current price,
missing holdings, rejected quantity and monetary input, preservation
of previous values and EOF at the quantity prompt.

### Concepts learned

- Mutable and const structure pointers
- Validation before modifying stored data
- Collecting replacement values before applying an update
- Linear time and constant extra-space complexity

### Financial concepts

Updates are manual corrections to the portfolio snapshot.
They are not buy/sell transactions and do not calculate realised
profit or automatically recompute average purchase prices.

### Session outcome

Holding updates were implemented, tested, committed and pushed.
Milestone 4 remained in progress.

### Documentation recovery

This entry and algorithm section 14 were restored during Session 11
after their absence was identified.

### Release status

Unreleased. Phase 1 targets v0.1.0.

## Session 11 — Removing holdings

### Phase and milestone

Phase 1 — Core Portfolio Management System
Milestone 4 — Portfolio and holding management

### Objectives and changes

- Implemented case-insensitive holding removal.
- Compacted the holdings array while preserving remaining order.
- Decreased the active count and cleared the unused final slot.
- Added CLI removal with explicit confirmation.
- Changed Exit to menu option 7.
- Added automated removal tests.
- Updated README, project progress and algorithm sections 3 and 15.
- Restored missing algorithm section 14 for holding updates.

### Files created or modified

- include/portfolio.h
- src/portfolio.c
- include/cli.h
- src/cli.c
- src/main.c
- tests/test_portfolio.c
- README.md
- docs/project_plan.md
- docs/algorithm.md
- docs/dev_log.md

### Tests completed

All five automated test programs passed.

Removal tests covered invalid arguments, uncreated and empty portfolios,
missing and invalid tickers, mixed-case matching, first, middle, last
and only-holding removal, cleared storage and reuse after removal.

Manual checks covered confirmation, cancellation, invalid confirmation,
remaining holdings, missing tickers, empty portfolios, re-adding a
holding and EOF at confirmation.

### Issues resolved

Corrected display_holdings to display_holding in the removal flow.

### Concepts learned

- Array compaction and structure assignment
- Clearing unused storage
- Maintaining active-count invariants
- Pointer identity after rearranging array elements
- Conditional output using the ternary operator

### Financial concepts

Removal deletes a holding from the portfolio snapshot.
It does not represent a sale or calculate realised profit.

### Milestone review

Portfolio creation, holding addition, search, display, updates and
removal are implemented.

All five automated test programs and manual CLI checks passed.
Milestone 4 — Portfolio and holding management completed.

Automated CLI integration tests remain planned for the testing milestone.

### Next steps

Begin Milestone 5 — Portfolio valuation.

### Release status

Unreleased. Phase 1 targets v0.1.0.

## Session 12 — Holding valuation

### Phase and milestone

Phase 1 — Core Portfolio Management System
Milestone 5 — Portfolio valuation

### Objectives and changes

- Created a separate valuation module.
- Added HoldingValuation and explicit calculation result statuses.
- Calculated holding market value, cost basis and unrealised P&L.
- Validated numeric inputs before calculation.
- Checked multiplication bounds before performing arithmetic.
- Preserved output values on failure.
- Added valuation tests and connected them to the Makefile.
- Updated README, the Milestone 5 checklist and algorithm section 16.

### Files created or modified

- include/valuation.h
- src/valuation.c
- tests/test_valuation.c
- Makefile
- README.md
- docs/project_plan.md
- docs/algorithm.md
- docs/dev_log.md

### Tests completed

All six automated test programs passed.

Valuation tests covered profitable, loss-making, unchanged-price
and zero-value holdings, invalid arguments and numeric inputs,
INT64_MAX values, multiplication boundaries, overflow and output
preservation on failure.

### Issues resolved

Saved the valuation test source so the compiler could find its
declarations and main function.

### Concepts learned

- Separating financial calculations from storage and CLI interaction
- Grouping calculation results in a structure
- Integer-cent arithmetic
- Checking overflow before multiplication
- Local calculations followed by a final output assignment
- Sentinel values and arithmetic boundary tests

### Financial concepts

Market value = quantity × current price.
Cost basis = quantity × average purchase price.
Unrealised P&L = market value − cost basis.

Calculations exclude fees, taxes, dividends and currency conversion.

### Remaining work

- Portfolio totals and accumulation overflow checks
- Percentage returns and allocation
- CLI valuation display
- Remaining Milestone 5 tests and review

### Release status

Unreleased. Phase 1 targets v0.1.0.
Milestone 5 remains in progress.

## Session 13 — Portfolio totals

### Phase and milestone

Phase 1 — Core Portfolio Management System
Milestone 5 — Portfolio valuation

### Objectives and changes

- Added PortfolioValuation and portfolio_calculate_valuation.
- Reused holding valuation for each active holding.
- Calculated total market value, cost basis and unrealised P&L.
- Checked accumulation bounds before adding values.
- Returned zero totals for a created, empty portfolio.
- Rejected uncreated portfolios and invalid holding counts.
- Preserved output on failure and left portfolio data unchanged.
- Organised valuation tests into helper functions outside main.
- Updated README, project progress and algorithm section 17.

### Files created or modified

- include/valuation.h
- src/valuation.c
- tests/test_valuation.c
- Makefile
- README.md
- docs/project_plan.md
- docs/algorithm.md
- docs/dev_log.md

### Tests completed

All six automated test programs passed.

Portfolio tests covered empty portfolios, mixed gains and losses,
zero market value, unchanged-price totals, invalid arguments,
invalid state, invalid holdings, multiplication overflow, exact
accumulation boundaries and accumulation overflow.

### Issues resolved

Replaced PORTFOLIO_NOT_CREATED with VALUATION_NOT_CREATED
to match the function's return enum.

### Concepts learned

- Reusing validated calculations
- Accumulating totals with checked integer addition
- Propagating failure statuses
- Preserving output until the full calculation succeeds
- Organising tests into focused helper functions

### Financial concepts

Portfolio market value and cost basis are sums of holding values.
Total unrealised P&L is total market value minus total cost basis.
An empty portfolio has zero monetary totals.

### Remaining work

- Percentage returns and allocation
- Division-by-zero handling for ratio calculations
- CLI valuation display
- Remaining Milestone 5 tests and review

### Release status

Unreleased. Phase 1 targets v0.1.0.
Milestone 5 remains in progress.

## Session 14 — Percentage returns and portfolio allocation

### Phase and milestone

Phase 1 — Core Portfolio Management System
Milestone 5 — Portfolio valuation

### Objectives and changes

- Added unrealised percentage-return calculation.
- Added holding allocation-weight calculation.
- Converted integer operands to double before division.
- Added explicit zero-denominator handling.
- Rejected invalid values and inconsistent long-only inputs.
- Preserved output values on failure.
- Added ratio tests using floating-point tolerances.
- Updated README, project progress and algorithm sections 18 and 19.

### Files created or modified

- include/valuation.h
- src/valuation.c
- tests/test_valuation.c
- README.md
- docs/project_plan.md
- docs/algorithm.md
- docs/dev_log.md

### Tests completed

All six automated test programs passed.

Return tests covered gains, losses, unchanged value, total loss,
gains above 100%, fractional results, large inputs, invalid inputs,
zero cost basis and output preservation.

Weight tests covered zero, partial and full allocation, fractional
results, large inputs, approximately unit-sum weights, invalid inputs,
zero portfolio value and output preservation.

### Concepts learned

- Floating-point division and integer-to-double conversion
- Absolute tolerance comparisons using fabs
- Explicit handling of undefined ratios
- Fractions versus percentages
- Preserving exact monetary inputs while calculating approximate ratios

### Financial concepts

Unrealised return percentage = P&L / cost basis × 100.
Holding weight = holding market value / portfolio market value.
Allocation percentage = weight × 100.

Returns describe the current holdings snapshot, not annualised or
historical performance. Allocation measures value concentration,
not risk contribution.

### Remaining work

- CLI valuation, return and allocation display
- Remaining Milestone 5 tests and review

### Release status

Unreleased. Phase 1 targets v0.1.0.
Milestone 5 remains in progress.

## Session 15 — CLI valuation report

### Phase and milestone

Phase 1 — Core Portfolio Management System
Milestone 5 — Portfolio valuation

### Objectives and changes

- Connected valuation calculations to a CLI report.
- Displayed holding values, P&L, returns and allocation.
- Displayed portfolio totals and unrealised return.
- Added signed integer-cent formatting.
- Displayed N/A for undefined ratios.
- Reported valuation overflow before printing financial results.
- Changed Exit to menu option 8.
- Updated README, project progress and algorithm sections 3 and 20.

### Files created or modified

- include/cli.h
- src/cli.c
- src/main.c
- Makefile
- README.md
- docs/project_plan.md
- docs/algorithm.md
- docs/dev_log.md

### Tests completed

All six automated test programs passed.

Manual report checks matched calculated values for a portfolio
containing both a gain and a loss.

Additional checks covered uncreated and empty portfolios, zero
market value, undefined allocation, a five-cent loss, total loss,
overflow reporting and exit.

### Issues resolved

Added src/valuation.c to the application build and valuation.h
to its header dependencies.

### Concepts learned

- Separating calculations from report presentation
- Portable signed monetary formatting
- Unsigned magnitude conversion
- Formatting percentages with two decimal places
- Presenting undefined ratios explicitly
- Linking implementation files into the application

### Financial concepts

Reports combine holding and portfolio valuations.
Unrealised returns describe current holdings against cost basis.
Allocation measures the share of current market value.
Rounded allocation percentages may not sum to exactly 100%.

### Milestone review

Holding and portfolio valuation, unrealised percentage returns,
allocation and CLI reporting are implemented.

All six automated test programs and manual report checks passed.
Milestone 5 — Portfolio valuation completed.

Automated CLI report tests remain planned for the testing milestone.

### Next steps

Review Milestone 6 — Portfolio display and reporting requirements
against the implemented report.

### Release status

Unreleased. Phase 1 targets v0.1.0.

## Session 16 — Portfolio display and reporting review

### Phase and milestone

Phase 1 — Core Portfolio Management System
Milestone 6 — Portfolio display and reporting

### Objectives and changes

- Reviewed report requirements against implemented functionality.
- Added category, quantity and per-share prices to the valuation report.
- Standardised report labels and corrected display typos.
- Reused the shared monetary formatter for added price fields.
- Added tests/test_report.sh for the successful CLI report flow.
- Made the application a dependency of make test.
- Updated README, the Milestone 6 checklist and algorithm section 20.

### Files created or modified

- src/cli.c
- tests/test_report.sh
- Makefile
- README.md
- docs/project_plan.md
- docs/algorithm.md
- docs/dev_log.md

### Tests completed

All six C test programs and the CLI report integration test passed.

The integration test creates a portfolio, adds a holding and verifies
report fields, exact monetary output, return percentage, allocation
and the portfolio totals heading.

The complete report was also verified manually.

### Concepts learned

- Reviewing requirements against existing features
- Shell scripts and POSIX sh
- Application-level integration testing
- Feeding scripted input through a pipe
- Checking complete literal output lines with grep
- Separating calculation tests from presentation tests

### Financial concepts

The complete report combines stored holding details with calculated
values, returns and allocation. No new financial formulas were added.

### Milestone review

All required holding details, valuation results, returns, allocation
and portfolio totals are displayed.

All six C test programs, the CLI report integration test and manual
report checks passed.

Milestone 6 — Portfolio display and reporting completed.
Additional CLI integration scenarios remain planned.

### Next steps

Begin Milestone 7 — CSV persistence.

### Release status

Unreleased. Phase 1 targets v0.1.0.

## Session 17 — CSV format and saving backend

### Phase and milestone

Phase 1 — Core Portfolio Management System
Milestone 7 — CSV persistence

### Objectives and changes

- Defined a versioned CSV format with portfolio metadata and holdings.
- Added a separate persistence module.
- Stored prices as integer cents and categories as readable text.
- Quoted text fields and escaped embedded quotation marks.
- Validated portfolio data before creating a file.
- Used exclusive creation to prevent overwriting existing files.
- Checked writing and closing results.
- Attempted cleanup of incomplete files after write failure.
- Added persistence tests using an isolated temporary directory.

### Files created or modified

- include/persistence.h
- src/persistence.c
- tests/test_persistence.c
- Makefile

### Tests completed

All seven C test programs and the CLI report test passed.

Persistence tests covered exact CSV contents, commas and quotes,
source-data preservation, overwrite protection, empty portfolios,
invalid arguments, invalid portfolio and holding data, and open errors.

Storage write and close failures were not simulated.

### Issues resolved

- Corrected the writer call to use write_portfolio_csv.
- Corrected the spelling of fclose.
- Returned true after successful save-time validation.
- Corrected the CSV header separator between name and category.

### Concepts learned

- FILE pointers, paths and file modes
- Exclusive file creation with wx
- CSV quoting and escaping
- Buffered output and close-time errors
- Reusing validation before saving
- Temporary directories for isolated file tests

### Session outcome

The tested backend was committed and pushed as checkpoint 7243cf0.
CLI saving was deferred; menu option 8 still exited.
This documentation entry was added at the start of Session 18.

### Release status

Unreleased. Phase 1 targets v0.1.0.
Milestone 7 remains in progress.

## Session 18 — CSV saving through the CLI

### Phase and milestone

Phase 1 — Core Portfolio Management System
Milestone 7 — CSV persistence

### Objectives and changes

- Connected CSV saving to the CLI.
- Added destination-path input and save-result messages.
- Changed Exit to menu option 9.
- Updated the report integration test for the new exit option.
- Added the deferred Session 17 development log.
- Organised the Milestone 7 checklist.
- Documented the CSV format and algorithm section 21.
- Updated README usage, limitations and test coverage.

### Files created or modified

- include/cli.h
- src/cli.c
- src/main.c
- tests/test_report.sh
- README.md
- docs/project_plan.md
- docs/algorithm.md
- docs/dev_log.md

### Tests completed

All seven C test programs and the CLI report test passed.

Manual checks verified creation of a CSV file, correct saved contents,
rejection of an existing destination, empty path input, missing
directories and EOF at the destination prompt.

### Concepts learned

- Connecting file operations to the CLI
- Relative destination paths
- Exclusive creation and overwrite protection
- Reporting persistence errors
- Keeping integration-test inputs aligned with menu changes

### Financial concepts

CSV files store portfolio metadata and holding source data.
Prices remain integer cents. Derived valuations are not saved.

### Remaining work

- CSV loading and format validation
- Safe replacement of active data after successful loading
- Round-trip and malformed-file tests
- Automated CLI save coverage
- Final Milestone 7 review

### Release status

Unreleased. Phase 1 targets v0.1.0.
Milestone 7 remains in progress.

## Session 19 — CSV loading and parsing

### Phase and milestone

Phase 1 — Core Portfolio Management System
Milestone 7 — CSV persistence

### Objectives and changes

- Added CSV record storage and explicit parser states.
- Parsed quoted fields, escaped quotes and embedded newlines.
- Supported LF, CRLF and final records without a newline.
- Added checked integer and category conversion.
- Validated format version, metadata and column headers.
- Reused holding validation for imported records.
- Built loaded data in a temporary portfolio.
- Replaced the destination only after parsing and closing succeeded.
- Added loading tests and updated algorithm section 22.
- Updated README and Milestone 7 progress.

### Files created or modified

- include/persistence.h
- src/persistence.c
- tests/test_persistence.c
- README.md
- docs/project_plan.md
- docs/algorithm.md
- docs/dev_log.md

### Tests completed

All seven C test programs and the CLI report test passed.

Loading tests covered round trips, escaped text, embedded newlines,
all categories, empty portfolios, CRLF, missing final newline,
invalid arguments, missing files, malformed records, invalid values,
duplicates, capacity and field-length limits.

Failed loads preserved the existing portfolio.
Actual stream read and close failures were not simulated.

### Issues resolved

- Corrected assignment and comparison operators.
- Corrected fgetc spelling and category assignment.
- Added the missing parsing-result check before destination replacement.
- Corrected the holding-record success condition.
- Matched lowercase portfolio metadata to the saved format.
- Made intentional duplicate-fixture string concatenation explicit.

### Concepts learned

- State-machine parsing
- Bounded field storage
- Strict integer conversion
- Syntax validation versus portfolio-data validation
- Temporary-state loading and replacement on success
- Round-trip, malformed-input and boundary testing

### Financial concepts

Loaded prices remain exact integer cents.
Derived valuations are recalculated rather than stored in CSV.

### Remaining work

- CLI loading with replacement confirmation
- Automated CLI persistence coverage
- Final Milestone 7 review

### Release status

Unreleased. Phase 1 targets v0.1.0.
Milestone 7 remains in progress.
CLI menu option 9 still exits.

## Session 20 — CLI loading and replacement confirmation

### Phase and milestone

Phase 1 — Core Portfolio Management System
Milestone 7 — CSV persistence

### Objectives and changes

- Connected CSV loading to the CLI.
- Loaded source files into local storage before replacement.
- Required confirmation before replacing an active portfolio.
- Preserved active data on failure, cancellation, invalid confirmation
  and EOF.
- Changed Exit to menu option 10.
- Updated the report integration test's exit choice.
- Added automated CLI persistence coverage.
- Updated README, project progress and algorithm sections 3, 22 and 23.

### Files created or modified

- include/cli.h
- src/cli.c
- src/main.c
- tests/test_report.sh
- tests/test_cli_persistence.sh
- Makefile
- README.md
- docs/project_plan.md
- docs/algorithm.md
- docs/dev_log.md

### Tests completed

All seven C test programs and both CLI integration scripts passed.

Automated CLI checks covered saving, overwrite rejection, loading in
a new process, replacement cancellation and confirmed replacement.

Manual checks covered loaded holdings and valuation, missing files,
invalid confirmation, preservation of active data and EOF at the
replacement prompt.

### Concepts learned

- Separating file validation from user confirmation
- Delaying active-state replacement until approval
- Cross-process persistence testing
- Isolating generated files in temporary directories
- Keeping scripted menu inputs aligned with application changes

### Financial concepts

Loading restores portfolio source data.
Valuations are recalculated from the imported holdings and prices.
Changes are not autosaved before replacement.

### Milestone review

Versioned CSV saving and loading, validation, overwrite protection
and confirmed CLI replacement are implemented.

All seven C test programs, both CLI integration scripts and manual
persistence checks passed.

Milestone 7 — CSV persistence completed.
Simulated stream failures and additional CLI error-path coverage
remain testing improvements.

### Next steps

Begin Milestone 8 — Testing and coverage review.

### Release status

Unreleased. Phase 1 targets v0.1.0.
Milestone 7 remains in progress.

## Session 21 — Testing and coverage review

### Phase and milestone

Phase 1 — Core Portfolio Management System
Milestone 8 — Testing

### Objectives and changes

- Reviewed existing function tests and CLI integration coverage.
- Added CLI missing-file and malformed-file checks.
- Verified failed loading does not request replacement confirmation.
- Tested invalid confirmation with a populated active portfolio.
- Verified preserved data through a newly saved CSV.
- Added EOF coverage at replacement confirmation.
- Checked report totals independently from holding output.
- Added report checks for sub-dollar losses and undefined allocation.
- Corrected the EOF exit-message spelling.
- Documented test dependencies, runtime checks and coverage limits.

### Files created or modified

- tests/test_cli_persistence.sh
- tests/test_report.sh
- src/main.c
- README.md
- docs/project_plan.md
- docs/dev_log.md

### Verification completed

All seven C test programs and both CLI integration scripts passed.

The full suite passed with AddressSanitizer and
UndefinedBehaviorSanitizer enabled, without diagnostics.

The normal build was restored and all tests passed again.

### Issues resolved

The EOF integration test exposed RiskEnghine in the application exit
message. Corrected it to RiskEngine.

### Concepts learned

- Testing failure paths through the full application
- Checking that inappropriate prompts are absent
- Verifying preserved data through saved output
- Isolating report totals when checking output
- Runtime checks for memory errors and undefined behaviour
- Distinguishing tested scenarios from measured coverage percentages

### Coverage limits

No numerical line or branch coverage percentage was measured.
Actual storage write failures and stream read/close failures were
not simulated. Some CLI interactions remain manually verified.
Sanitizer results apply only to exercised paths.

### Financial concepts

No new formulas were introduced. Tests strengthened verification of
portfolio totals, small losses and undefined allocation.

### Milestone review

Function tests, CLI integration tests and documented manual checks
cover the implemented Phase 1 features.

All seven C test programs and both CLI scripts passed in sanitizer
and normal builds. Remaining coverage limits are documented.

Milestone 8 — Testing completed.

### Next steps

Begin Milestone 9 — Refactoring and documentation.

### Release status

Unreleased. Phase 1 targets v0.1.0.

## Session 22 — Refactoring and documentation review

### Phase and milestone

Phase 1 — Core Portfolio Management System
Milestone 9 — Refactoring and documentation

### Objectives and changes

- Reused print_money in the stored-holding display.
- Moved the helper before its caller.
- Corrected public-header comment typos.
- Documented input-reader requirements and failure behaviour.
- Documented portfolio invariants and lookup-pointer lifetime.
- Clarified valuation output preservation and zero denominators.
- Corrected Makefile recipe indentation.
- Updated README status, module descriptions and test information.
- Updated algorithm section 13.

### Files created or modified

- src/cli.c
- include/cli.h
- include/input.h
- include/portfolio.h
- include/valuation.h
- Makefile
- README.md
- docs/project_plan.md
- docs/algorithm.md
- docs/dev_log.md

### Review findings

Module responsibilities remain separated between input, portfolio
management, valuation, persistence and CLI interaction.

Persistence functions close their opened streams.
Application data uses fixed-size storage without heap allocation.

Public structures require callers to preserve documented invariants.
Input readers require text without embedded null bytes.
Remaining limitations and test-coverage boundaries are documented.

### Verification

A clean application build, all seven C test programs and both CLI
integration scripts passed without compiler warnings.
Whitespace checks passed.

Milestone 9 — Refactoring and documentation completed.

### Next steps

Begin Milestone 10 — Phase 1 release verification.

### Concepts learned

- Refactoring without changing observable behaviour
- Reusing presentation helpers
- Public function contracts and caller responsibilities
- Portfolio invariants and pointer lifetime
- Keeping documentation aligned with implemented behaviour

### Financial concepts

No financial formulas or calculation rules changed.

### Release status

Milestone 9 completed. The v0.1.0 release remains unpublished.

## Session 23 — Phase 1 release verification

### Phase and milestone

Phase 1 — Core Portfolio Management System
Milestone 10 — Phase 1 release

### Changes and preparation

- Reorganised README for the first release.
- Verified Markdown preview and documented usage.
- Built committed sources in an isolated temporary directory.
- Ran all seven C test programs and both CLI integration scripts.
- Verified the README example and expected valuation results.
- Prepared v0.1.0 release notes.
- Reviewed Phase 1 functionality, documentation and reproducibility.

### Files created or modified

- README.md
- docs/project_plan.md
- docs/release_notes.md
- docs/dev_log.md

### Verification

The clean-source build and full test suite passed.
The documented example produced the expected monetary totals,
return and allocation.

### Release status

The annotated v0.1.0 tag was created, pushed and verified.
Phase 1 — Core Portfolio Management completed.