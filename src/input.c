#include "input.h"

#include <ctype.h>
#include <errno.h>
#include <limits.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

InputResult read_int(const char *prompt, int *value)
{
    char buffer[128];

    if (prompt != NULL)
    {
        printf("%s", prompt);
        // Ensure the prompt is displayed before waiting for input.
        fflush(stdout);
    }

    if (fgets(buffer, sizeof(buffer), stdin) == NULL)
    {
        return INPUT_END;
    }

    // Reject a line without a newline unless end-of-file was reached.
    if (strchr(buffer, '\n') == NULL && !feof(stdin))
    {
        int ch;

        // Discard the rest of the line before reading another input.
        while ((ch = getchar()) != '\n' && ch != EOF)
        {
        }

        return INPUT_INVALID;
    }

    char *end;
    errno = 0;

    // Convert the input to a base-10 integer and reord where conversion stops.
    long parsed = strtol(buffer, &end, 10);

    // Reject input with no number of a value outside the int range.
    if (end == buffer || errno == ERANGE ||
    parsed < INT_MIN || parsed > INT_MAX)
    {
        return INPUT_INVALID;
    }

    // Skip whitespace after the number, including the newline.
    while (isspace((unsigned char)*end))
    {
        end++;
    }

    // Reject any remaining characteres, such as "abc" in "12abc".
    if (*end !='\0')
    {
        return INPUT_INVALID;
    }

    // Store the validated number in the caller's variable.
    *value = (int)parsed;

    return INPUT_OK;
}

InputResult read_double(const char *prompt, double *value)
{
    char buffer[128];

    if (prompt != NULL)
    {
        printf("%s", prompt);

        // Ensure the prompt appears before waiting for input.
        fflush(stdout);
    }

    if (fgets(buffer, sizeof(buffer), stdin) == NULL)
    {
        return INPUT_END;
    }

    // Reject an incomplete line unless EOF was detected.
    if (strchr(buffer, '\n') == NULL && !feof(stdin))
    {
        int ch;

        // Discard remaining characters to protect the next input.
        while ((ch = getchar()) != '\n' && ch != EOF)
        {
        }

        return INPUT_INVALID;
    }

    char *end;
    errno = 0;

    // Convert the text and record where conversion stops.
    double parsed = strtod(buffer, &end);

    // Reject missing numbers, range errors, NaN and inifnity.
    if (end == buffer || errno == ERANGE || !isfinite(parsed))
    {
        return INPUT_INVALID;
    }

    // Allow whitespace after the number.
    while (isspace((unsigned char)*end))
    {
        end++;
    }

    // Reject remaining characters such as "abc" in "12.5abc".
    if (*end != '\0')
    {
        return INPUT_INVALID;
    }

    // Update the caller's variable only after validation succeeds.
    *value = parsed;

    return INPUT_OK;
}

InputResult read_string(const char *prompt, char *value, size_t capacity)
{
    char buffer[128];

    // A valid destination needs room for text and its terminator.
    if (value == NULL || capacity < 2)
    {
        return INPUT_INVALID;
    }

    if (prompt != NULL)
    {
        printf("%s", prompt);
        fflush(stdout);
    }

    /* Read a line before inspecting the buffer. */
    if (fgets(buffer, sizeof(buffer), stdin) == NULL)
    {
        return INPUT_END;
    }

    // Reject an incomplete line unless EOF was detected.
    if (strchr(buffer, '\n') == NULL && !feof(stdin))
    {
        int ch;

        // Discard the remaining line before the next input.
        while ((ch = getchar()) != '\n' && ch != EOF)
        {
        }

        return INPUT_INVALID;
    }

    // Move past whitespace at the beginning.
    char *start = buffer;

    while (isspace((unsigned char)*start))
    {
        start++;
    }

    // Locate the end of the remaining text.
    char *end = start + strlen(start);

    // Move backwards past whitespace at the end.
    while (end > start && isspace((unsigned char)*(end - 1)))
    {
        end--;
    }

    size_t length = (size_t)(end - start);

    // Reject empty text or text that cannot fit with its terminator.
    if (length == 0 || length >= capacity)
    {
        return INPUT_INVALID;
    }

    // Copy only after every check passes.
    memcpy(value, start, length);
    value[length] = '\0';

    return INPUT_OK;
}