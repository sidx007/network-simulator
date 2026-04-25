#ifndef PACKET_H
#define PACKET_H

#include <string>
#include <vector>

struct Packet {
    std::string src_ip;
    std::string dst_ip;
    std::string payload;
    int ttl;              // Time-To-Live (decremented at each hop)
    int packet_id;
    std::vector<std::string> hop_trace;  // Path taken
};

#endif // PACKET_H
