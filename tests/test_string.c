#include <assert.h>
#include <stdio.h>
#include <string.h>

#include "input.h"

int main(void) {
    char value[16] = "unchanged";

    /* Invalid destinations must be rejected without reading input. */
    assert(read_string(NULL, NULL, sizeof(value)) == INPUT_INVALID);
    assert(read_string(NULL, value, 0) == INPUT_INVALID);
    assert(read_string(NULL, value, 1) == INPUT_INVALID);
    assert(strcmp(value, "unchanged") == 0);

    /* Accept ordinary text. */
    assert(read_string(NULL, value, sizeof(value)) == INPUT_OK);
    assert(strcmp(value, "AAPL") == 0);

    /* Trim surrounding whitespace and preserve internal spaces. */
    assert(read_string(NULL, value, sizeof(value)) == INPUT_OK);
    assert(strcmp(value, "Apple Fund") == 0);

    /* Reject an empty line. */
    assert(read_string(NULL, value, sizeof(value)) == INPUT_INVALID);
    assert(strcmp(value, "Apple Fund") == 0);

    /* Reject whitespace-only input. */
    assert(read_string(NULL, value, sizeof(value)) == INPUT_INVALID);
    assert(strcmp(value, "Apple Fund") == 0);

    /* Accept exactly 15 characters plus the terminator. */
    assert(read_string(NULL, value, sizeof(value)) == INPUT_OK);
    assert(strcmp(value, "123456789012345") == 0);

    /* Reject 16 characters: there is no room for the terminator. */
    assert(read_string(NULL, value, sizeof(value)) == INPUT_INVALID);
    assert(strcmp(value, "123456789012345") == 0);

    /* Reject a line larger than the input buffer. */
    assert(read_string(NULL, value, sizeof(value)) == INPUT_INVALID);
    assert(strcmp(value, "123456789012345") == 0);

    /* Confirm recovery after oversized input. */
    assert(read_string(NULL, value, sizeof(value)) == INPUT_OK);
    assert(strcmp(value, "TSLA") == 0);

    /* Accept a final line without a newline. */
    assert(read_string(NULL, value, sizeof(value)) == INPUT_OK);
    assert(strcmp(value, "BTC") == 0);

    /* EOF must preserve the previous string. */
    assert(read_string(NULL, value, sizeof(value)) == INPUT_END);
    assert(strcmp(value, "BTC") == 0);

    printf("String input tests passed.\n");

    return 0;
}