# RiskEngine - Algorithm

This document descriobes implemented program logic.
New algorithm will be added as features are developed.

## Application Startup

### Objective

Display the applciation name and current development phase.

### Input

None.

### Output

RiskEngine - Portfolio Risk Analysis and Management
Phase 1: Core Portfolio Management

### Algorithm

1. Start execution in main.
2. Print the application name.
3. Print the current development phase.
4. Return 0 to indicate successful completion.

### Edge cases

No user input or portfolio data is processed at this stage.

### Complexity

Time: 0(1).
Space: 0(1).

## Integer input validation

### Objective

Read one integer safely, rejecting invalid input without changing
the caller's stored value.

### Input

- An optional prompt
- A pointer to a valid int variable
- One line from standard input

### Output

- INPUT_OK: a valid integer was stored.
- INPUT_INVALID: the input was rejected.
- INPUT_END: no line could be read.

### Algorithm

1. Display and flush the prompt if supplied.
2. Read input into a fixed-size buffer using fgets.
3. Return INPUT_END if fgets returns NULL.
4. If no newline is present and EOF has not been detected,
   discard the rest of the line and return INPUT_INVALID.
5. Reset errno and convert the text using strtol in base 10.
6. Reject input if no digits were converted.
7. Reject conversion overflow or a value outside the int range.
8. Skip whitespace after the converted number.
9. Reject any remaining non-whitespace characters.
10. Store the validated value and return INPUT_OK.

### Edge cases

- Empty and whitespace-only input
- Non-numeric input and trailing characters
- Positive and negative integer boundaries
- Values outside the int and long ranges
- Oversized lines
- End-of-file without a final newline
- Recovery after rejected input

### Assumptions and limitations

- The output pointer must refer to a valid int variable.
- The buffer holds 127 characters plus the string terminator.
- A line that fills the buffer without a newline is rejected
  unless EOF has already been detected.
- INPUT_END currently covers both EOF and stream read errors.
- Embedded null bytes are outside the supported text-input format.

### Complexity

Time: O(n), where n is the number of characters read or discarded.

Extra space: O(1), because the buffer has a fixed size.

### Validation

Automated tests verify valid input, rejected input, numeric boundaries,
oversized-line recovery and EOF. Manual tests verify menu integration.

## Main menu

### Objective

Repeat the menu until the user selects Exit or input ends.

### Algorithm

1. Display the menu.
2. Read a choice using read_int.
3. Exit cleanly if input ends.
4. Display an error and repeat if input is invalid.
5. Exit when the choice is 1.
6. Reject unsupported choices and repeat.

## Decimal input validation
  
### Objective

 Read a finite double without changing the caller's value on failure.

 ### Input

 An optional prompt, a valid double pointer and standard input.

 ### Output

 INPUT_OK, INPUT_INVALID, INPUT_END.

 ### Algorithm

1. Display and flush the optional prompt.
2. Read a line into a fixed-size buffer.
3. Return INPUT_END if no line can be read.
4. Reject oversized input and discard the remaining line.
5. Reset errno and convert using strtod.
6. Reject missing numbers, ERANGE, NaN and infinity.
7. Skip trailing whitespace.
8. Reject remaining non-whitespace characters.
9. Store the result and return INPUT_OK.

### Assumptions and limitations

- The output pointer must refer to a valid double.
- Conversion follows strtod syntax, including scientific and
  hexadecimal floating-point notation.
- Negative values and zero are permitted; price rules are separate.
- Floating-point values have limited precision.
- The buffer and EOF handling follow the integer reader.
- INPUT_END covers both EOF and read errors.
- Embedded null bytes are outside the supported text-input format.

### Complexity

Time: O(n), including characters discarded from oversized input.
Extra space: O(1), using a fixed-size buffer.

### Validation

Automated tests cover decimals, negative values, whitespace,
scientific notation, invalid text, trailing characters, empty input,
NaN, infinity, overflow, underflow, oversized-line recovery, EOF
and preservation of the previous value on failure.

## String input validation

### Objective

Read non-empty text, trim surrounding whitespace and preserve the
destination on failure.

### Input

An optional prompt, a destination array and its capacity in bytes.

### Output

INPUT_OK, INPUT_INVALID or INPUT_END.

### Algorithm

1. Reject a null destination or capacity below two bytes.
2. Display and flush the optional prompt.
3. Read a line into a fixed-size buffer.
4. Return INPUT_END if no line can be read.
5. Reject oversized input and discard the remaining line.
6. Advance the start pointer past leading whitespace.
7. Move the end pointer backwards past trailing whitespace.
8. Calculate the trimmed length.
9. Reject empty text or insufficient destination capacity.
10. Copy the text, append a null terminator and return INPUT_OK.

### Assumptions and limitations

- Capacity must accurately describe the destination array.
- Capacity and length are measured in bytes.
- Internal whitespace is preserved.
- The input buffer holds 127 bytes plus a null terminator.
- Full-buffer lines without a newline are rejected unless EOF
  has already been detected.
- INPUT_END covers both EOF and read errors.
- Embedded null bytes are outside the supported text-input format.
- Ticker-specific validation is handled separately.

### Complexity

Time: O(n), including reading and discarding input.
Extra space: O(1), using a fixed-size buffer.

### Validation

Automated tests cover trimming, empty input, invalid destinations,
capacity boundaries, oversized-line recovery, final input without
a newline, EOF and preservation of the previous value on failure.

## Portfolio data model

- Asset contains a ticker, display name and category.
- Holding embeds an Asset, whole-share quantity, average purchase
  price in cents and current price in cents.
- Portfolio contains a name, base currency, fixed holding array,
  active holding count and creation flag.

### Design conventions

- Tickers will be normalised to uppercase and unique per portfolio.
- Ticker capacity: 15 bytes plus the null terminator.
- Asset and portfolio name capacity: 63 bytes plus the terminator.
- Portfolio capacity: 100 holdings.
- Active holdings occupy indices zero through holding_count minus one.
- Phase 1 uses USD and whole-share, long-only positions.
- Prices use int64_t cents.
- Holding-management functions will enforce quantity and price rules.
- Arithmetic overflow checks will be added with valuation.
- Average purchase prices are initially limited to whole cents.

## Portfolio initialisation

### Objective

Reset a valid Portfolio object to an empty, uncreated state.

### Input

A pointer to a valid Portfolio object.

### Output

An empty name, zero holdings, USD base currency and is_created false.

### Algorithm

1. Assign a zero-initialised Portfolio value to the object.
2. Explicitly set the base currency to USD.
3. Explicitly mark the portfolio as uncreated.

### Assumptions and limitations

- The pointer must refer to a valid Portfolio.
- Initialisation clears any previously stored data.
- An uncreated portfolio differs from a created portfolio with
  no holdings.

### Complexity

Time: O(H), where H is the allocated holding capacity.
With the fixed capacity of 100, this is constant relative to the
number of active holdings.

The initialisation expression uses a fixed-size temporary value;
no dynamic allocation is required.

### Validation

Automated tests verify initial state and resetting a portfolio
that previously contained a name and holding.