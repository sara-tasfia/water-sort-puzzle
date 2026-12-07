#!/bin/bash
# Linux / macOS / Git Bash: ./run.sh
cd "$(dirname "$0")"
g++ -std=c++17 src/water_sort.cpp -o water_sort || exit 1
./water_sort
