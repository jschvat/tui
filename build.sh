#!/bin/bash

# ModernTUI Build Script

set -e

echo "Building ModernTUI Library..."

# Create build directory
if [ ! -d "build" ]; then
    mkdir build
fi

cd build

# Configure with CMake
echo "Configuring with CMake..."
cmake .. -DCMAKE_BUILD_TYPE=Release

# Build the library
echo "Building library..."
make -j$(nproc 2>/dev/null || echo 2)

echo ""
echo "Build completed successfully!"
echo ""
echo "To run the demo:"
echo "  cd build"
echo "  ./demo"
echo ""
echo "To install the library:"
echo "  sudo make install"