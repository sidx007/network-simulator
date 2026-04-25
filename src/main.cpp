#include "network_topology.h"
#include "distance_vector.h"
#include "link_state.h"
#include <iostream>
#include <string>
#include <memory>
#include "json.hpp"

using json = nlohmann::json;

int main(int argc, char* argv[]) {
    std::string topology_file = "";
    std::string algo = "dv";
    bool verbose = false;
    bool json_output = false;
    std::string fail_link = "";

    // Parse CLI arguments
    for (int i = 1; i < argc; ++i) {
        std::string arg = argv[i];
        if (arg == "--topology" && i + 1 < argc) {
            topology_file = argv[++i];
        } else if (arg == "--algo" && i + 1 < argc) {
            algo = argv[++i];
        } else if (arg == "--verbose") {
            verbose = true;
        } else if (arg == "--json-output") {
            json_output = true;
        } else if (arg == "--fail-link" && i + 1 < argc) {
            fail_link = argv[++i];
        }
    }

    if (topology_file.empty()) {
        std::cerr << "Usage: " << argv[0] << " --topology <file.json> [--algo <dv|ls>] [--verbose] [--json-output] [--fail-link <A:B>]\n";
        return 1;
    }

    NetworkTopology topo;
    if (!topo.load_from_json(topology_file)) {
        return 1;
    }

    if (verbose) {
        std::cout << "Loaded topology from " << topology_file << "\n";
        topo.print_topology();
    }

    std::unique_ptr<RoutingEngine> engine;
    if (algo == "ls") {
        engine = std::make_unique<LinkStateEngine>();
    } else {
        engine = std::make_unique<DistanceVectorEngine>();
    }

    if (verbose) {
        std::cout << "Running routing algorithm: " << engine->name() << "\n";
    }

    engine->compute_routes(topo);

    if (!fail_link.empty()) {
        size_t colon_pos = fail_link.find(':');
        if (colon_pos != std::string::npos) {
            std::string n1 = fail_link.substr(0, colon_pos);
            std::string n2 = fail_link.substr(colon_pos + 1);
            if (verbose) std::cout << "Simulating failure of link " << n1 << ":" << n2 << "\n";
            topo.fail_link(n1, n2);
            engine->compute_routes(topo);
        }
    }

    if (json_output) {
        json j_out;
        for (const auto& [node_id, node] : topo.nodes) {
            json node_table;
            for (const auto& [dest_ip, route] : node->routing_table) {
                // Ignore route to self if cost is 0
                if (dest_ip == node->ip_address && route.second == 0) continue;
                // Add route to JSON output
                node_table[dest_ip] = {route.first, route.second};
            }
            j_out[node_id] = node_table;
        }
        std::cout << j_out.dump(2) << "\n";
    } else if (verbose) {
        for (const auto& [node_id, node] : topo.nodes) {
            node->print_routing_table();
        }
    }

    return 0;
}
