#include <assert.h>
#include <stdint.h>
#include <stdio.h>

#include "input.h"

int main(void)
{
    int64_t value = -1;

    /* A null destination must be rejected without consuming input. */
    assert(read_money(NULL, NULL) == INPUT_INVALID);

    /* Check whole dollars, fractional digits, whitespace and zero. */
    const int64_t expected[] = {
        15000, 15050, 15005, 50, 0, INT64_MAX
    };

    for (size_t i = 0; i < sizeof(expected) / sizeof(expected[0]); i++)
    {
        assert(read_money(NULL, &value) == INPUT_OK);
        assert(value == expected[i]);
    }

    /* Each invalid line must leave the previous value unchanged. */
    for (int i = 0; i < 12; i++)
    {
        assert(read_money(NULL, &value) == INPUT_INVALID);
        assert(value == INT64_MAX);
    }

    /* Confirm recovery after the oversized input line. */
    assert(read_money(NULL, &value) == INPUT_OK);
    assert(value == 250);

    /* EOF must also preserve the stored value. */
    assert(read_money(NULL, &value) == INPUT_END);
    assert(value == 250);

    printf("Money input tests passed.\n");

    return 0;
}