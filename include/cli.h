#ifndef CLI_H
#define CLI_H

#include "input.h"
#include "portfolio.h"

// Prompt for a portfolio name, attempt creation and display the result.
// Result INPUT_END if input ends during entry.
InputResult cli_create_portfolio(Portfolio *portfolio);

// Prompt for a holding, atremp addtion and display the result.
// Return INPUT_END if input ends during entry.
InputResult cli_add_holding(Portfolio *portfolio);

#endif