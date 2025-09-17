CC = gcc
CFLAGS = -Wall -Wextra -std=c99 -O2 -g
LDFLAGS =

SRCDIR = src
INCDIR = include
TESTDIR = tests
EXAMPLEDIR = examples
DATADIR = data
BUILDDIR = build

SOURCES = $(wildcard $(SRCDIR)/*.c)
OBJECTS = $(SOURCES:$(SRCDIR)/%.c=$(BUILDDIR)/%.o)
MAIN_OBJ = $(BUILDDIR)/main.o
LIB_OBJECTS = $(filter-out $(MAIN_OBJ), $(OBJECTS))

TEST_SOURCES = $(wildcard $(TESTDIR)/*.c)
TEST_OBJECTS = $(TEST_SOURCES:$(TESTDIR)/%.c=$(BUILDDIR)/test_%.o)

EXAMPLE_SOURCES = $(wildcard $(EXAMPLEDIR)/*.c)
EXAMPLE_TARGETS = $(EXAMPLE_SOURCES:$(EXAMPLEDIR)/%.c=$(BUILDDIR)/%)

TARGET = bellman_ford
TEST_TARGET = test_suite
LIBRARY = libbellmanford.a

.PHONY: all clean test examples help install

all: $(TARGET)

$(TARGET): $(BUILDDIR) $(OBJECTS)
	$(CC) $(OBJECTS) -o $@ $(LDFLAGS)
	@echo "Build complete: $(TARGET)"

$(BUILDDIR)/%.o: $(SRCDIR)/%.c
	@mkdir -p $(BUILDDIR)
	$(CC) $(CFLAGS) -I$(INCDIR) -c $< -o $@

$(BUILDDIR)/test_%.o: $(TESTDIR)/%.c
	@mkdir -p $(BUILDDIR)
	$(CC) $(CFLAGS) -I$(INCDIR) -c $< -o $@

$(BUILDDIR)/%.o: $(EXAMPLEDIR)/%.c
	@mkdir -p $(BUILDDIR)
	$(CC) $(CFLAGS) -I$(INCDIR) -c $< -o $@

$(BUILDDIR):
	@mkdir -p $(BUILDDIR)

library: $(LIBRARY)

$(LIBRARY): $(LIB_OBJECTS)
	ar rcs $@ $^
	@echo "Library created: $(LIBRARY)"

test: $(TEST_TARGET)
	./$(TEST_TARGET)

$(TEST_TARGET): $(LIB_OBJECTS) $(TEST_OBJECTS)
	$(CC) $^ -o $@ $(LDFLAGS)
	@echo "Test suite built: $(TEST_TARGET)"

examples: $(EXAMPLE_TARGETS)

$(BUILDDIR)/%: $(BUILDDIR)/%.o $(LIB_OBJECTS)
	$(CC) $^ -o $@ $(LDFLAGS)

debug: CFLAGS += -DDEBUG -g3
debug: $(TARGET)

release: CFLAGS += -O3 -DNDEBUG
release: clean $(TARGET)

install: $(TARGET)
	@echo "Installing $(TARGET)..."
	cp $(TARGET) /usr/local/bin/$(TARGET) 2>/dev/null || echo "Install failed - try: sudo make install"

run: $(TARGET)
	./$(TARGET)

test-run: test
	@echo "Running test suite..."
	./$(TEST_TARGET)

check-syntax:
	@echo "Checking syntax..."
	@for file in $(SOURCES); do \
		echo "Checking $$file..."; \
		$(CC) $(CFLAGS) -I$(INCDIR) -fsyntax-only $$file; \
	done
	@echo "Syntax check complete."

analyze:
	@echo "Running static analysis..."
	@which cppcheck >/dev/null 2>&1 && cppcheck --enable=all --std=c99 $(SRCDIR) $(INCDIR) || echo "cppcheck not found"

valgrind: $(TARGET)
	@which valgrind >/dev/null 2>&1 && valgrind --leak-check=full --show-leak-kinds=all ./$(TARGET) || echo "valgrind not found"

clean:
	rm -rf $(BUILDDIR) $(TARGET) $(TEST_TARGET) $(LIBRARY) *.exe
	@echo "Clean complete."

help:
	@echo "Available targets:"
	@echo "  all        - Build the main program (default)"
	@echo "  library    - Build static library"
	@echo "  test       - Build and run test suite"
	@echo "  examples   - Build example programs"
	@echo "  debug      - Build with debug information"
	@echo "  release    - Build optimized release version"
	@echo "  install    - Install to /usr/local/bin"
	@echo "  run        - Build and run the program"
	@echo "  test-run   - Build and run tests"
	@echo "  check-syntax - Check code syntax"
	@echo "  analyze    - Run static analysis (requires cppcheck)"
	@echo "  valgrind   - Run with valgrind (requires valgrind)"
	@echo "  clean      - Remove build files"
	@echo "  help       - Show this help message"

info:
	@echo "Project: Bellman-Ford Algorithm Implementation"
	@echo "Language: C (C99 standard)"
	@echo "Compiler: $(CC)"
	@echo "Flags: $(CFLAGS)"
	@echo "Sources: $(words $(SOURCES)) files"
	@echo "Headers: $(words $(wildcard $(INCDIR)/*.h)) files"
	@echo "Tests: $(words $(TEST_SOURCES)) files"
	@echo "Examples: $(words $(EXAMPLE_SOURCES)) files"