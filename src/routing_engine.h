#ifndef ROUTING_ENGINE_H
#define ROUTING_ENGINE_H

#include "network_topology.h"
#include <string>

class RoutingEngine {
public:
    virtual void compute_routes(NetworkTopology& topo) = 0;
    virtual std::string name() const = 0;
    virtual ~RoutingEngine() = default;
};

#endif // ROUTING_ENGINE_H
