# list/Makefile
#
# Makefile for list implementation and test file.
#
# <Author>

CC = gcc
CFLAGS = -Wall -Wextra -g -std=c99
TARGET = list
SOURCES = list.c main.c
HEADERS = list.h

# Default target
$(TARGET): $(SOURCES) $(HEADERS)
	$(CC) $(CFLAGS) $(SOURCES) -o $(TARGET)

# Alternative target names for clarity
all: $(TARGET)

compile: $(TARGET)

# Clean up compiled files
clean:
	rm -f $(TARGET)

# Run the program
run: $(TARGET)
	./$(TARGET)

# Phony targets
.PHONY: all compile clean run