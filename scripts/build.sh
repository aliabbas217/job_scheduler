#!/bin/bash
# Build script for Job Queue System
# Usage: ./scripts/build.sh [debug]

set -e  # Exit on error

PROJECT_ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
cd "$PROJECT_ROOT"

echo "==================================="
echo "  Building Job Queue System"
echo "==================================="

# Check if debug mode requested
if [ "$1" = "debug" ]; then
    echo "Building in DEBUG mode..."
    make debug
else
    echo "Building in RELEASE mode..."
    make clean
    make
fi

echo ""
echo "Build complete!"
echo "Executable: bin/job_queue"
echo ""
echo "Run with: ./scripts/run.sh"
