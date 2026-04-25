#include "distance_vector.h"
#include <iostream>

void DistanceVectorEngine::compute_routes(NetworkTopology& topo) {
    bool changed = true;
    int max_iterations = 100; // prevent infinite loops
    int iter = 0;

    // We assume node routing tables are initialized with dist to self = 0, others = infinity
    // Node constructor does this implicitly (only contains self)

    while (changed && iter < max_iterations) {
        changed = false;
        iter++;
        
        // Create a snapshot of routing tables before this iteration's updates
        std::map<std::string, RoutingTable> current_tables;
        for (const auto& [node_id, node] : topo.nodes) {
            current_tables[node_id] = node->get_table();
        }

        // Each node processes updates from neighbors
        for (auto& [node_id, node] : topo.nodes) {
            bool node_changed = false;
            
            for (const auto& [neighbor_id, n_pair] : node->neighbors) {
                int cost_to_neighbor = n_pair.second;
                Node* neighbor = n_pair.first;
                
                // Read from the snapshot of the neighbor's table
                const RoutingTable& neighbor_table = current_tables[neighbor_id];
                
                for (const auto& [dest_ip, route] : neighbor_table) {
                    std::string neighbor_next_hop = route.first;
                    int neighbor_cost = route.second;
                    
                    // Split horizon (with poisoned reverse implicitly by ignoring)
                    // If neighbor uses me to get to dest_ip, ignore its route to dest_ip
                    if (neighbor_next_hop == node->ip_address) {
                        continue;
                    }
                    
                    int new_cost = cost_to_neighbor + neighbor_cost;
                    
                    // If we don't have a route, or the new route is cheaper
                    auto it = node->routing_table.find(dest_ip);
                    if (it == node->routing_table.end() || new_cost < it->second.second) {
                        node->routing_table[dest_ip] = {neighbor->ip_address, new_cost};
                        node_changed = true;
                        changed = true;
                    } 
                    // Handle broken links (count to infinity scenario somewhat mitigated by split horizon)
                    else if (it != node->routing_table.end() && it->second.first == neighbor->ip_address && new_cost > it->second.second) {
                        // If the route we are currently using gets worse, we MUST update our cost
                        node->routing_table[dest_ip].second = new_cost;
                        node_changed = true;
                        changed = true;
                    }
                }
            }
        }
    }
}
