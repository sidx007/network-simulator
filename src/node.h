#ifndef NODE_H
#define NODE_H

#include <string>
#include <map>
#include <vector>
#include <utility>
#include "packet.h"

// Destination -> (Next Hop IP, Cost)
using RoutingTable = std::map<std::string, std::pair<std::string, int>>;

struct RouteEntry {
    std::string dest_ip;
    std::string next_hop_ip;
    int cost;
};

class Node {
public:
    std::string node_id;
    std::string ip_address;
    int subnet_prefix;
    
    RoutingTable routing_table;
    // Neighbor Node ID -> (Neighbor Node Ptr, Link Cost)
    std::map<std::string, std::pair<Node*, int>> neighbors;
    std::vector<std::string> interface_list; // Can just be IPs of neighbors for now

    Node(std::string id, std::string ip, int subnet_prefix);
    
    void add_neighbor(Node* neighbor, int link_cost);
    void receive_packet(Packet pkt);
    void forward_packet(Packet pkt);
    void update_routing_table(const std::vector<RouteEntry>& updates);
    void print_routing_table() const;
    RoutingTable get_table() const;
    
    // Additional helpers
    void remove_neighbor(const std::string& neighbor_id);
};

#endif // NODE_H
