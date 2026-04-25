#include <gtest/gtest.h>
#include "node.h"

TEST(NodeTest, Initialization) {
    Node n("A", "10.0.0.1", 24);
    EXPECT_EQ(n.node_id, "A");
    EXPECT_EQ(n.ip_address, "10.0.0.1");
    EXPECT_EQ(n.subnet_prefix, 24);
    
    // Initial routing table should contain only itself
    auto rt = n.get_table();
    EXPECT_EQ(rt.size(), 1);
    EXPECT_EQ(rt["10.0.0.1"].first, "10.0.0.1");
    EXPECT_EQ(rt["10.0.0.1"].second, 0);
}

TEST(NodeTest, AddNeighbor) {
    Node n1("A", "10.0.0.1", 24);
    Node n2("B", "10.0.0.2", 24);
    
    n1.add_neighbor(&n2, 5);
    
    auto rt = n1.get_table();
    EXPECT_EQ(rt.size(), 2);
    EXPECT_EQ(rt["10.0.0.2"].first, "10.0.0.2");
    EXPECT_EQ(rt["10.0.0.2"].second, 5);
    
    EXPECT_EQ(n1.neighbors.size(), 1);
    EXPECT_EQ(n1.neighbors["B"].second, 5);
}
