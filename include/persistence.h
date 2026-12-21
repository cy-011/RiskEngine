#ifndef PERSISTENCE_H
#define PERSISTENCE_H

#include "portfolio.h"

typedef enum
{
    PERSISTENCE_OK,
    PERSISTENCE_INVALID_ARGUMENT,
    PERSISTENCE_NOT_CREATED,
    PERSISTENCE_INVALID_DATA,
    PERSISTENCE_OPEN_ERROR,
    PERSISTENCE_WRITE_ERROR
} PersistenceResult;

// Save portfolio source data without modifying the portfolio.
// Return an explicit status for validation and file errors.
PersistenceResult portfolio_save_csv(
    const Portfolio *portfolio,
    const char *path
);

#endif