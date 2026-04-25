#ifndef NETWORK_TOPOLOGY_H
#define NETWORK_TOPOLOGY_H

#include <string>
#include <map>
#include <vector>
#include <memory>
#include "node.h"

class NetworkTopology {
public:
    std::map<std::string, std::shared_ptr<Node>> nodes;
    
    // Loads topology from a JSON file
    bool load_from_json(const std::string& filename);
    
    // Simulate link failure
    void fail_link(const std::string& node1_id, const std::string& node2_id);
    
    // Helper to get neighbor costs for a node (useful for Link State)
    std::map<std::string, int> get_neighbors(const std::string& node_id) const;

    // Optional: Print all nodes
    void print_topology() const;
};

#endif // NETWORK_TOPOLOGY_H
