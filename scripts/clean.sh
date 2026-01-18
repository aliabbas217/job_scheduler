#!/bin/bash
# Clean script for Job Queue System
# Usage: ./scripts/clean.sh

PROJECT_ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
cd "$PROJECT_ROOT"

echo "==================================="
echo "  Cleaning Job Queue System"
echo "==================================="

# Run make clean
make clean

# Also remove data file if requested
if [ "$1" = "--all" ]; then
    echo "Removing saved queue data..."
    rm -f queue_data.txt
fi

echo ""
echo "Clean complete!"
