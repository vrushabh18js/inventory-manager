# ─────────────────────────────────────────────────────────────────────────────
#  Makefile – Hybrid Inventory Manager
#  C files compile as C; C++ files compile as C++; linked into one binary.
# ─────────────────────────────────────────────────────────────────────────────

TARGET  := inventory

# ── Compilers & flags ────────────────────────────────────────────────────────
CC      := gcc
CXX     := g++

CFLAGS  := -std=c11   -Wall -Wextra -Wpedantic -Iinclude
CXXFLAGS:= -std=c++17 -Wall -Wextra -Wpedantic -Iinclude
LDFLAGS :=

# ── Sources ───────────────────────────────────────────────────────────────────
C_SRCS   := src/inventory.c
CXX_SRCS := src/InventoryManager.cpp src/main.cpp

# ── Object files (placed in build/) ─────────────────────────────────────────
BUILDDIR := build

C_OBJS   := $(patsubst src/%.c,   $(BUILDDIR)/%.o, $(C_SRCS))
CXX_OBJS := $(patsubst src/%.cpp, $(BUILDDIR)/%.o, $(CXX_SRCS))
ALL_OBJS := $(C_OBJS) $(CXX_OBJS)

# ── Default target ────────────────────────────────────────────────────────────
.PHONY: all clean

all: $(BUILDDIR) $(TARGET)

# Create build directory if it does not exist
$(BUILDDIR):
	mkdir -p $(BUILDDIR)

# Link – use g++ so C++ runtime is linked automatically
$(TARGET): $(ALL_OBJS)
	$(CXX) $(LDFLAGS) -o $@ $^
	@echo ""
	@echo "  Build successful → ./$(TARGET)"
	@echo ""

# Compile C sources
$(BUILDDIR)/%.o: src/%.c | $(BUILDDIR)
	$(CC) $(CFLAGS) -c $< -o $@

# Compile C++ sources
$(BUILDDIR)/%.o: src/%.cpp | $(BUILDDIR)
	$(CXX) $(CXXFLAGS) -c $< -o $@

# ── Clean ─────────────────────────────────────────────────────────────────────
clean:
	rm -rf $(BUILDDIR) $(TARGET) inventory.dat
	@echo "  Cleaned."
