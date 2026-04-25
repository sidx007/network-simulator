#!/usr/bin/env python3
"""
TCP/IP Routing Simulator - Test Runner
Launches C++ simulator, validates routing table output, reports pass/fail.
"""

import subprocess
import json
import sys
import argparse
from pathlib import Path
import os

# Since we build on Windows, the binary might be in build/Debug/routing_sim.exe
SIMULATOR_BINARY_PATH = "build/Debug/routing_sim.exe"
if not os.path.exists(SIMULATOR_BINARY_PATH):
    SIMULATOR_BINARY_PATH = "build/routing_sim.exe"

class SimulatorTestCase:
    def __init__(self, name, topology, algorithm, expected_routes):
        self.name = name
        self.topology = topology
        self.algorithm = algorithm  # "dv" or "ls"
        self.expected_routes = expected_routes  # {node: {dest: (next_hop, cost)}}

    def run(self):
        cmd = [SIMULATOR_BINARY_PATH, "--topology", self.topology, "--algo", self.algorithm, "--json-output"]
        try:
            result = subprocess.run(
                cmd,
                capture_output=True, text=True, timeout=10
            )
            if result.returncode != 0:
                return False, f"Simulator crashed: {result.stderr}\nStdout: {result.stdout}"
            
            try:
                actual = json.loads(result.stdout)
                return self.validate(actual)
            except json.JSONDecodeError as e:
                return False, f"Failed to parse JSON output: {e}\nRaw output: {result.stdout}"
        except Exception as e:
             return False, f"Error running simulator: {e}"

    def validate(self, actual_output):
        for node, expected_table in self.expected_routes.items():
            actual_table = actual_output.get(node, {})
            for dest, (exp_hop, exp_cost) in expected_table.items():
                if dest not in actual_table:
                    return False, f"FAIL [{self.name}]: Node {node} missing route to {dest}"
                act_hop, act_cost = actual_table[dest]
                if act_cost != exp_cost:
                    return False, f"FAIL [{self.name}]: Node {node}→{dest}: expected cost {exp_cost}, got {act_cost}"
        return True, f"PASS [{self.name}]"


def load_test_suite(suite_file):
    with open(suite_file) as f:
        return json.load(f)


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--suite", default="tests/test_suite.json", help="Test suite file")
    parser.add_argument("--verbose", action="store_true")
    args = parser.parse_args()

    suite = load_test_suite(args.suite)
    passed, failed = 0, 0

    for test_def in suite["tests"]:
        tc = SimulatorTestCase(**test_def)
        ok, msg = tc.run()
        print(msg)
        if ok:
            passed += 1
        else:
            failed += 1

    print(f"\n{'='*40}")
    print(f"Results: {passed} passed, {failed} failed out of {passed+failed} tests")
    sys.exit(0 if failed == 0 else 1)


if __name__ == "__main__":
    main()
