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