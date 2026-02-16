# Package Manager Build System
# Copyright (c) 2026

# Project name
PROJECT = hpm
VERSION = 0.1.0

# Compiler and flags
CXX = g++
CXXFLAGS = -std=c++20 -Wall -Wextra -Wpedantic -O2
DEBUGFLAGS = -g -O0 -DDEBUG
INCLUDES = -Iinclude -Ivendor
LDFLAGS = -lgit2 -lcurl -lpthread

# Directories
SRC_DIR = src
INCLUDE_DIR = include
VENDOR_DIR = vendor
BUILD_DIR = build
OBJ_DIR = $(BUILD_DIR)/obj
BIN_DIR = $(BUILD_DIR)/bin
TEST_DIR = tests
INSTALL_PREFIX = /usr/local

# Source files
CORE_SRC = $(wildcard $(SRC_DIR)/core/*.cpp)
GIT_SRC = $(wildcard $(SRC_DIR)/git/*.cpp)
PLATFORM_SRC = $(wildcard $(SRC_DIR)/platform/*.cpp)
NETWORK_SRC = $(wildcard $(SRC_DIR)/network/*.cpp)
CLI_SRC = $(wildcard $(SRC_DIR)/cli/*.cpp)
UTIL_SRC = $(wildcard $(SRC_DIR)/util/*.cpp)
MAIN_SRC = $(SRC_DIR)/main.cpp

ALL_SRC = $(CORE_SRC) $(GIT_SRC) $(PLATFORM_SRC) $(NETWORK_SRC) $(CLI_SRC) $(UTIL_SRC) $(MAIN_SRC)

# Object files
CORE_OBJ = $(patsubst $(SRC_DIR)/%.cpp,$(OBJ_DIR)/%.o,$(CORE_SRC))
GIT_OBJ = $(patsubst $(SRC_DIR)/%.cpp,$(OBJ_DIR)/%.o,$(GIT_SRC))
PLATFORM_OBJ = $(patsubst $(SRC_DIR)/%.cpp,$(OBJ_DIR)/%.o,$(PLATFORM_SRC))
NETWORK_OBJ = $(patsubst $(SRC_DIR)/%.cpp,$(OBJ_DIR)/%.o,$(NETWORK_SRC))
CLI_OBJ = $(patsubst $(SRC_DIR)/%.cpp,$(OBJ_DIR)/%.o,$(CLI_SRC))
UTIL_OBJ = $(patsubst $(SRC_DIR)/%.cpp,$(OBJ_DIR)/%.o,$(UTIL_SRC))
MAIN_OBJ = $(OBJ_DIR)/main.o

ALL_OBJ = $(CORE_OBJ) $(GIT_OBJ) $(PLATFORM_OBJ) $(NETWORK_OBJ) $(CLI_OBJ) $(UTIL_OBJ) $(MAIN_OBJ)

# Test files and binaries
TEST_VERSION_SRC = $(TEST_DIR)/test_version_util.cpp
TEST_COMMAND_SRC = $(TEST_DIR)/test_command_handler.cpp

TEST_VERSION_OBJ = $(OBJ_DIR)/tests/test_version_util.o
TEST_COMMAND_OBJ = $(OBJ_DIR)/tests/test_command_handler.o

TEST_VERSION_BIN = $(BIN_DIR)/test_version_util
TEST_COMMAND_BIN = $(BIN_DIR)/test_command_handler

ALL_TEST_BINS = $(TEST_VERSION_BIN) $(TEST_COMMAND_BIN)

# Output binary
TARGET = $(BIN_DIR)/$(PROJECT)

# Colors for output
RED = \033[0;31m
GREEN = \033[0;32m
YELLOW = \033[0;33m
BLUE = \033[0;34m
CYAN = \033[0;36m
NC = \033[0m # No Color

# Default target
.PHONY: all
all: $(TARGET)

# Create necessary directories (ADD util here)
$(OBJ_DIR) $(BIN_DIR) $(OBJ_DIR)/core $(OBJ_DIR)/git $(OBJ_DIR)/platform $(OBJ_DIR)/network $(OBJ_DIR)/cli $(OBJ_DIR)/util $(OBJ_DIR)/tests:
	@mkdir -p $@

# Compile main executable
$(TARGET): $(ALL_OBJ) | $(BIN_DIR)
	@echo "$(GREEN)Linking $(PROJECT)...$(NC)"
	@$(CXX) $(CXXFLAGS) $(ALL_OBJ) -o $@ $(LDFLAGS)
	@echo "$(GREEN)✓ Build complete: $(TARGET)$(NC)"

# Compile object files (ADD util to prerequisites)
$(OBJ_DIR)/%.o: $(SRC_DIR)/%.cpp | $(OBJ_DIR) $(OBJ_DIR)/core $(OBJ_DIR)/git $(OBJ_DIR)/platform $(OBJ_DIR)/network $(OBJ_DIR)/cli $(OBJ_DIR)/util
	@echo "$(BLUE)Compiling $<...$(NC)"
	@$(CXX) $(CXXFLAGS) $(INCLUDES) -c $< -o $@

# Debug build
.PHONY: debug
debug: CXXFLAGS += $(DEBUGFLAGS)
debug: clean $(TARGET)
	@echo "$(YELLOW)✓ Debug build complete$(NC)"

# Test compilation - Version Util Tests
$(TEST_VERSION_OBJ): $(TEST_VERSION_SRC) | $(OBJ_DIR)/tests
	@echo "$(CYAN)Compiling version util tests...$(NC)"
	@$(CXX) $(CXXFLAGS) $(INCLUDES) -c $< -o $@

$(TEST_VERSION_BIN): $(TEST_VERSION_OBJ) | $(BIN_DIR)
	@echo "$(GREEN)Linking version util tests...$(NC)"
	@$(CXX) $(CXXFLAGS) $^ -o $@ $(LDFLAGS)
	@echo "$(GREEN)✓ Version util tests built$(NC)"

# Test compilation - Command Handler Tests
$(TEST_COMMAND_OBJ): $(TEST_COMMAND_SRC) | $(OBJ_DIR)/tests
	@echo "$(CYAN)Compiling command handler tests...$(NC)"
	@$(CXX) $(CXXFLAGS) $(INCLUDES) -c $< -o $@

$(TEST_COMMAND_BIN): $(TEST_COMMAND_OBJ) $(CORE_OBJ) | $(BIN_DIR)
	@echo "$(GREEN)Linking command handler tests...$(NC)"
	@$(CXX) $(CXXFLAGS) $^ -o $@ $(LDFLAGS)
	@echo "$(GREEN)✓ Command handler tests built$(NC)"

# Build all tests
.PHONY: build-tests
build-tests: $(ALL_TEST_BINS)
	@echo "$(GREEN)✓ All tests built successfully$(NC)"

# Run individual tests
.PHONY: test-version
test-version: $(TEST_VERSION_BIN)
	@echo "$(YELLOW)Running version utility tests...$(NC)"
	@$(TEST_VERSION_BIN)
	@echo ""

.PHONY: test-command
test-command: $(TEST_COMMAND_BIN)
	@echo "$(YELLOW)Running command handler tests...$(NC)"
	@$(TEST_COMMAND_BIN)
	@echo ""

# Run all tests
.PHONY: test
test: build-tests
	@echo "$(YELLOW)═══════════════════════════════════$(NC)"
	@echo "$(YELLOW)Running All Tests$(NC)"
	@echo "$(YELLOW)═══════════════════════════════════$(NC)"
	@echo ""
	@$(MAKE) test-version
	@$(MAKE) test-command
	@echo "$(GREEN)═══════════════════════════════════$(NC)"
	@echo "$(GREEN)✓ All Tests Passed!$(NC)"
	@echo "$(GREEN)═══════════════════════════════════$(NC)"

# Run tests verbosely
.PHONY: test-verbose
test-verbose: build-tests
	@echo "$(YELLOW)Running tests in verbose mode...$(NC)"
	@$(TEST_VERSION_BIN) || (echo "$(RED)✗ Version tests failed$(NC)" && exit 1)
	@$(TEST_COMMAND_BIN) || (echo "$(RED)✗ Command handler tests failed$(NC)" && exit 1)
	@echo "$(GREEN)✓ All tests passed$(NC)"

# Clean build artifacts
.PHONY: clean
clean:
	@echo "$(RED)Cleaning build artifacts...$(NC)"
	@rm -rf $(BUILD_DIR)
	@echo "$(GREEN)✓ Clean complete$(NC)"

# Install
.PHONY: install
install: $(TARGET)
	@echo "$(YELLOW)Installing $(PROJECT) to $(INSTALL_PREFIX)/bin...$(NC)"
	@install -d $(INSTALL_PREFIX)/bin
	@install -m 755 $(TARGET) $(INSTALL_PREFIX)/bin/
	@echo "$(GREEN)✓ Installation complete$(NC)"

# Uninstall
.PHONY: uninstall
uninstall:
	@echo "$(RED)Uninstalling $(PROJECT)...$(NC)"
	@rm -f $(INSTALL_PREFIX)/bin/$(PROJECT)
	@echo "$(GREEN)✓ Uninstall complete$(NC)"

# Run the program
.PHONY: run
run: $(TARGET)
	@$(TARGET)

# Generate compile_commands.json for LSP/IDE support
.PHONY: compile_commands
compile_commands:
	@echo "$(YELLOW)Generating compile_commands.json...$(NC)"
	@echo "[" > compile_commands.json
	@for src in $(ALL_SRC); do \
		echo "  {" >> compile_commands.json; \
		echo "    \"directory\": \"$(PWD)\"," >> compile_commands.json; \
		echo "    \"command\": \"$(CXX) $(CXXFLAGS) $(INCLUDES) -c $$src\"," >> compile_commands.json; \
		echo "    \"file\": \"$$src\"" >> compile_commands.json; \
		echo "  }," >> compile_commands.json; \
	done
	@sed -i '$$ s/,$$//' compile_commands.json
	@echo "]" >> compile_commands.json
	@echo "$(GREEN)✓ compile_commands.json generated$(NC)"

# Check dependencies
.PHONY: check-deps
check-deps:
	@echo "$(YELLOW)Checking dependencies...$(NC)"
	@which $(CXX) > /dev/null || (echo "$(RED)✗ g++ not found!$(NC)" && exit 1)
	@echo "$(GREEN)✓ g++ found$(NC)"
	@pkg-config --exists libgit2 || (echo "$(RED)✗ libgit2 not found!$(NC)" && exit 1)
	@echo "$(GREEN)✓ libgit2 found$(NC)"
	@pkg-config --exists libcurl || (echo "$(RED)✗ libcurl not found!$(NC)" && exit 1)
	@echo "$(GREEN)✓ libcurl found$(NC)"
	@test -f $(VENDOR_DIR)/semver.hpp || (echo "$(RED)✗ semver.hpp not found in $(VENDOR_DIR)!$(NC)" && exit 1)
	@echo "$(GREEN)✓ semver.hpp found$(NC)"
	@echo "$(GREEN)✓ All dependencies satisfied$(NC)"

# Format code (requires clang-format)
.PHONY: format
format:
	@echo "$(YELLOW)Formatting code...$(NC)"
	@find $(SRC_DIR) $(INCLUDE_DIR) $(TEST_DIR) -name "*.cpp" -o -name "*.hpp" -o -name "*.h" | xargs clang-format -i
	@echo "$(GREEN)✓ Formatting complete$(NC)"

# Static analysis (requires cppcheck)
.PHONY: analyze
analyze:
	@echo "$(YELLOW)Running static analysis...$(NC)"
	@cppcheck --enable=all --std=c++20 --suppress=missingIncludeSystem $(SRC_DIR)
	@echo "$(GREEN)✓ Analysis complete$(NC)"

# Show build info
.PHONY: info
info:
	@echo "$(BLUE)═══════════════════════════════════$(NC)"
	@echo "$(BLUE)Project Information$(NC)"
	@echo "$(BLUE)═══════════════════════════════════$(NC)"
	@echo "$(CYAN)Project:$(NC)         $(PROJECT) v$(VERSION)"
	@echo "$(CYAN)Compiler:$(NC)        $(CXX)"
	@echo "$(CYAN)C++ Standard:$(NC)    C++20"
	@echo "$(CYAN)Flags:$(NC)           $(CXXFLAGS)"
	@echo "$(CYAN)Source files:$(NC)    $(words $(ALL_SRC))"
	@echo "$(CYAN)Test files:$(NC)      2"
	@echo "$(CYAN)Install prefix:$(NC)  $(INSTALL_PREFIX)"
	@echo "$(BLUE)═══════════════════════════════════$(NC)"

# Debug variables (helpful for troubleshooting)
.PHONY: debug-vars
debug-vars:
	@echo "$(CYAN)CLI_SRC:$(NC) $(CLI_SRC)"
	@echo "$(CYAN)CLI_OBJ:$(NC) $(CLI_OBJ)"
	@echo "$(CYAN)CORE_SRC:$(NC) $(CORE_SRC)"
	@echo "$(CYAN)CORE_OBJ:$(NC) $(CORE_OBJ)"

# Help target
.PHONY: help
help:
	@echo "$(BLUE)═══════════════════════════════════════════════════$(NC)"
	@echo "$(BLUE)HPM Package Manager - Build System Help$(NC)"
	@echo "$(BLUE)═══════════════════════════════════════════════════$(NC)"
	@echo ""
	@echo "$(CYAN)Build Targets:$(NC)"
	@echo "  $(GREEN)all$(NC)              - Build the project (default)"
	@echo "  $(GREEN)debug$(NC)            - Build with debug symbols"
	@echo "  $(GREEN)clean$(NC)            - Remove build artifacts"
	@echo ""
	@echo "$(CYAN)Test Targets:$(NC)"
	@echo "  $(GREEN)test$(NC)             - Build and run all tests"
	@echo "  $(GREEN)test-version$(NC)     - Run version utility tests only"
	@echo "  $(GREEN)test-command$(NC)     - Run command handler tests only"
	@echo "  $(GREEN)build-tests$(NC)      - Build all tests without running"
	@echo "  $(GREEN)test-verbose$(NC)     - Run tests with verbose output"
	@echo ""
	@echo "$(CYAN)Installation Targets:$(NC)"
	@echo "  $(GREEN)install$(NC)          - Install to $(INSTALL_PREFIX)"
	@echo "  $(GREEN)uninstall$(NC)        - Remove installed files"
	@echo ""
	@echo "$(CYAN)Development Targets:$(NC)"
	@echo "  $(GREEN)run$(NC)              - Build and run the program"
	@echo "  $(GREEN)check-deps$(NC)       - Check for required dependencies"
	@echo "  $(GREEN)format$(NC)           - Format code with clang-format"
	@echo "  $(GREEN)analyze$(NC)          - Run static analysis with cppcheck"
	@echo "  $(GREEN)compile_commands$(NC) - Generate compile_commands.json"
	@echo "  $(GREEN)debug-vars$(NC)       - Show Makefile variables (debugging)"
	@echo ""
	@echo "$(CYAN)Information Targets:$(NC)"
	@echo "  $(GREEN)info$(NC)             - Show build information"
	@echo "  $(GREEN)help$(NC)             - Show this help message"
	@echo ""
	@echo "$(BLUE)═══════════════════════════════════════════════════$(NC)"

# Quick build and test
.PHONY: quick
quick: all test
	@echo "$(GREEN)✓ Quick build and test complete$(NC)"

# CI target for continuous integration
.PHONY: ci
ci: check-deps clean all test
	@echo "$(GREEN)✓ CI build complete$(NC)"

# Dependency tracking (automatic header dependency generation)
-include $(ALL_OBJ:.o=.d)
-include $(TEST_VERSION_OBJ:.o=.d)
-include $(TEST_COMMAND_OBJ:.o=.d)

$(OBJ_DIR)/%.d: $(SRC_DIR)/%.cpp
	@mkdir -p $(dir $@)
	@$(CXX) $(CXXFLAGS) $(INCLUDES) -MM -MT $(patsubst %.d,%.o,$@) $< > $@

$(OBJ_DIR)/tests/%.d: $(TEST_DIR)/%.cpp
	@mkdir -p $(dir $@)
	@$(CXX) $(CXXFLAGS) $(INCLUDES) -MM -MT $(patsubst %.d,%.o,$@) $< > $@