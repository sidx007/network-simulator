#include <gtest/gtest.h>
#include "link_state.h"
#include "network_topology.h"

TEST(LinkStateTest, DijkstraShortestPath) {
    NetworkTopology topo;
    topo.nodes["A"] = std::make_shared<Node>("A", "10.0.0.1", 24);
    topo.nodes["B"] = std::make_shared<Node>("B", "10.0.0.2", 24);
    topo.nodes["C"] = std::make_shared<Node>("C", "10.0.0.3", 24);
    topo.nodes["D"] = std::make_shared<Node>("D", "10.0.0.4", 24);
    
    // A-B=1, B-C=2, C-D=1, A-D=10
    topo.nodes["A"]->add_neighbor(topo.nodes["B"].get(), 1);
    topo.nodes["B"]->add_neighbor(topo.nodes["A"].get(), 1);
    
    topo.nodes["B"]->add_neighbor(topo.nodes["C"].get(), 2);
    topo.nodes["C"]->add_neighbor(topo.nodes["B"].get(), 2);
    
    topo.nodes["C"]->add_neighbor(topo.nodes["D"].get(), 1);
    topo.nodes["D"]->add_neighbor(topo.nodes["C"].get(), 1);
    
    topo.nodes["A"]->add_neighbor(topo.nodes["D"].get(), 10);
    topo.nodes["D"]->add_neighbor(topo.nodes["A"].get(), 10);
    
    LinkStateEngine ls;
    ls.compute_routes(topo);
    
    auto rt_a = topo.nodes["A"]->get_table();
    EXPECT_EQ(rt_a["10.0.0.4"].second, 4); // Path A->B->C->D cost 1+2+1=4
    EXPECT_EQ(rt_a["10.0.0.4"].first, "10.0.0.2"); // Next hop is B
}
