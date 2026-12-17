CC = clang
CFLAGS = -std=c11 -Wall -Wextra -Wpedantic -Iinclude
TARGET = riskengine
SOURCES = src/main.c src/input.c
HEADERS = include/input.h

.PHONY: all run clean test

all: $(TARGET)

$(TARGET): $(SOURCES) $(HEADERS)
	$(CC) $(CFLAGS) $(SOURCES) -o $(TARGET)

run: $(TARGET)
	./$(TARGET)

tests/test_input: tests/test_input.c src/input.c include/input.h
	$(CC) $(CFLAGS) tests/test_input.c src/input.c -o tests/test_input

tests/test_double: tests/test_double.c src/input.c include/input.h
	$(CC) $(CFLAGS) tests/test_double.c src/input.c -o tests/test_double

test: tests/test_input tests/test_double
	{ printf '42\n  -7  \nabc\n12abc\n\n'; \
	printf '2147483647\n-2147483648\n'; \
	printf '2147483648\n-2147483649\n'; \
	printf '999999999999999999999999999999\n'; \
	printf '%0150d\n' 0; \
	printf '1\n'; } | ./tests/test_input

	{ printf '125.5\n  -7.25  \n1e3\nabc\n12.5abc\n\n'; \
	printf 'nan\ninf\n1e9999\n1e-9999\n'; \
	printf '%0150d\n' 0; \
	printf '2.5\n'; } | ./tests/test_double

clean:
	rm -f $(TARGET) tests/test_input tests/test_double