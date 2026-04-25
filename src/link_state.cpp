#include "link_state.h"
#include <queue>
#include <limits>
#include <unordered_map>
#include <vector>

void LinkStateEngine::compute_routes(NetworkTopology& topo) {
    // In Link State, each node has a complete picture of the network topology
    // We simulate this by having each node run Dijkstra's over the global topo object.
    
    int INF = std::numeric_limits<int>::max();

    for (auto& [src_id, src_node] : topo.nodes) {
        std::priority_queue<std::pair<int, std::string>, std::vector<std::pair<int, std::string>>, std::greater<>> pq;
        std::unordered_map<std::string, int> dist;
        std::unordered_map<std::string, std::string> prev;

        // Initialize distances
        for (const auto& [node_id, _] : topo.nodes) {
            dist[node_id] = INF;
        }
        
        dist[src_id] = 0;
        pq.push({0, src_id});

        while (!pq.empty()) {
            auto [d, u] = pq.top();
            pq.pop();

            if (d > dist[u]) continue;

            for (const auto& [v, cost] : topo.get_neighbors(u)) {
                if (dist[u] + cost < dist[v]) {
                    dist[v] = dist[u] + cost;
                    prev[v] = u;
                    pq.push({dist[v], v});
                }
            }
        }

        // Build routing table for src_node
        std::vector<RouteEntry> updates;
        
        for (const auto& [dest_id, dest_node] : topo.nodes) {
            if (src_id == dest_id || dist[dest_id] == INF) continue;
            
            // Backtrack to find next hop
            std::string curr = dest_id;
            std::string next_hop_id = curr;
            while (prev.find(curr) != prev.end() && prev[curr] != src_id) {
                curr = prev[curr];
                next_hop_id = curr;
            }
            
            // The next hop is 'curr'
            updates.push_back({dest_node->ip_address, topo.nodes[next_hop_id]->ip_address, dist[dest_id]});
        }
        
        // Update the routing table
        src_node->update_routing_table(updates);
    }
}
