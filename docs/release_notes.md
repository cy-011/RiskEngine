# RiskEngine — Release Notes

## v0.1.0 — Core Portfolio Management

Status: Prepared for release; tag publication pending.

### Overview

The first standalone RiskEngine release provides a C command-line
application for managing and valuing one USD investment portfolio.

### Features

- Portfolio creation and validated holding management.
- Case-insensitive ticker search and duplicate rejection.
- Holding updates and confirmed removal.
- Holding and portfolio market value, cost basis and unrealised P&L.
- Unrealised percentage returns and allocation weights.
- Complete CLI valuation reporting.
- Versioned CSV saving and loading.
- Overwrite protection and confirmed active-portfolio replacement.
- Preservation of existing data when operations fail.

### Engineering and validation

- Modular input, portfolio, valuation, persistence and CLI code.
- Integer-cent monetary storage and checked arithmetic.
- Seven automated C test programs and two CLI integration scripts.
- Successful AddressSanitizer and UndefinedBehaviorSanitizer runs.
- Successful clean-source build and test verification on macOS
  with Apple Silicon.

### Constraints

- One USD portfolio with up to 100 long-only, whole-share holdings.
- Manually entered prices in whole cents.
- No transaction ledger or realised profit calculation.
- No fees, taxes, dividends or currency conversion.
- No autosave, live prices or historical analytics.
- Fixed-size text buffers and paths.
- Ratios use approximate double arithmetic.

### Testing limits

No numerical line or branch coverage percentage was measured.
Storage write failures and stream read/close failures were not simulated.
Some CLI scenarios remain manually verified.
Sanitizer results apply only to exercised paths.

### Next planned phase

Phase 2 — Historical market-data processing in Python.

Phases 1–3 remain the initial project scope.
Further extensions are optional.