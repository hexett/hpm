# Package Manager Build System
# Copyright (c) 2026

# Project name
PROJECT = hpm
VERSION = 0.1.0

# Compiler and flags
CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -Wpedantic -O2
DEBUGFLAGS = -g -O0 -DDEBUG
INCLUDES = -Iinclude -I/usr/include
LDFLAGS = -lgit2 -lcurl -lpthread

# Directories
SRC_DIR = src
INCLUDE_DIR = include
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
MAIN_SRC = $(SRC_DIR)/main.cpp

ALL_SRC = $(CORE_SRC) $(GIT_SRC) $(PLATFORM_SRC) $(NETWORK_SRC) $(CLI_SRC) $(MAIN_SRC)

# Object files
CORE_OBJ = $(patsubst $(SRC_DIR)/%.cpp,$(OBJ_DIR)/%.o,$(CORE_SRC))
GIT_OBJ = $(patsubst $(SRC_DIR)/%.cpp,$(OBJ_DIR)/%.o,$(GIT_SRC))
PLATFORM_OBJ = $(patsubst $(SRC_DIR)/%.cpp,$(OBJ_DIR)/%.o,$(PLATFORM_SRC))
NETWORK_OBJ = $(patsubst $(SRC_DIR)/%.cpp,$(OBJ_DIR)/%.o,$(NETWORK_SRC))
CLI_OBJ = $(patsubst $(SRC_DIR)/%.cpp,$(OBJ_DIR)/%.o,$(CLI_SRC))
MAIN_OBJ = $(OBJ_DIR)/main.o

ALL_OBJ = $(CORE_OBJ) $(GIT_OBJ) $(PLATFORM_OBJ) $(NETWORK_OBJ) $(CLI_OBJ) $(MAIN_OBJ)

# Test files
TEST_SRC = $(wildcard $(TEST_DIR)/*.cpp)
TEST_OBJ = $(patsubst $(TEST_DIR)/%.cpp,$(OBJ_DIR)/tests/%.o,$(TEST_SRC))
TEST_BIN = $(BIN_DIR)/run_tests

# Output binary
TARGET = $(BIN_DIR)/$(PROJECT)

# Colors for output
RED = \033[0;31m
GREEN = \033[0;32m
YELLOW = \033[0;33m
BLUE = \033[0;34m
NC = \033[0m # No Color

# Default target
.PHONY: all
all: $(TARGET)

# Create necessary directories
$(OBJ_DIR) $(BIN_DIR) $(OBJ_DIR)/core $(OBJ_DIR)/git $(OBJ_DIR)/platform $(OBJ_DIR)/network $(OBJ_DIR)/cli $(OBJ_DIR)/tests:
	@mkdir -p $@

# Compile main executable
$(TARGET): $(ALL_OBJ) | $(BIN_DIR)
	@echo "$(GREEN)Linking $(PROJECT)...$(NC)"
	@$(CXX) $(CXXFLAGS) $(ALL_OBJ) -o $@ $(LDFLAGS)
	@echo "$(GREEN)Build complete: $(TARGET)$(NC)"

# Compile object files
$(OBJ_DIR)/%.o: $(SRC_DIR)/%.cpp | $(OBJ_DIR) $(OBJ_DIR)/core $(OBJ_DIR)/git $(OBJ_DIR)/platform $(OBJ_DIR)/network $(OBJ_DIR)/cli
	@echo "$(BLUE)Compiling $<...$(NC)"
	@$(CXX) $(CXXFLAGS) $(INCLUDES) -c $< -o $@

# Debug build
.PHONY: debug
debug: CXXFLAGS += $(DEBUGFLAGS)
debug: clean $(TARGET)
	@echo "$(YELLOW)Debug build complete$(NC)"

# Test compilation
$(OBJ_DIR)/tests/%.o: $(TEST_DIR)/%.cpp | $(OBJ_DIR)/tests
	@echo "$(BLUE)Compiling test $<...$(NC)"
	@$(CXX) $(CXXFLAGS) $(INCLUDES) -c $< -o $@

$(TEST_BIN): $(TEST_OBJ) $(filter-out $(MAIN_OBJ),$(ALL_OBJ)) | $(BIN_DIR)
	@echo "$(GREEN)Linking tests...$(NC)"
	@$(CXX) $(CXXFLAGS) $^ -o $@ $(LDFLAGS)
	@echo "$(GREEN)Test build complete$(NC)"

# Run tests
.PHONY: test
test: $(TEST_BIN)
	@echo "$(YELLOW)Running tests...$(NC)"
	@$(TEST_BIN)

# Clean build artifacts
.PHONY: clean
clean:
	@echo "$(RED)Cleaning build artifacts...$(NC)"
	@rm -rf $(BUILD_DIR)
	@echo "$(GREEN)Clean complete$(NC)"

# Install
.PHONY: install
install: $(TARGET)
	@echo "$(YELLOW)Installing $(PROJECT) to $(INSTALL_PREFIX)/bin...$(NC)"
	@install -d $(INSTALL_PREFIX)/bin
	@install -m 755 $(TARGET) $(INSTALL_PREFIX)/bin/
	@echo "$(GREEN)Installation complete$(NC)"

# Uninstall
.PHONY: uninstall
uninstall:
	@echo "$(RED)Uninstalling $(PROJECT)...$(NC)"
	@rm -f $(INSTALL_PREFIX)/bin/$(PROJECT)
	@echo "$(GREEN)Uninstall complete$(NC)"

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
	@echo "$(GREEN)compile_commands.json generated$(NC)"

# Check dependencies
.PHONY: check-deps
check-deps:
	@echo "$(YELLOW)Checking dependencies...$(NC)"
	@which $(CXX) > /dev/null || (echo "$(RED)g++ not found!$(NC)" && exit 1)
	@pkg-config --exists libgit2 || (echo "$(RED)libgit2 not found!$(NC)" && exit 1)
	@pkg-config --exists libcurl || (echo "$(RED)libcurl not found!$(NC)" && exit 1)
	@echo "$(GREEN)All dependencies satisfied$(NC)"

# Format code (requires clang-format)
.PHONY: format
format:
	@echo "$(YELLOW)Formatting code...$(NC)"
	@find $(SRC_DIR) $(INCLUDE_DIR) $(TEST_DIR) -name "*.cpp" -o -name "*.hpp" | xargs clang-format -i
	@echo "$(GREEN)Formatting complete$(NC)"

# Static analysis (requires cppcheck)
.PHONY: analyze
analyze:
	@echo "$(YELLOW)Running static analysis...$(NC)"
	@cppcheck --enable=all --std=c++17 --suppress=missingIncludeSystem $(SRC_DIR)

# Show build info
.PHONY: info
info:
	@echo "$(BLUE)Project: $(PROJECT) v$(VERSION)$(NC)"
	@echo "$(BLUE)Compiler: $(CXX)$(NC)"
	@echo "$(BLUE)Flags: $(CXXFLAGS)$(NC)"
	@echo "$(BLUE)Source files: $(words $(ALL_SRC))$(NC)"
	@echo "$(BLUE)Install prefix: $(INSTALL_PREFIX)$(NC)"

# Help target
.PHONY: help
help:
	@echo "$(BLUE)Available targets:$(NC)"
	@echo "  $(GREEN)all$(NC)              - Build the project (default)"
	@echo "  $(GREEN)debug$(NC)            - Build with debug symbols"
	@echo "  $(GREEN)test$(NC)             - Build and run tests"
	@echo "  $(GREEN)clean$(NC)            - Remove build artifacts"
	@echo "  $(GREEN)install$(NC)          - Install to $(INSTALL_PREFIX)"
	@echo "  $(GREEN)uninstall$(NC)        - Remove installed files"
	@echo "  $(GREEN)run$(NC)              - Build and run the program"
	@echo "  $(GREEN)check-deps$(NC)       - Check for required dependencies"
	@echo "  $(GREEN)format$(NC)           - Format code with clang-format"
	@echo "  $(GREEN)analyze$(NC)          - Run static analysis with cppcheck"
	@echo "  $(GREEN)compile_commands$(NC) - Generate compile_commands.json"
	@echo "  $(GREEN)info$(NC)             - Show build information"
	@echo "  $(GREEN)help$(NC)             - Show this help message"

# Dependency tracking (automatic header dependency generation)
-include $(ALL_OBJ:.o=.d)
-include $(TEST_OBJ:.o=.d)

$(OBJ_DIR)/%.d: $(SRC_DIR)/%.cpp
	@mkdir -p $(dir $@)
	@$(CXX) $(CXXFLAGS) $(INCLUDES) -MM -MT $(patsubst %.d,%.o,$@) $< > $@

$(OBJ_DIR)/tests/%.d: $(TEST_DIR)/%.cpp
	@mkdir -p $(dir $@)
	@$(CXX) $(CXXFLAGS) $(INCLUDES) -MM -MT $(patsubst %.d,%.o,$@) $< > $@