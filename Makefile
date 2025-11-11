CC = gcc

# Compiler flags
CFLAGS = -Wall -g

# The target executable
TARGET = mini_search

# The source files
SOURCES = main.c indexer.c search.c  # <-- ADD search.c

# The header files
HEADERS = indexer.h search.h      # <-- ADD search.h

# Default rule: build the target
all: $(TARGET)

$(TARGET): $(SOURCES) $(HEADERS)
	$(CC) $(CFLAGS) -o $(TARGET) $(SOURCES)

# Rule to clean up build files
clean:
	rm -f $(TARGET)

# Rule to run the program
run: all
	./$(TARGET)