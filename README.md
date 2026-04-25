# TCP/IP Routing Simulator

A custom TCP/IP Routing Simulator built in C++ that simulates a network of nodes, implements Distance Vector and Link State routing protocols, and is tested via Python scripts and Bash automation.

## Architecture

The project is structured with a core C++ simulator that handles node behavior, packet forwarding, and routing algorithms (Distance Vector and Link State). Topologies are loaded from JSON files, and a Python test runner validates the routing tables.

## Requirements

- CMake 3.14+
- C++17 Compiler
- Python 3.10+ (with `networkx` and `matplotlib` for visualization)

## Build Instructions

```bash
mkdir build
cd build
cmake ..
cmake --build .
```

## Running the Simulator

Run Distance Vector on a ring topology:
```bash
./build/Debug/routing_sim.exe --topology topologies/topology_ring.json --algo dv --verbose
```

Simulate Link Failure:
```bash
./build/Debug/routing_sim.exe --topology topologies/topology_ring.json --algo ls --fail-link A:B --verbose
```

## Testing

Run C++ unit tests:
```bash
./build/Debug/routing_sim_tests.exe
```

Run Python integration tests:
```bash
python tests/test_runner.py --suite tests/test_suite.json --verbose
```

## Visualization

Generate a visualization of the topology (saved to `topology_visualization.png`):
```bash
python python/visualize_topology.py topologies/topology_complex.json
```
