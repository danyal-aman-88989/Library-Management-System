# ============================================================================
# FILE: src/book_management/Makefile
# DEVELOPER: Talha Khan
# MODULE: Book Management (BST Core)
# DESCRIPTION: Build system for BookBST module
# ============================================================================

# Compiler settings
CXX = g++
CXXFLAGS = -std=c++11 -Wall -Wextra -pedantic -g

# Target executable
TARGET = booktest

# Object files
OBJS = BookBST.o BookTest.o

# Header files (for dependency tracking)
HEADERS = Book.h BookBST.h

# ============================================================================
# BUILD RULES
# ============================================================================

# Default target - build the test program
all: $(TARGET)
	@echo ""
	@echo "════════════════════════════════════════════════════════"
	@echo "  Build Complete!"
	@echo "  Run './booktest' to execute the test suite"
	@echo "════════════════════════════════════════════════════════"
	@echo ""

# Link object files to create executable
$(TARGET): $(OBJS)
	@echo "Linking object files..."
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJS)

# Compile BookBST.cpp to object file
BookBST.o: BookBST.cpp BookBST.h Book.h
	@echo "Compiling BookBST.cpp..."
	$(CXX) $(CXXFLAGS) -c BookBST.cpp

# Compile BookTest.cpp to object file
BookTest.o: BookTest.cpp BookBST.h Book.h
	@echo "Compiling BookTest.cpp..."
	$(CXX) $(CXXFLAGS) -c BookTest.cpp

# ============================================================================
# UTILITY TARGETS
# ============================================================================

# Clean build artifacts
clean:
	@echo "Cleaning build artifacts..."
	rm -f $(OBJS) $(TARGET)
	@echo "Clean complete!"

# Build and run the test program
run: $(TARGET)
	@echo ""
	@echo "════════════════════════════════════════════════════════"
	@echo "  Running Test Suite..."
	@echo "════════════════════════════════════════════════════════"
	@echo ""
	./$(TARGET)

# Rebuild everything from scratch
rebuild: clean all

# Check for compilation warnings
check: CXXFLAGS += -Werror
check: rebuild

# Display help information
help:
	@echo ""
	@echo "════════════════════════════════════════════════════════"
	@echo "  Book Management Module - Makefile Help"
	@echo "════════════════════════════════════════════════════════"
	@echo ""
	@echo "Available targets:"
	@echo "  make           - Build the project (default)"
	@echo "  make run       - Build and run the test suite"
	@echo "  make clean     - Remove all build artifacts"
	@echo "  make rebuild   - Clean and rebuild everything"
	@echo "  make check     - Build with warnings as errors"
	@echo "  make help      - Display this help message"
	@echo ""
	@echo "Examples:"
	@echo "  make run       # Quick build and test"
	@echo "  make rebuild   # Fresh build from scratch"
	@echo ""
	@echo "════════════════════════════════════════════════════════"
	@echo ""

# Mark targets as phony (not actual files)
.PHONY: all clean run rebuild check help

# ============================================================================
# END OF FILE: Makefile
# ============================================================================