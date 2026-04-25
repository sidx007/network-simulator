#include <gtest/gtest.h>
#include "distance_vector.h"
#include "network_topology.h"

TEST(DistanceVectorTest, BasicConvergence) {
    NetworkTopology topo;
    topo.nodes["A"] = std::make_shared<Node>("A", "10.0.0.1", 24);
    topo.nodes["B"] = std::make_shared<Node>("B", "10.0.0.2", 24);
    topo.nodes["C"] = std::make_shared<Node>("C", "10.0.0.3", 24);
    
    topo.nodes["A"]->add_neighbor(topo.nodes["B"].get(), 1);
    topo.nodes["B"]->add_neighbor(topo.nodes["A"].get(), 1);
    
    topo.nodes["B"]->add_neighbor(topo.nodes["C"].get(), 2);
    topo.nodes["C"]->add_neighbor(topo.nodes["B"].get(), 2);
    
    DistanceVectorEngine dv;
    dv.compute_routes(topo);
    
    auto rt_a = topo.nodes["A"]->get_table();
    EXPECT_EQ(rt_a["10.0.0.3"].second, 3);
    EXPECT_EQ(rt_a["10.0.0.3"].first, "10.0.0.2");
}
