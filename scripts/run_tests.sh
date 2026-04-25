#!/bin/bash
set -e

echo "========================================"
echo "  TCP/IP Routing Simulator Test Suite"
echo "========================================"

# Step 1: Build
echo "[1/4] Building project..."
# Ignore build errors if already built on windows
mkdir -p build && cd build && cmake .. && cmake --build . && cd ..

# Step 2: Run C++ unit tests (Google Test)
echo "[2/4] Running C++ unit tests..."
./build/Debug/routing_sim_tests.exe --gtest_output=xml:tests/reports/cpp_tests.xml || ./build/routing_sim_tests.exe --gtest_output=xml:tests/reports/cpp_tests.xml

# Step 3: Run Python integration tests
echo "[3/4] Running Python integration tests..."
python tests/test_runner.py --suite tests/test_suite.json --verbose

# Step 4: Generate topology visualization
echo "[4/4] Generating topology visualization..."
python python/visualize_topology.py topologies/topology_complex.json

echo ""
echo "========================================"
echo "  All tests complete!"
echo "========================================"
