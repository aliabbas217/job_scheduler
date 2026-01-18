# Job Queue System - Shell Command Executor

A C++ job queue system that executes **real shell commands** using the **First Come First Serve (FCFS)** scheduling algorithm.

## Overview

Queue shell commands and execute them in FCFS order. Commands are run using `popen()` with full output capture and exit code tracking.

## Features

- ✅ Add shell commands to the queue
- ✅ Execute commands in FCFS order
- ✅ Capture command output and exit codes
- ✅ Track job status (Waiting, Running, Completed, Failed)
- ✅ Save/Load queue for session recovery
- ✅ Timestamp-based unique job IDs

## Requirements

- **OS**: Linux
- **Compiler**: g++ with C++17 support
- **Make**: GNU Make

## Quick Start

```bash
# Build
make

# Run
make run
```

## Usage Example

```
Enter your choice: 1
Enter job name: List files
Enter shell command: ls -la

Enter your choice: 1
Enter job name: Show date
Enter shell command: date

Enter your choice: 3
======================================================================
Job #123456789: List files
======================================================================

[RUNNING] List files
Command: ls -la
----------------------------------------
[COMPLETED] Exit code: 0

Output:
total 48
drwxr-xr-x 5 user user 4096 Jan 18 10:00 .
...
```

## Menu Options

1. **Add New Job** - Queue a shell command
2. **Display Queue** - View all pending jobs
3. **Execute Next** - Run the next job in queue
4. **Execute All** - Run all queued jobs
5. **Save Queue** - Save to file
6. **Load Queue** - Restore from file
7. **Exit** - Save and exit

## Directory Structure

```
src/
├── entities/Job.h/.cpp        # Job with command, status, exit code
├── core/JobQueue.h/.cpp       # FIFO queue
├── core/Scheduler.h/.cpp      # FCFS scheduling
├── services/JobExecutor.h/.cpp # popen() command execution
├── services/QueueManager.h/.cpp # High-level orchestration
├── ui/Display.h/.cpp          # Output formatting
├── ui/Menu.h/.cpp             # Interactive menu
├── utils/Constants.h          # Config and enums
├── utils/Utils.h/.cpp         # Helpers
├── utils/Validator.h/.cpp     # Input validation
└── main.cpp                   # Entry point
```

## Build Commands

```bash
make           # Build
make run       # Build and run
make clean     # Clean artifacts
make debug     # Debug build
```

## How It Works

1. Jobs are added to a queue with a name and shell command
2. The FCFS scheduler selects the front job
3. `JobExecutor` runs the command using `popen()`
4. stdout and stderr are captured
5. Exit code determines success (0) or failure (non-zero)
6. Job is removed from queue after execution

## Safety Note

Commands are executed as-is. Only run trusted commands. Basic validation rejects obviously dangerous patterns like `rm -rf /`.

## See Also

- [development.md](development.md) - Coding standards and guidelines
- [project_description.md](project_description.md) - Original project proposal
