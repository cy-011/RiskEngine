CC = clang
CFLAGS = -std=c11 -Wall -Wextra -Wpedantic -Iinclude

BUILD_DIR = build
TARGET = $(BUILD_DIR)/riskengine
SOURCES = src/main.c src/input.c src/portfolio.c src/cli.c src/valuation.c src/persistence.c
HEADERS = include/input.h include/asset.h include/holding.h include/portfolio.h include/cli.h include/valuation.h include/persistence.h

TEST_INPUT = $(BUILD_DIR)/test_input
TEST_DOUBLE = $(BUILD_DIR)/test_double
TEST_STRING = $(BUILD_DIR)/test_string
TEST_PORTFOLIO = $(BUILD_DIR)/test_portfolio
TEST_MONEY = $(BUILD_DIR)/test_money
TEST_VALUATION = $(BUILD_DIR)/test_valuation
TEST_PERSISTENCE = $(BUILD_DIR)/test_persistence

.PHONY: all run test clean

all: $(TARGET)

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

$(TARGET): $(SOURCES) $(HEADERS) | $(BUILD_DIR)
	$(CC) $(CFLAGS) $(SOURCES) -o $(TARGET)

run: $(TARGET)
	./$(TARGET)

$(TEST_INPUT): tests/test_input.c src/input.c include/input.h | $(BUILD_DIR)
	$(CC) $(CFLAGS) tests/test_input.c src/input.c -o $(TEST_INPUT)

$(TEST_DOUBLE): tests/test_double.c src/input.c include/input.h | $(BUILD_DIR)
	$(CC) $(CFLAGS) tests/test_double.c src/input.c -o $(TEST_DOUBLE)

$(TEST_STRING): tests/test_string.c src/input.c include/input.h | $(BUILD_DIR)
	$(CC) $(CFLAGS) tests/test_string.c src/input.c -o $(TEST_STRING)

$(TEST_PORTFOLIO): tests/test_portfolio.c src/portfolio.c $(HEADERS) | $(BUILD_DIR)
	$(CC) $(CFLAGS) tests/test_portfolio.c src/portfolio.c -o $(TEST_PORTFOLIO)

$(TEST_MONEY): tests/test_money.c src/input.c include/input.h | $(BUILD_DIR)
	$(CC) $(CFLAGS) tests/test_money.c src/input.c -o $(TEST_MONEY)

$(TEST_VALUATION): tests/test_valuation.c src/valuation.c include/valuation.h include/portfolio.h include/holding.h include/asset.h | $(BUILD_DIR)
	$(CC) $(CFLAGS) tests/test_valuation.c src/valuation.c -o $(TEST_VALUATION)

$(TEST_PERSISTENCE): tests/test_persistence.c src/persistence.c src/portfolio.c $(HEADERS) | $(BUILD_DIR)
	$(CC) $(CFLAGS) tests/test_persistence.c src/persistence.c src/portfolio.c -o $(TEST_PERSISTENCE)

test: $(TEST_INPUT) $(TEST_DOUBLE) $(TEST_STRING) $(TEST_PORTFOLIO) $(TEST_MONEY) $(TEST_VALUATION) $(TARGET) $(TEST_PERSISTENCE)
	{ printf '42\n  -7  \nabc\n12abc\n\n'; \
	printf '2147483647\n-2147483648\n'; \
	printf '2147483648\n-2147483649\n'; \
	printf '999999999999999999999999999999\n'; \
	printf '%0150d\n' 0; \
	printf '1\n'; } | ./$(TEST_INPUT)
	{ printf '125.5\n  -7.25  \n1e3\nabc\n12.5abc\n\n'; \
	printf 'nan\ninf\n1e9999\n1e-9999\n'; \
	printf '%0150d\n' 0; \
	printf '2.5\n'; } | ./$(TEST_DOUBLE)
	{ printf 'AAPL\n  Apple Fund  \n\n \t \n'; \
	printf '123456789012345\n1234567890123456\n'; \
	printf '%0150d\n' 0; \
	printf 'TSLA\nBTC'; } | ./$(TEST_STRING)
	./$(TEST_PORTFOLIO)
	{ printf '150\n150.5\n150.05\n  0.50  \n0\n'; \
	printf '92233720368547758.07\n'; \
	printf '\nabc\n-1\n+1\n$$1\n1,000\n1e3\n'; \
	printf '.50\n12.\n12.345\n92233720368547758.08\n'; \
	printf '%0150d\n' 0; \
	printf '2.50'; } | ./$(TEST_MONEY)
	./$(TEST_VALUATION)
	sh tests/test_report.sh
	sh tests/test_cli_persistence.sh
		@set -eu; \
	test_dir=$$(mktemp -d); \
	trap 'rm -f "$$test_dir/portfolio.csv"; rmdir "$$test_dir"' EXIT; \
	./$(TEST_PERSISTENCE) "$$test_dir/portfolio.csv"

clean:
	rm -f $(TARGET) $(TEST_INPUT) $(TEST_DOUBLE) $(TEST_STRING) $(TEST_PORTFOLIO) $(TEST_MONEY) $(TEST_VALUATION) $(TEST_PERSISTENCE)