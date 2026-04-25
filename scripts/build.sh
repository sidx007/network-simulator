#!/bin/bash
set -e

echo "==> Building TCP/IP Routing Simulator"
mkdir -p build
cd build
cmake .. -DCMAKE_BUILD_TYPE=Release
make -j$(nproc)
echo "==> Build complete: ./build/routing_sim"
