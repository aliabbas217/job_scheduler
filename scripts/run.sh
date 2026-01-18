#!/bin/bash
# Run script for Job Queue System
# Usage: ./scripts/run.sh

set -e  # Exit on error

PROJECT_ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
cd "$PROJECT_ROOT"

# Check if executable exists
if [ ! -f "bin/job_queue" ]; then
    echo "Executable not found. Building..."
    ./scripts/build.sh
fi

echo "Starting Job Queue System..."
echo ""

# Run the application
./bin/job_queue
