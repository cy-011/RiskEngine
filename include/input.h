#ifndef INPUT_H
#define INPUT_H

typedef enum
{
    INPUT_OK,
    INPUT_INVALID,
    INPUT_END
} InputResult;

InputResult read_int(const char *prompt, int *value);

#endif