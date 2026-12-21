#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <math.h>

#include "valuation.h"

/* Check that a failed holding calculation preserved its output. */
static void assert_holding_output_unchanged(
    const HoldingValuation *valuation
)
{
    assert(valuation->market_value_cents == 111);
    assert(valuation->cost_basis_cents == 222);
    assert(valuation->unrealised_pnl_cents == -111);
}

/* Check that a failed portfolio calculation preserved its output. */
static void assert_portfolio_output_unchanged(
    const PortfolioValuation *valuation
)
{
    assert(valuation->total_market_value_cents == 111);
    assert(valuation->total_cost_basis_cents == 222);
    assert(valuation->total_unrealised_pnl_cents == -111);
}

static void test_holding_values(void)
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
    assert(valuation.market_value_cents == 150000);
    assert(valuation.cost_basis_cents == 150000);
    assert(valuation.unrealised_pnl_cents == 0);

    /* A worthless asset loses its full cost basis. */
    holding.current_price_cents = 0;

    assert(holding_calculate_valuation(&holding, &valuation) ==
           VALUATION_OK);
    assert(valuation.market_value_cents == 0);
    assert(valuation.cost_basis_cents == 150000);
    assert(valuation.unrealised_pnl_cents == -150000);
}

static void test_holding_boundaries(void)
{
    Holding holding = {
        .quantity = 1,
        .average_purchase_price_cents = INT64_MAX,
        .current_price_cents = INT64_MAX
    };

    HoldingValuation valuation = {0};

    /* One share can use the maximum representable price. */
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

    /* One cent more per share must fail before multiplication. */
    holding.current_price_cents = INT64_MAX / 2 + 1;

    assert(holding_calculate_valuation(&holding, &valuation) ==
           VALUATION_OVERFLOW);
    assert(valuation.market_value_cents == INT64_MAX - 1);
    assert(valuation.cost_basis_cents == INT64_MAX - 1);
    assert(valuation.unrealised_pnl_cents == 0);

    /* A full loss at the maximum cost basis must still fit. */
    holding.quantity = 1;
    holding.average_purchase_price_cents = INT64_MAX;
    holding.current_price_cents = 0;

    assert(holding_calculate_valuation(&holding, &valuation) ==
           VALUATION_OK);
    assert(valuation.market_value_cents == 0);
    assert(valuation.cost_basis_cents == INT64_MAX);
    assert(valuation.unrealised_pnl_cents == -INT64_MAX);
}

static void test_holding_failures(void)
{
    Holding holding = {
        .quantity = 1,
        .average_purchase_price_cents = INT64_MAX,
        .current_price_cents = INT64_MAX
    };

    /* Sentinel values reveal unwanted writes on failure. */
    HoldingValuation valuation = {
        .market_value_cents = 111,
        .cost_basis_cents = 222,
        .unrealised_pnl_cents = -111
    };

    assert(holding_calculate_valuation(NULL, &valuation) ==
           VALUATION_INVALID_ARGUMENT);
    assert_holding_output_unchanged(&valuation);

    assert(holding_calculate_valuation(&holding, NULL) ==
           VALUATION_INVALID_ARGUMENT);

    /* Both products would overflow. */
    holding.quantity = 2;

    assert(holding_calculate_valuation(&holding, &valuation) ==
           VALUATION_OVERFLOW);
    assert_holding_output_unchanged(&valuation);

    /* Market value overflows independently of cost basis. */
    holding.average_purchase_price_cents = 100;

    assert(holding_calculate_valuation(&holding, &valuation) ==
           VALUATION_OVERFLOW);
    assert_holding_output_unchanged(&valuation);

    /* Cost basis overflows independently of market value. */
    holding.average_purchase_price_cents = INT64_MAX;
    holding.current_price_cents = 100;

    assert(holding_calculate_valuation(&holding, &valuation) ==
           VALUATION_OVERFLOW);
    assert_holding_output_unchanged(&valuation);

    /* Reject zero and negative quantities. */
    holding = (Holding){
        .quantity = 0,
        .average_purchase_price_cents = 100,
        .current_price_cents = 100
    };

    assert(holding_calculate_valuation(&holding, &valuation) ==
           VALUATION_INVALID_HOLDING);
    assert_holding_output_unchanged(&valuation);

    holding.quantity = -1;

    assert(holding_calculate_valuation(&holding, &valuation) ==
           VALUATION_INVALID_HOLDING);
    assert_holding_output_unchanged(&valuation);

    /* Reject zero and negative purchase prices. */
    holding.quantity = 1;
    holding.average_purchase_price_cents = 0;

    assert(holding_calculate_valuation(&holding, &valuation) ==
           VALUATION_INVALID_HOLDING);
    assert_holding_output_unchanged(&valuation);

    holding.average_purchase_price_cents = -1;

    assert(holding_calculate_valuation(&holding, &valuation) ==
           VALUATION_INVALID_HOLDING);
    assert_holding_output_unchanged(&valuation);

    /* Reject negative current prices. */
    holding.average_purchase_price_cents = 100;
    holding.current_price_cents = -1;

    assert(holding_calculate_valuation(&holding, &valuation) ==
           VALUATION_INVALID_HOLDING);
    assert_holding_output_unchanged(&valuation);
}

static void test_portfolio_totals(void)
{
    /* Direct fixtures isolate arithmetic from portfolio management. */
    Portfolio portfolio = {
        .is_created = true
    };

    PortfolioValuation valuation = {
        .total_market_value_cents = 111,
        .total_cost_basis_cents = 222,
        .total_unrealised_pnl_cents = -111
    };

    /* A created but empty portfolio produces zero totals. */
    assert(portfolio_calculate_valuation(&portfolio, &valuation) ==
           VALUATION_OK);
    assert(valuation.total_market_value_cents == 0);
    assert(valuation.total_cost_basis_cents == 0);
    assert(valuation.total_unrealised_pnl_cents == 0);

    portfolio.holding_count = 2;
    portfolio.holdings[0] = (Holding){
        .quantity = 10,
        .average_purchase_price_cents = 15000,
        .current_price_cents = 16500
    };
    portfolio.holdings[1] = (Holding){
        .quantity = 5,
        .average_purchase_price_cents = 20000,
        .current_price_cents = 18000
    };

    /* Combine a gain and a loss using manually calculated totals. */
    assert(portfolio_calculate_valuation(&portfolio, &valuation) ==
           VALUATION_OK);
    assert(valuation.total_market_value_cents == 255000);
    assert(valuation.total_cost_basis_cents == 250000);
    assert(valuation.total_unrealised_pnl_cents == 5000);

    /* Calculations must leave source quantities and prices unchanged. */
    assert(portfolio.holding_count == 2);
    assert(portfolio.holdings[0].quantity == 10);
    assert(portfolio.holdings[0].average_purchase_price_cents == 15000);
    assert(portfolio.holdings[0].current_price_cents == 16500);
    assert(portfolio.holdings[1].quantity == 5);
    assert(portfolio.holdings[1].average_purchase_price_cents == 20000);
    assert(portfolio.holdings[1].current_price_cents == 18000);

    /* Zero market value means loss of the entire cost basis. */
    portfolio.holdings[0].current_price_cents = 0;
    portfolio.holdings[1].current_price_cents = 0;

    assert(portfolio_calculate_valuation(&portfolio, &valuation) ==
           VALUATION_OK);
    assert(valuation.total_market_value_cents == 0);
    assert(valuation.total_cost_basis_cents == 250000);
    assert(valuation.total_unrealised_pnl_cents == -250000);

    /* Equal total value and cost produce zero portfolio P&L. */
    portfolio.holdings[0].current_price_cents = 15000;
    portfolio.holdings[1].current_price_cents = 20000;

    assert(portfolio_calculate_valuation(&portfolio, &valuation) ==
           VALUATION_OK);
    assert(valuation.total_market_value_cents == 250000);
    assert(valuation.total_cost_basis_cents == 250000);
    assert(valuation.total_unrealised_pnl_cents == 0);
}

static void test_portfolio_failures(void)
{
    Portfolio portfolio = {0};

    PortfolioValuation valuation = {
        .total_market_value_cents = 111,
        .total_cost_basis_cents = 222,
        .total_unrealised_pnl_cents = -111
    };

    assert(portfolio_calculate_valuation(NULL, &valuation) ==
           VALUATION_INVALID_ARGUMENT);
    assert_portfolio_output_unchanged(&valuation);

    assert(portfolio_calculate_valuation(&portfolio, NULL) ==
           VALUATION_INVALID_ARGUMENT);

    assert(portfolio_calculate_valuation(&portfolio, &valuation) ==
           VALUATION_NOT_CREATED);
    assert_portfolio_output_unchanged(&valuation);

    portfolio.is_created = true;

    /* Reject an impossible count before accessing the array. */
    portfolio.holding_count = PORTFOLIO_MAX_HOLDINGS + 1;

    assert(portfolio_calculate_valuation(&portfolio, &valuation) ==
           VALUATION_INVALID_PORTFOLIO);
    assert_portfolio_output_unchanged(&valuation);

    portfolio.holding_count = 2;
    portfolio.holdings[0] = (Holding){
        .quantity = 1,
        .average_purchase_price_cents = 100,
        .current_price_cents = 200
    };
    portfolio.holdings[1] = (Holding){
        .quantity = 0,
        .average_purchase_price_cents = 100,
        .current_price_cents = 200
    };

    /* A later invalid holding must not expose partial totals. */
    assert(portfolio_calculate_valuation(&portfolio, &valuation) ==
           VALUATION_INVALID_HOLDING);
    assert_portfolio_output_unchanged(&valuation);

    /* Propagate multiplication overflow from a later holding. */
    portfolio.holdings[1].quantity = 2;
    portfolio.holdings[1].average_purchase_price_cents = INT64_MAX;

    assert(portfolio_calculate_valuation(&portfolio, &valuation) ==
           VALUATION_OVERFLOW);
    assert_portfolio_output_unchanged(&valuation);
}

static void test_portfolio_accumulation_overflow(void)
{
    Portfolio portfolio = {
        .is_created = true,
        .holding_count = 2
    };

    /* Each holding fits individually, and the sum reaches INT64_MAX. */
    portfolio.holdings[0] = (Holding){
        .quantity = 1,
        .average_purchase_price_cents = INT64_MAX - 1,
        .current_price_cents = INT64_MAX - 1
    };
    portfolio.holdings[1] = (Holding){
        .quantity = 1,
        .average_purchase_price_cents = 1,
        .current_price_cents = 1
    };

    PortfolioValuation valuation = {0};

    assert(portfolio_calculate_valuation(&portfolio, &valuation) ==
           VALUATION_OK);
    assert(valuation.total_market_value_cents == INT64_MAX);
    assert(valuation.total_cost_basis_cents == INT64_MAX);
    assert(valuation.total_unrealised_pnl_cents == 0);

    valuation = (PortfolioValuation){
        .total_market_value_cents = 111,
        .total_cost_basis_cents = 222,
        .total_unrealised_pnl_cents = -111
    };

    /* Market values fit individually but overflow when added. */
    portfolio.holdings[1].current_price_cents = 2;

    assert(portfolio_calculate_valuation(&portfolio, &valuation) ==
           VALUATION_OVERFLOW);
    assert_portfolio_output_unchanged(&valuation);

    /* Cost bases fit individually but overflow when added. */
    portfolio.holdings[1].current_price_cents = 1;
    portfolio.holdings[1].average_purchase_price_cents = 2;

    assert(portfolio_calculate_valuation(&portfolio, &valuation) ==
           VALUATION_OVERFLOW);
    assert_portfolio_output_unchanged(&valuation);
}

/* Allow small rounding differences in floating-point results. */
static void assert_close(double actual, double expected)
{
    assert(fabs(actual - expected) < 1e-9);
}

static void test_percentage_returns(void)
{
    double result = 999.0;

    /* Positive, negative, unchanged and total-loss returns. */
    assert(valuation_calculate_return(15000, 150000, &result) ==
           VALUATION_OK);
    assert_close(result, 10.0);

    assert(valuation_calculate_return(-15000, 150000, &result) ==
           VALUATION_OK);
    assert_close(result, -10.0);

    assert(valuation_calculate_return(0, 150000, &result) ==
           VALUATION_OK);
    assert_close(result, 0.0);

    assert(valuation_calculate_return(-150000, 150000, &result) ==
           VALUATION_OK);
    assert_close(result, -100.0);

    /* Gains may exceed 100%; fractional returns must be retained. */
    assert(valuation_calculate_return(300000, 150000, &result) ==
           VALUATION_OK);
    assert_close(result, 200.0);

    assert(valuation_calculate_return(1, 3, &result) ==
           VALUATION_OK);
    assert_close(result, 100.0 / 3.0);

    /* Large inputs must not require integer multiplication by 100. */
    assert(valuation_calculate_return(INT64_MAX, INT64_MAX, &result) ==
           VALUATION_OK);
    assert_close(result, 100.0);
}

static void test_return_failures(void)
{
    double result = 999.0;

    assert(valuation_calculate_return(100, 1000, NULL) ==
           VALUATION_INVALID_ARGUMENT);

    /* A zero cost basis makes percentage return undefined. */
    assert(valuation_calculate_return(0, 0, &result) ==
           VALUATION_ZERO_DENOMINATOR);
    assert(result == 999.0);

    assert(valuation_calculate_return(100, -1, &result) ==
           VALUATION_INVALID_ARGUMENT);
    assert(result == 999.0);

    /* Long-only losses cannot exceed the entire cost basis. */
    assert(valuation_calculate_return(-1001, 1000, &result) ==
           VALUATION_INVALID_ARGUMENT);
    assert(result == 999.0);

    assert(valuation_calculate_return(INT64_MIN, INT64_MAX, &result) ==
           VALUATION_INVALID_ARGUMENT);
    assert(result == 999.0);
}

static void test_allocation_weights(void)
{
    double weight = 999.0;

    /* Weights are fractions, not percentages. */
    assert(valuation_calculate_weight(50000, 200000, &weight) ==
           VALUATION_OK);
    assert_close(weight, 0.25);
    assert_close(weight * 100.0, 25.0);

    assert(valuation_calculate_weight(0, 200000, &weight) ==
           VALUATION_OK);
    assert_close(weight, 0.0);

    assert(valuation_calculate_weight(200000, 200000, &weight) ==
           VALUATION_OK);
    assert_close(weight, 1.0);

    assert(valuation_calculate_weight(1, 3, &weight) ==
           VALUATION_OK);
    assert_close(weight, 1.0 / 3.0);

    assert(valuation_calculate_weight(INT64_MAX, INT64_MAX, &weight) ==
           VALUATION_OK);
    assert_close(weight, 1.0);

    /* Weights of all holdings should sum approximately to one. */
    double first;
    double second;

    assert(valuation_calculate_weight(165000, 255000, &first) ==
           VALUATION_OK);
    assert(valuation_calculate_weight(90000, 255000, &second) ==
           VALUATION_OK);
    assert_close(first + second, 1.0);
}

static void test_weight_failures(void)
{
    double weight = 999.0;

    assert(valuation_calculate_weight(100, 1000, NULL) ==
           VALUATION_INVALID_ARGUMENT);

    /* An entirely zero-valued portfolio has undefined weights. */
    assert(valuation_calculate_weight(0, 0, &weight) ==
           VALUATION_ZERO_DENOMINATOR);
    assert(weight == 999.0);

    assert(valuation_calculate_weight(-1, 1000, &weight) ==
           VALUATION_INVALID_ARGUMENT);
    assert(weight == 999.0);

    assert(valuation_calculate_weight(100, -1, &weight) ==
           VALUATION_INVALID_ARGUMENT);
    assert(weight == 999.0);

    /* A holding cannot be worth more than its containing portfolio. */
    assert(valuation_calculate_weight(1001, 1000, &weight) ==
           VALUATION_INVALID_ARGUMENT);
    assert(weight == 999.0);
}

int main(void)
{
    test_holding_values();
    test_holding_boundaries();
    test_holding_failures();
    test_portfolio_totals();
    test_portfolio_failures();
    test_portfolio_accumulation_overflow();
    test_percentage_returns();
    test_return_failures();
    test_allocation_weights();
    test_weight_failures();

    printf("Valuation tests passed.\n");

    return 0;
}