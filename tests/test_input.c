#include <assert.h>
#include <limits.h>
#include <stdio.h>

#include "input.h"

int main(void) {
    int value = 0;

        /* Accept a valid integer. */
    assert(read_int(NULL, &value) == INPUT_OK);
    assert(value == 42);

    /* Accept surrounding whitespace and a negative integer. */
    assert(read_int(NULL, &value) == INPUT_OK);
    assert(value == -7);

    /* Reject letters without changing the stored value. */
    assert(read_int(NULL, &value) == INPUT_INVALID);
    assert(value == -7);

    /* Reject trailing characters. */
    assert(read_int(NULL, &value) == INPUT_INVALID);
    assert(value == -7);

    /* Reject an empty line. */
    assert(read_int(NULL, &value) == INPUT_INVALID);
    assert(value == -7);

        /* Accept the largest int value. */
    assert(read_int(NULL, &value) == INPUT_OK);
    assert(value == INT_MAX);

    /* Accept the smallest int value. */
    assert(read_int(NULL, &value) == INPUT_OK);
    assert(value == INT_MIN);

    /* Reject a number above the int range. */
    assert(read_int(NULL, &value) == INPUT_INVALID);
    assert(value == INT_MIN);

    /* Reject a number below the int range. */
    assert(read_int(NULL, &value) == INPUT_INVALID);
    assert(value == INT_MIN);

    /* Reject a number that also exceeds the long range. */
    assert(read_int(NULL, &value) == INPUT_INVALID);
    assert(value == INT_MIN);

        /* Reject an oversized line without changing the stored value. */
    assert(read_int(NULL, &value) == INPUT_INVALID);
    assert(value == INT_MIN);

    /* Confirm the next line is read correctly. */
    assert(read_int(NULL, &value) == INPUT_OK);
    assert(value == 1);

    /* Report the end of input. */
    assert(read_int(NULL, &value) == INPUT_END);
    assert(value == 1);

    printf("Input tests passed.\n");

    return 0;
}