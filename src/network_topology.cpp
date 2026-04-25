#include "network_topology.h"
#include "json.hpp"
#include <fstream>
#include <iostream>

using json = nlohmann::json;

bool NetworkTopology::load_from_json(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Failed to open topology file: " << filename << "\n";
        return false;
    }

    json topo;
    try {
        file >> topo;
    } catch (const json::parse_error& e) {
        std::cerr << "JSON parse error: " << e.what() << "\n";
        return false;
    }

    // Parse nodes
    if (topo.contains("nodes")) {
        for (const auto& node_data : topo["nodes"]) {
            std::string id = node_data["id"];
            std::string ip = node_data["ip"];
            int prefix = node_data["prefix"];
            nodes[id] = std::make_shared<Node>(id, ip, prefix);
        }
    }

    // Parse links
    if (topo.contains("links")) {
        for (const auto& link_data : topo["links"]) {
            std::string from = link_data["from"];
            std::string to = link_data["to"];
            int cost = link_data["cost"];

            if (nodes.find(from) != nodes.end() && nodes.find(to) != nodes.end()) {
                nodes[from]->add_neighbor(nodes[to].get(), cost);
                nodes[to]->add_neighbor(nodes[from].get(), cost); // Assuming bi-directional links
            }
        }
    }

    return true;
}

void NetworkTopology::fail_link(const std::string& node1_id, const std::string& node2_id) {
    if (nodes.find(node1_id) != nodes.end() && nodes.find(node2_id) != nodes.end()) {
        nodes[node1_id]->remove_neighbor(node2_id);
        nodes[node2_id]->remove_neighbor(node1_id);
        std::cout << "Link failed between " << node1_id << " and " << node2_id << "\n";
    }
}

std::map<std::string, int> NetworkTopology::get_neighbors(const std::string& node_id) const {
    std::map<std::string, int> neighbor_costs;
    if (nodes.find(node_id) != nodes.end()) {
        for (const auto& [n_id, n_pair] : nodes.at(node_id)->neighbors) {
            neighbor_costs[n_id] = n_pair.second;
        }
    }
    return neighbor_costs;
}

void NetworkTopology::print_topology() const {
    std::cout << "Network Topology Nodes:\n";
    for (const auto& [id, node] : nodes) {
        std::cout << "Node " << id << " (" << node->ip_address << ")\n";
        for (const auto& [n_id, n_pair] : node->neighbors) {
            std::cout << "  -> " << n_id << " (cost " << n_pair.second << ")\n";
        }
    }
}
