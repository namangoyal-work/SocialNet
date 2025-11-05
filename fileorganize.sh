#!/bin/bash

# HEADER FILE SETUP SCRIPT
# This script verifies and organizes all header files

echo "=========================================="
echo "  Header File Setup & Verification"
echo "=========================================="
echo ""

PROJECT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
cd "$PROJECT_DIR"

echo "Project Directory: $PROJECT_DIR"
echo ""

# Step 1: Check if include folder exists
echo "Step 1: Checking include folder..."
if [ -d "include" ]; then
    echo "✓ include/ folder exists"
    COUNT=$(ls -1 include/*.hpp 2>/dev/null | wc -l)
    echo "  Current files in include/: $COUNT"
    ls -1 include/ 2>/dev/null || echo "  (empty or no .hpp files)"
else
    echo "✗ include/ folder does NOT exist"
    echo "  Creating include/ folder..."
    mkdir -p include
    echo "✓ Created"
fi
echo ""

# Step 2: List all .hpp files in project
echo "Step 2: Finding all .hpp files in project..."
find . -name "*.hpp" -type f 2>/dev/null | sort

echo ""

# Step 3: Check if files are somewhere else
echo "Step 3: Checking if headers might be in wrong location..."
find . -maxdepth 2 -name "*.hpp" -type f -exec ls -lh {} \; 2>/dev/null | awk '{print $NF, "(" $5 ")"}'

echo ""

# Step 4: Instructions
echo "Step 4: SOLUTION"
echo "----"
echo ""
echo "Your header files need to be in the 'include/' folder."
echo ""
echo "If they are located elsewhere, use these commands to copy them:"
echo ""
echo "  Copy FROM current directory (if .hpp files are in root):"
echo "  cp *.hpp include/"
echo ""
echo "  Copy FROM src folder (if accidentally placed there):"
echo "  cp src/*.hpp include/"
echo ""
echo "  Or manually move them using Finder:"
echo "  1. Open Finder"
echo "  2. Navigate to SocialNetSimulator folder"
echo "  3. Drag all .hpp files into the include/ subfolder"
echo ""
echo "After moving files, run:"
echo "  ./build-mac-DEFINITIVE.sh"
echo ""

# Step 5: Verify setup is correct
echo "=========================================="
echo "What we expect to see:"
echo "=========================================="
echo ""
echo "ls include/"
echo "Should output:"
echo "  AvlNode.hpp"
echo "  AvlTree.hpp"
echo "  CommandParser.hpp"
echo "  Graph.hpp"
echo "  Post.hpp"
echo "  SocialNetwork.hpp"
echo "  User.hpp"
echo "  Utils.hpp"
echo ""

ls include/ 2>/dev/null || echo "(include folder is empty!)"
