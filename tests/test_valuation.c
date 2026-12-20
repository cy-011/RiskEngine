#include <assert.h>
#include <stdint.h>
#include <stdio.h>

#include "valuation.h"

int main(void)
{
    Holding holding = {
        .quantity = 10,
        .average_purchase_price_cents = 15000,
        .current_price_cents = 16500
    };

    HoldingValuation valuation = {0};

    /* A profitable holding: USD 1,650 value and USD 1,500 cost. */
    assert(holding_calculate_valuation(&holding, &valuation) ==
           VALUATION_OK);
    assert(valuation.market_value_cents == 165000);
    assert(valuation.cost_basis_cents == 150000);
    assert(valuation.unrealised_pnl_cents == 15000);

    /* Falling prices produce an unrealised loss. */
    holding.current_price_cents = 14000;

    assert(holding_calculate_valuation(&holding, &valuation) ==
           VALUATION_OK);
    assert(valuation.market_value_cents == 140000);
    assert(valuation.cost_basis_cents == 150000);
    assert(valuation.unrealised_pnl_cents == -10000);

    /* An unchanged price produces zero profit or loss. */
    holding.current_price_cents = 15000;

    assert(holding_calculate_valuation(&holding, &valuation) ==
           VALUATION_OK);
    assert(valuation.unrealised_pnl_cents == 0);

    /* A worthless asset has zero value and loses its full cost basis. */
    holding.current_price_cents = 0;

    assert(holding_calculate_valuation(&holding, &valuation) ==
           VALUATION_OK);
    assert(valuation.market_value_cents == 0);
    assert(valuation.cost_basis_cents == 150000);
    assert(valuation.unrealised_pnl_cents == -150000);

    /* One share can use the maximum representable price. */
    holding.quantity = 1;
    holding.average_purchase_price_cents = INT64_MAX;
    holding.current_price_cents = INT64_MAX;

    assert(holding_calculate_valuation(&holding, &valuation) ==
           VALUATION_OK);
    assert(valuation.market_value_cents == INT64_MAX);
    assert(valuation.cost_basis_cents == INT64_MAX);
    assert(valuation.unrealised_pnl_cents == 0);

        /* Accept multiplication just below the int64_t limit. */
    holding.quantity = 2;
    holding.average_purchase_price_cents = INT64_MAX / 2;
    holding.current_price_cents = INT64_MAX / 2;

    assert(holding_calculate_valuation(&holding, &valuation) ==
           VALUATION_OK);
    assert(valuation.market_value_cents == INT64_MAX - 1);
    assert(valuation.cost_basis_cents == INT64_MAX - 1);
    assert(valuation.unrealised_pnl_cents == 0);

    /* One cent more per share must be rejected before multiplication. */
    holding.current_price_cents = INT64_MAX / 2 + 1;

    assert(holding_calculate_valuation(&holding, &valuation) ==
           VALUATION_OVERFLOW);
    assert(valuation.market_value_cents == INT64_MAX - 1);
    assert(valuation.cost_basis_cents == INT64_MAX - 1);
    assert(valuation.unrealised_pnl_cents == 0);

    /* Restore the setup expected by the following overflow tests. */
    holding.quantity = 1;
    holding.average_purchase_price_cents = INT64_MAX;
    holding.current_price_cents = INT64_MAX;

    /* Sentinel values let us detect unwanted writes on failure. */
    valuation = (HoldingValuation){
        .market_value_cents = 111,
        .cost_basis_cents = 222,
        .unrealised_pnl_cents = -111
    };

    assert(holding_calculate_valuation(NULL, &valuation) ==
           VALUATION_INVALID_ARGUMENT);
    assert(holding_calculate_valuation(&holding, NULL) ==
           VALUATION_INVALID_ARGUMENT);

    /* Two shares at INT64_MAX cents would overflow. */
    holding.quantity = 2;

    assert(holding_calculate_valuation(&holding, &valuation) ==
           VALUATION_OVERFLOW);

    /* Check overflow of market value independently. */
    holding.average_purchase_price_cents = 100;

    assert(holding_calculate_valuation(&holding, &valuation) ==
           VALUATION_OVERFLOW);

    /* Check overflow of cost basis independently. */
    holding.average_purchase_price_cents = INT64_MAX;
    holding.current_price_cents = 100;

    assert(holding_calculate_valuation(&holding, &valuation) ==
           VALUATION_OVERFLOW);

    /* Reject invalid quantities and prices. */
    holding = (Holding){
        .quantity = 0,
        .average_purchase_price_cents = 100,
        .current_price_cents = 100
    };

    assert(holding_calculate_valuation(&holding, &valuation) ==
           VALUATION_INVALID_HOLDING);

    holding.quantity = -1;
    assert(holding_calculate_valuation(&holding, &valuation) ==
           VALUATION_INVALID_HOLDING);

    holding.quantity = 1;
    holding.average_purchase_price_cents = 0;
    assert(holding_calculate_valuation(&holding, &valuation) ==
           VALUATION_INVALID_HOLDING);

    holding.average_purchase_price_cents = -1;
    assert(holding_calculate_valuation(&holding, &valuation) ==
           VALUATION_INVALID_HOLDING);

    holding.average_purchase_price_cents = 100;
    holding.current_price_cents = -1;
    assert(holding_calculate_valuation(&holding, &valuation) ==
           VALUATION_INVALID_HOLDING);

    /* All rejected calculations must preserve the output. */
    assert(valuation.market_value_cents == 111);
    assert(valuation.cost_basis_cents == 222);
    assert(valuation.unrealised_pnl_cents == -111);

    printf("Valuation tests passed.\n");

    return 0;
}