#include "node.h"
#include <iostream>

Node::Node(std::string id, std::string ip, int subnet_prefix)
    : node_id(id), ip_address(ip), subnet_prefix(subnet_prefix) {
    // Initial routing table: distance to self is 0
    routing_table[ip] = {ip, 0};
}

void Node::add_neighbor(Node* neighbor, int link_cost) {
    if (neighbor) {
        neighbors[neighbor->node_id] = {neighbor, link_cost};
        // Add to interfaces
        interface_list.push_back(neighbor->ip_address);
        // Distance to neighbor
        routing_table[neighbor->ip_address] = {neighbor->ip_address, link_cost};
    }
}

void Node::remove_neighbor(const std::string& neighbor_id) {
    if (neighbors.find(neighbor_id) != neighbors.end()) {
        std::string neighbor_ip = neighbors[neighbor_id].first->ip_address;
        neighbors.erase(neighbor_id);
        
        // Remove from interfaces
        for (auto it = interface_list.begin(); it != interface_list.end(); ++it) {
            if (*it == neighbor_ip) {
                interface_list.erase(it);
                break;
            }
        }
        
        // We do NOT immediately delete from routing table here, 
        // the routing protocol will handle convergence.
    }
}

void Node::receive_packet(Packet pkt) {
    pkt.hop_trace.push_back(node_id);
    
    if (pkt.dst_ip == ip_address) {
        std::cout << "[Node " << node_id << "] Received packet from " << pkt.src_ip 
                  << " with payload: " << pkt.payload << "\n";
        return;
    }
    
    forward_packet(pkt);
}

void Node::forward_packet(Packet pkt) {
    if (pkt.ttl <= 0) {
        std::cout << "[Node " << node_id << "] Dropped packet from " << pkt.src_ip 
                  << " to " << pkt.dst_ip << " due to TTL=0\n";
        return;
    }
    
    pkt.ttl--;
    
    auto it = routing_table.find(pkt.dst_ip);
    if (it != routing_table.end() && it->second.second < 999999) { // 999999 is infinity
        std::string next_hop_ip = it->second.first;
        
        // Find neighbor by IP
        Node* next_hop_node = nullptr;
        for (auto const& [nid, n_pair] : neighbors) {
            if (n_pair.first->ip_address == next_hop_ip) {
                next_hop_node = n_pair.first;
                break;
            }
        }
        
        if (next_hop_node) {
            std::cout << "[Node " << node_id << "] Forwarding packet to " << next_hop_node->node_id << "\n";
            next_hop_node->receive_packet(pkt);
        } else {
            std::cout << "[Node " << node_id << "] Destination unreachable: no active link to next hop " << next_hop_ip << "\n";
        }
    } else {
        std::cout << "[Node " << node_id << "] Destination unreachable: no route to " << pkt.dst_ip << "\n";
    }
}

void Node::update_routing_table(const std::vector<RouteEntry>& updates) {
    for (const auto& update : updates) {
        routing_table[update.dest_ip] = {update.next_hop_ip, update.cost};
    }
}

void Node::print_routing_table() const {
    std::cout << "[Routing Table for Node " << node_id << " (" << ip_address << ")]\n";
    for (const auto& [dest, route] : routing_table) {
        std::cout << "  Dest: " << dest << " | Next Hop: " << route.first 
                  << " | Cost: " << route.second << "\n";
    }
}

RoutingTable Node::get_table() const {
    return routing_table;
}
