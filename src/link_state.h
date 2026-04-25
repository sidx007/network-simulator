#ifndef LINK_STATE_H
#define LINK_STATE_H

#include "routing_engine.h"

class LinkStateEngine : public RoutingEngine {
public:
    void compute_routes(NetworkTopology& topo) override;
    std::string name() const override { return "Link State (Dijkstra)"; }
};

#endif // LINK_STATE_H
