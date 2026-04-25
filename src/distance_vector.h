#ifndef DISTANCE_VECTOR_H
#define DISTANCE_VECTOR_H

#include "routing_engine.h"

class DistanceVectorEngine : public RoutingEngine {
public:
    void compute_routes(NetworkTopology& topo) override;
    std::string name() const override { return "Distance Vector"; }
};

#endif // DISTANCE_VECTOR_H
