# Makefile for Job Queue System
# A modular C++ project using FCFS scheduling

# === Compiler Configuration ===
CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -O2
DEBUG_FLAGS = -g -DDEBUG

# === Directory Structure ===
SRC_DIR = src
BUILD_DIR = build
BIN_DIR = bin

# === Target ===
TARGET = $(BIN_DIR)/job_queue

# === Source Files (organized by module) ===
UTILS_SRC = $(wildcard $(SRC_DIR)/utils/*.cpp)
ENTITIES_SRC = $(wildcard $(SRC_DIR)/entities/*.cpp)
CORE_SRC = $(wildcard $(SRC_DIR)/core/*.cpp)
SERVICES_SRC = $(wildcard $(SRC_DIR)/services/*.cpp)
UI_SRC = $(wildcard $(SRC_DIR)/ui/*.cpp)
MAIN_SRC = $(SRC_DIR)/main.cpp

# All source files
SOURCES = $(UTILS_SRC) $(ENTITIES_SRC) $(CORE_SRC) $(SERVICES_SRC) $(UI_SRC) $(MAIN_SRC)

# === Object Files ===
# Flatten object files into build directory
OBJECTS = $(patsubst $(SRC_DIR)/%.cpp,$(BUILD_DIR)/%.o,$(SOURCES))

# === Include Directories ===
INCLUDES = -I$(SRC_DIR)

# === Default Target ===
all: $(TARGET)

# === Debug Build ===
debug: CXXFLAGS += $(DEBUG_FLAGS)
debug: clean $(TARGET)
	@echo "Debug build complete!"

# === Link Executable ===
$(TARGET): $(OBJECTS)
	@mkdir -p $(BIN_DIR)
	@echo "Linking $(TARGET)..."
	$(CXX) $(OBJECTS) -o $@
	@echo "Build successful!"

# === Compile Source Files ===
# Utils
$(BUILD_DIR)/utils/%.o: $(SRC_DIR)/utils/%.cpp
	@mkdir -p $(BUILD_DIR)/utils
	@echo "Compiling $<..."
	$(CXX) $(CXXFLAGS) $(INCLUDES) -c $< -o $@

# Entities
$(BUILD_DIR)/entities/%.o: $(SRC_DIR)/entities/%.cpp
	@mkdir -p $(BUILD_DIR)/entities
	@echo "Compiling $<..."
	$(CXX) $(CXXFLAGS) $(INCLUDES) -c $< -o $@

# Core
$(BUILD_DIR)/core/%.o: $(SRC_DIR)/core/%.cpp
	@mkdir -p $(BUILD_DIR)/core
	@echo "Compiling $<..."
	$(CXX) $(CXXFLAGS) $(INCLUDES) -c $< -o $@

# Services
$(BUILD_DIR)/services/%.o: $(SRC_DIR)/services/%.cpp
	@mkdir -p $(BUILD_DIR)/services
	@echo "Compiling $<..."
	$(CXX) $(CXXFLAGS) $(INCLUDES) -c $< -o $@

# UI
$(BUILD_DIR)/ui/%.o: $(SRC_DIR)/ui/%.cpp
	@mkdir -p $(BUILD_DIR)/ui
	@echo "Compiling $<..."
	$(CXX) $(CXXFLAGS) $(INCLUDES) -c $< -o $@

# Main
$(BUILD_DIR)/main.o: $(SRC_DIR)/main.cpp
	@mkdir -p $(BUILD_DIR)
	@echo "Compiling $<..."
	$(CXX) $(CXXFLAGS) $(INCLUDES) -c $< -o $@

# === Clean ===
clean:
	@echo "Cleaning build artifacts..."
	rm -rf $(BUILD_DIR) $(BIN_DIR)
	@echo "Clean complete!"

# === Run ===
run: $(TARGET)
	@echo "Running Job Queue System..."
	@./$(TARGET)

# === Info ===
info:
	@echo "=== Build Configuration ==="
	@echo "Compiler: $(CXX)"
	@echo "Flags: $(CXXFLAGS)"
	@echo "Sources: $(SOURCES)"
	@echo "Objects: $(OBJECTS)"
	@echo "Target: $(TARGET)"

# === Phony Targets ===
.PHONY: all clean run debug info
