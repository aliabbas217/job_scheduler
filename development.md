# Development Guide - Job Queue System

---

## Project Overview
A C++ simulation of an operating system job queue using First Come First Serve (FCFS) scheduling algorithm for Linux platform.

---

## Directory Structure

```
job_queue/
├── src/                    # Source files
│   ├── main.cpp           # Entry point
│   ├── Job.cpp            # Job class implementation
│   ├── Job.h              # Job class header
│   ├── JobQueue.cpp       # JobQueue class implementation
│   └── JobQueue.h         # JobQueue class header
├── include/               # Public header files (if needed)
├── build/                 # Build output directory (gitignored)
├── bin/                   # Compiled executables (gitignored)
├── scripts/               # Build and utility scripts
│   ├── build.sh          # Build script
│   ├── run.sh            # Run script
│   ├── clean.sh          # Clean build artifacts
│   └── test.sh           # Test runner (future)
├── tests/                 # Unit tests (future expansion)
├── docs/                  # Additional documentation
├── Makefile              # Build configuration
├── .gitignore            # Git ignore file
├── project_description.md
├── development.md        # This file
└── README.md             # Project overview and usage
```

---

## Coding Standards

### File Naming Conventions
- **Header files**: Use `.h` extension (e.g., `Job.h`, `JobQueue.h`)
- **Implementation files**: Use `.cpp` extension (e.g., `Job.cpp`, `JobQueue.cpp`)
- **Class names**: PascalCase (e.g., `JobQueue`, `Job`)
- **File names**: Match the primary class name (e.g., `Job.cpp` for `Job` class)

### C++ Coding Style
- **Indentation**: 4 spaces (no tabs)
- **Braces**: Opening brace on same line
- **Naming**:
  - Classes: PascalCase (`JobQueue`)
  - Functions/Methods: camelCase (`addJob()`, `executeNext()`)
  - Variables: camelCase (`jobId`, `executionTime`)
  - Constants: UPPER_SNAKE_CASE (`MAX_QUEUE_SIZE`)
  - Private members: prefix with `m_` (`m_jobList`, `m_queueSize`)
- **Comments**: Use `//` for single-line, `/* */` for multi-line
- **Header guards**: Use `#ifndef/#define/#endif` or `#pragma once`

### Code Organization
```cpp
// Header file structure (.h)
#pragma once

#include <systemHeaders>
#include "localHeaders.h"

class ClassName {
public:
    // Constructors
    // Public methods
    // Public members (avoid if possible)
    
private:
    // Private methods
    // Private members
};
```

---

## Modular Design Principles

### File Length Guidelines (AI Agent-Friendly)

**Maximum File Sizes** (for optimal AI agent readability):
- **Header files (.h)**: 150-200 lines max
- **Implementation files (.cpp)**: 250-300 lines max
- **Main file (main.cpp)**: 100-150 lines max
- **Utility/Helper files**: 200 lines max

**Why limit file size?**
- AI agents have context windows and process files more efficiently when they're focused
- Smaller files are easier to understand, maintain, and debug
- Encourages single responsibility principle
- Faster code reviews and modifications

### Single Responsibility Principle

**One file, one purpose:**
- Each class should be in its own file pair (.h/.cpp)
- Split large classes into smaller, focused components
- Extract helper functions into utility files
- Separate concerns (data, logic, presentation)

**Example Structure for JobQueue:**
```
src/
├── Job.h / Job.cpp                    # Job entity (~100-150 lines total)
├── JobQueue.h / JobQueue.cpp          # Core queue operations (~200 lines total)
├── JobScheduler.h / JobScheduler.cpp  # Scheduling logic (~200 lines total)
├── JobDisplay.h / JobDisplay.cpp      # Display/formatting (~150 lines total)
├── JobValidator.h / JobValidator.cpp  # Input validation (~150 lines total)
├── Utils.h / Utils.cpp                # Helper functions (~150 lines total)
└── main.cpp                           # Entry point, menu system (~100 lines)
```

### Modularization Strategies

#### 1. **Separate Data from Logic**
```cpp
// Job.h - Data structure (50-80 lines)
class Job {
    // Only data members and basic getters/setters
};

// JobOperations.h - Business logic (100-150 lines)
class JobOperations {
    // Complex operations on Job objects
    static void validateJob(const Job& job);
    static void logJobExecution(const Job& job);
};
```

#### 2. **Extract Utility Functions**
When a file approaches 200 lines, extract utilities:
```cpp
// Utils.h - General utilities
namespace Utils {
    void clearScreen();
    void pauseExecution();
    std::string getCurrentTimestamp();
}

// JobUtils.h - Job-specific utilities
namespace JobUtils {
    int generateJobId();
    bool isValidExecutionTime(int time);
    std::string formatJobStatus(JobStatus status);
}
```

#### 3. **Separate UI from Logic**
```cpp
// JobQueueLogic.h - Core business logic
class JobQueueLogic {
    // Queue operations without UI
};

// JobQueueUI.h - User interface
class JobQueueUI {
    // Display and menu handling
    void displayMenu();
    void printQueue(const JobQueueLogic& queue);
};
```

#### 4. **Use Namespaces for Organization**
```cpp
// Config.h
namespace Config {
    const int MAX_QUEUE_SIZE = 100;
    const int MAX_EXECUTION_TIME = 3600;
}

// Constants.h
namespace JobConstants {
    enum class JobStatus { WAITING, RUNNING, COMPLETED };
    const std::string STATUS_NAMES[] = {"Waiting", "Running", "Completed"};
}
```

### Breaking Down Large Functionalities

#### When to Split a Class:
- **Over 200 lines**: Consider splitting responsibilities
- **Multiple concerns**: Separate into focused classes
- **Too many dependencies**: Extract into separate modules
- **Difficult to name**: Likely doing too much

#### Example: JobQueue Decomposition
```
Original JobQueue (500+ lines) → Split into:
├── JobQueue.h/cpp (150 lines)      # Core queue data structure
├── JobScheduler.h/cpp (200 lines)  # FCFS scheduling algorithm
├── JobExecutor.h/cpp (150 lines)   # Job execution simulation
├── QueueDisplay.h/cpp (100 lines)  # Queue visualization
└── QueueStats.h/cpp (100 lines)    # Statistics and metrics
```

### File Organization Best Practices

#### Header File (.h) Structure:
```cpp
#pragma once

// 1. System includes (5-10 lines)
#include <string>
#include <queue>

// 2. Local includes (5-10 lines)
#include "Job.h"

// 3. Constants/Enums (10-20 lines)
namespace QueueConfig {
    const int DEFAULT_SIZE = 50;
}

// 4. Class declaration (80-120 lines)
class JobQueue {
    // Interface only
public:
    // Public methods (declarations only)
    
private:
    // Private members
};

// Total: 100-150 lines
```

#### Implementation File (.cpp) Structure:
```cpp
// 1. Includes (5-10 lines)
#include "JobQueue.h"
#include "Utils.h"

// 2. Anonymous namespace for file-local helpers (20-40 lines)
namespace {
    void helperFunction() {
        // Local to this file only
    }
}

// 3. Class method implementations (150-200 lines)
// Keep each method focused (10-30 lines max)

// Total: 200-250 lines
```

### Method Length Guidelines

**Individual method sizes:**
- **Simple methods**: 5-10 lines (getters, setters, simple logic)
- **Standard methods**: 10-30 lines (typical business logic)
- **Complex methods**: 30-50 lines (algorithmic code, max limit)
- **Over 50 lines**: Extract helper methods or refactor

**Example of method extraction:**
```cpp
// ❌ BAD: One large method (80 lines)
void JobQueue::processAllJobs() {
    // 80 lines of code doing everything
}

// ✅ GOOD: Split into focused methods
void JobQueue::processAllJobs() {
    validateQueue();
    prepareExecution();
    executeJobs();
    generateReport();
}

// Each helper is 10-20 lines
void JobQueue::validateQueue() { /* ... */ }
void JobQueue::prepareExecution() { /* ... */ }
void JobQueue::executeJobs() { /* ... */ }
void JobQueue::generateReport() { /* ... */ }
```

### Recommended File Structure for This Project

```
src/
├── entities/              # Data models (simple, focused)
│   ├── Job.h             # 80 lines
│   └── Job.cpp           # 120 lines
│
├── core/                 # Core business logic
│   ├── JobQueue.h        # 100 lines
│   ├── JobQueue.cpp      # 200 lines
│   ├── Scheduler.h       # 80 lines
│   └── Scheduler.cpp     # 180 lines
│
├── services/             # Business services
│   ├── JobExecutor.h     # 70 lines
│   ├── JobExecutor.cpp   # 150 lines
│   ├── QueueManager.h    # 90 lines
│   └── QueueManager.cpp  # 180 lines
│
├── ui/                   # User interface
│   ├── Display.h         # 60 lines
│   ├── Display.cpp       # 150 lines
│   ├── Menu.h            # 50 lines
│   └── Menu.cpp          # 120 lines
│
├── utils/                # Utilities and helpers
│   ├── Constants.h       # 50 lines (enums, constants)
│   ├── Utils.h           # 60 lines
│   ├── Utils.cpp         # 100 lines
│   ├── Validator.h       # 40 lines
│   └── Validator.cpp     # 80 lines
│
└── main.cpp              # 100-120 lines (entry point, menu loop)
```

### Agent-Friendly Documentation

**In-file documentation for AI agents:**
```cpp
/**
 * @file JobQueue.h
 * @brief Core queue data structure for job management
 * @size ~150 lines
 * @dependencies Job.h
 * @related JobScheduler.h, QueueManager.h
 * 
 * This file contains ONLY the queue data structure.
 * For scheduling logic, see JobScheduler.h
 * For queue operations, see QueueManager.h
 */
```

**Purpose comments at top of each file:**
```cpp
/*
 * PURPOSE: Manages the job queue using STL queue
 * SCOPE: Data structure only, no business logic
 * SIZE LIMIT: 150 lines
 * LAST REVIEWED: 2026-01-18
 */
```

### Refactoring Checklist

**When a file exceeds recommended size:**
- [ ] Identify distinct responsibilities
- [ ] Extract helper functions to Utils
- [ ] Move UI code to separate Display/Menu files
- [ ] Create separate files for complex algorithms
- [ ] Use composition over inheritance
- [ ] Document new file structure
- [ ] Update Makefile if adding new directories

### Benefits of This Approach

**For AI Agents:**
- ✅ Can read entire files in single context window
- ✅ Easier to understand specific functionality
- ✅ Faster to locate relevant code
- ✅ Better accuracy in code modifications
- ✅ Reduced cognitive load per file

**For Developers:**
- ✅ Easier debugging and testing
- ✅ Better code reusability
- ✅ Clearer separation of concerns
- ✅ Simplified collaboration
- ✅ Easier to navigate codebase

---

## Build System

### Makefile Structure
```makefile
# Compiler and flags
CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -O2
DEBUG_FLAGS = -g -DDEBUG

# Directories
SRC_DIR = src
BUILD_DIR = build
BIN_DIR = bin

# Target executable
TARGET = $(BIN_DIR)/job_queue

# Source and object files
SOURCES = $(wildcard $(SRC_DIR)/*.cpp)
OBJECTS = $(SOURCES:$(SRC_DIR)/%.cpp=$(BUILD_DIR)/%.o)

# Default target
all: $(TARGET)

# Debug build
debug: CXXFLAGS += $(DEBUG_FLAGS)
debug: clean $(TARGET)

# Link
$(TARGET): $(OBJECTS)
	@mkdir -p $(BIN_DIR)
	$(CXX) $(OBJECTS) -o $@

# Compile
$(BUILD_DIR)/%.o: $(SRC_DIR)/%.cpp
	@mkdir -p $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Clean
clean:
	rm -rf $(BUILD_DIR) $(BIN_DIR)

# Run
run: $(TARGET)
	./$(TARGET)

.PHONY: all clean run debug
```

### Build Commands
```bash
# Regular build
make

# Debug build
make debug

# Clean build artifacts
make clean

# Build and run
make run
```

---

## Scripts

### scripts/build.sh
```bash
#!/bin/bash
# Build the project

set -e  # Exit on error

echo "Building Job Queue System..."
make clean
make
echo "Build complete! Executable: bin/job_queue"
```

### scripts/run.sh
```bash
#!/bin/bash
# Run the project

set -e

# Build first if needed
if [ ! -f "bin/job_queue" ]; then
    echo "Executable not found. Building..."
    ./scripts/build.sh
fi

echo "Running Job Queue System..."
./bin/job_queue
```

### scripts/clean.sh
```bash
#!/bin/bash
# Clean build artifacts

echo "Cleaning build artifacts..."
make clean
echo "Clean complete!"
```

### Making Scripts Executable
```bash
chmod +x scripts/*.sh
```

---

## Git Workflow

### .gitignore
```
# Build artifacts
build/
bin/
*.o
*.out
*.exe

# Editor files
.vscode/
.idea/
*.swp
*.swo
*~

# OS files
.DS_Store
Thumbs.db

# Compiled binaries
job_queue
a.out

# Debug files
*.dSYM/
```

### Commit Messages
- Use imperative mood: "Add feature" not "Added feature"
- First line: Brief summary (50 chars or less)
- Blank line, then detailed description if needed
- Examples:
  - `Add Job class with status tracking`
  - `Implement FCFS scheduling in JobQueue`
  - `Fix memory leak in job execution`

---

## Development Workflow

### 1. Starting a New Feature
```bash
# Create feature branch (if using git)
git checkout -b feature/job-execution

# Plan the implementation
# - Update this file if structure changes
# - Create necessary classes/files
```

### 2. Implementation Cycle
```bash
# 1. Write code in src/
# 2. Build
make

# 3. Test manually
./bin/job_queue

# 4. Fix errors and rebuild
make clean && make

# 5. Commit when working
git add .
git commit -m "Implement job execution logic"
```

### 3. Testing Changes
```bash
# Quick test
make run

# Debug build for troubleshooting
make debug
gdb ./bin/job_queue
```

---

## Class Design

### Job Class
**File**: `src/Job.h`, `src/Job.cpp`

**Responsibilities**:
- Store job information (ID, name, execution time, status)
- Manage job status transitions (Waiting → Running → Completed)
- Provide getters/setters for job properties

**Key Members**:
- `int m_jobId`
- `std::string m_jobName`
- `int m_executionTime`
- `JobStatus m_status` (enum: WAITING, RUNNING, COMPLETED)

### JobQueue Class
**File**: `src/JobQueue.h`, `src/JobQueue.cpp`

**Responsibilities**:
- Manage queue of jobs (add, remove, display)
- Execute jobs using FCFS scheduling
- Track queue state and statistics

**Key Members**:
- `std::queue<Job>` or custom linked list
- Methods: `addJob()`, `displayQueue()`, `executeNext()`, `isEmpty()`

---

## Execution Model

### Simulation Approach
Since this is a simulation (not actual OS scheduler):
- **Option 1**: Use `sleep()` to simulate execution time
- **Option 2**: Use busy-wait loop with time checks
- **Option 3**: Just mark status changes without actual delay

### Recommended Flow
```cpp
// Pseudo-code for execution
while (!jobQueue.isEmpty()) {
    Job currentJob = jobQueue.front();
    currentJob.setStatus(RUNNING);
    
    // Simulate execution
    sleep(currentJob.getExecutionTime());
    
    currentJob.setStatus(COMPLETED);
    jobQueue.pop();
    
    displayJobStatus(currentJob);
}
```

---

## Quick Reference

### Common Commands
```bash
# Full rebuild
make clean && make

# Build and run
make run

# Debug build
make debug

# Using scripts
./scripts/build.sh
./scripts/run.sh
./scripts/clean.sh

# Check for memory leaks (when implemented)
valgrind --leak-check=full ./bin/job_queue
```

### Compiler Flags Reference
- `-std=c++17`: Use C++17 standard
- `-Wall`: Enable all warnings
- `-Wextra`: Enable extra warnings
- `-O2`: Optimization level 2
- `-g`: Include debug symbols
- `-DDEBUG`: Define DEBUG macro

---

## Best Practices Checklist

### Before Committing
- [ ] Code compiles without warnings
- [ ] Code follows naming conventions
- [ ] Memory leaks checked (if using dynamic allocation)
- [ ] Comments added for complex logic
- [ ] Files placed in correct directories
- [ ] Build artifacts not committed (in .gitignore)

### Code Quality
- [ ] Use RAII for resource management
- [ ] Prefer stack allocation over heap when possible
- [ ] Use const correctness
- [ ] Initialize all variables
- [ ] Check return values and handle errors
- [ ] Avoid magic numbers (use constants)

### Documentation
- [ ] Update README.md if user-facing changes
- [ ] Update this file if workflow changes
- [ ] Add inline comments for non-obvious code
- [ ] Document public API in headers

---

## Troubleshooting

### Build Fails
```bash
# Clean everything and rebuild
make clean
make

# Check compiler version
g++ --version  # Should support C++17

# Verbose build
make VERBOSE=1
```

### Runtime Issues
```bash
# Run with debug build
make debug
gdb ./bin/job_queue

# Check for memory issues
valgrind ./bin/job_queue
```

### Permission Issues
```bash
# Make scripts executable
chmod +x scripts/*.sh

# Make binary executable
chmod +x bin/job_queue
```

---

## Maintenance

### Regular Tasks
- Keep this document updated with structural changes
- Review and refactor code periodically
- Update .gitignore as needed
- Document any deviation from standards with rationale

### Version Control
- Commit frequently with meaningful messages
- Keep commits atomic (one logical change per commit)
- Don't commit build artifacts or binaries
- Use branches for experimental features
