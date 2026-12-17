#include <assert.h>
#include <stdio.h>

#include "input.h"

int main(void) {
    double value = 0.0;

    // Accept an ordinary decimal.
    assert(read_double(NULL, &value) == INPUT_OK);
    assert(value == 125.5);

    // Accept whitespace and a negative value.
    assert(read_double(NULL, &value) == INPUT_OK);
    assert(value == -7.25);

    // Accept scientific notation.
    assert(read_double(NULL, &value) == INPUT_OK);
    assert(value == 1000.0);

    // Reject invalid text without changing the previous value.
    assert(read_double(NULL, &value) == INPUT_INVALID);
    assert(value == 1000.0);

    // Reject trailing letters.
    assert(read_double(NULL, &value) == INPUT_INVALID);
    assert(value == 1000.0);

    // Reject an empty line.
    assert(read_double(NULL, &value) == INPUT_INVALID);
    assert(value == 1000.0);

    // Reject NaN.
    assert(read_double(NULL, &value) == INPUT_INVALID);
    assert(value == 1000.0);

    // Reject infinity.
    assert(read_double(NULL, &value) == INPUT_INVALID);
    assert(value == 1000.0);

    // Reject overflow.
    assert(read_double(NULL, &value) == INPUT_INVALID);
    assert(value == 1000.0);

    // Reject underflow outside the supported range.
    assert(read_double(NULL, &value) == INPUT_INVALID);
    assert(value == 1000.0);

    // Reject oversized input without changing the previous value.
    assert(read_double(NULL, &value) == INPUT_INVALID);
    assert(value == 1000.0);

    // Read the next line correctly after rejecting oversized input.
    assert(read_double(NULL, &value) == INPUT_OK);
    assert(value == 2.5);

    // Report EOF without changing the previous value.
    assert(read_double(NULL, &value) == INPUT_END);
    assert(value == 2.5);

    printf("Decimal input test passed.\n");

    return 0;
}