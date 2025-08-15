#!/usr/bin/env bash

set -e

if ! command -v cmake &> /dev/null; then
echo "Error cmake is not installed"
exit 1
fi

if ! command -v make &> /dev/null; then
echo "Error make is not installed"
exit 1
fi

echo "Building med2ascii....."
rm -rf build
mkdir build
cd build
cmake ..
make -j"$(sysctl -n hw.ncpu)"

echo "Build completed sucessfully..!"
echo "Run ==> './build/med2ascii --help'  for help" 