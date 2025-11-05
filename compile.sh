#!/bin/bash

# Compilation script for SocialNet Simulator
# This script compiles all source files and creates the executable

echo "========================================="
echo "  SocialNet Simulator - Compilation"
echo "========================================="

# Create directories if they don't exist
mkdir -p build
mkdir -p bin

echo "Compiling source files..."

# Compile all .cpp files to object files
g++ -std=c++17 -Wall -Wextra -Wpedantic -g -Iinclude -c src/Post.cpp -o build/Post.o
g++ -std=c++17 -Wall -Wextra -Wpedantic -g -Iinclude -c src/AvlNode.cpp -o build/AvlNode.o
g++ -std=c++17 -Wall -Wextra -Wpedantic -g -Iinclude -c src/AvlTree.cpp -o build/AvlTree.o
g++ -std=c++17 -Wall -Wextra -Wpedantic -g -Iinclude -c src/User.cpp -o build/User.o
g++ -std=c++17 -Wall -Wextra -Wpedantic -g -Iinclude -c src/Utils.cpp -o build/Utils.o
g++ -std=c++17 -Wall -Wextra -Wpedantic -g -Iinclude -c src/Graph.cpp -o build/Graph.o
g++ -std=c++17 -Wall -Wextra -Wpedantic -g -Iinclude -c src/SocialNetwork.cpp -o build/SocialNetwork.o
g++ -std=c++17 -Wall -Wextra -Wpedantic -g -Iinclude -c src/CommandParser.cpp -o build/CommandParser.o
g++ -std=c++17 -Wall -Wextra -Wpedantic -g -Iinclude -c src/main.cpp -o build/main.o

# Check if compilation was successful
if [ $? -ne 0 ]; then
    echo "ERROR: Compilation failed!"
    exit 1
fi

echo "Linking object files..."

# Link all object files into executable
g++ build/Post.o build/AvlNode.o build/AvlTree.o build/User.o build/Utils.o build/Graph.o build/SocialNetwork.o build/CommandParser.o build/main.o -o bin/socialnet

# Check if linking was successful
if [ $? -ne 0 ]; then
    echo "ERROR: Linking failed!"
    exit 1
fi

echo "========================================="
echo "  Compilation successful!"
echo "  Executable: bin/socialnet"
echo "========================================="
echo ""
echo "To run the program:"
echo "  ./bin/socialnet"
echo ""
