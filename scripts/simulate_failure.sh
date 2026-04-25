#!/bin/bash
echo "==> Running link failure simulation..."
# On windows we use the .exe
./build/Debug/routing_sim.exe --topology topologies/topology_ring.json --algo ls --fail-link A:B --verbose || ./build/routing_sim.exe --topology topologies/topology_ring.json --algo ls --fail-link A:B --verbose
echo "==> Done. Check output for re-convergence behavior."
