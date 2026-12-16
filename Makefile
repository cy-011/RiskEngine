CC = clang
CFLAGS = -std=c11 -Wall -Wextra -Wpedantic
TARGET = riskengine
SOURCES = src/main.c

.PHONY: all run clean

all: $(TARGET)

$(TARGET): $(SOURCES)
	$(CC) $(CFLAGS) $(SOURCES) -o $(TARGET)

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(TARGET)