#include <gtest/gtest.h>
#include "travel_planner/graph.hpp"
#include "travel_planner/Models.hpp"
#include "travel_planner/Pathfinder.hpp"
#include "travel_planner/CostModels.hpp"

// Test Fixture for Graph
class GraphTest : public ::testing::Test {
protected:
    Graph<City, Route> g;

    void SetUp() override {
        g.addNode("A", City("A"));
        g.addNode("B", City("B"));
        g.addEdge("A", "B", Route(10));
    }
};

TEST_F(GraphTest, ContainsNodes) {
    EXPECT_TRUE(g.contains("A"));
    EXPECT_TRUE(g.contains("B"));
    EXPECT_FALSE(g.contains("C"));
}

TEST_F(GraphTest, NeighborsCorrect) {
    auto neighbors = g.getNeighbors("A");
    ASSERT_EQ(neighbors.size(), 1);
    EXPECT_EQ(neighbors[0].destination, "B");
}

// Test Fixture for Pathfinder
class PathfinderTest : public ::testing::Test {
protected:
    Graph<City, Route> g;
    DistanceCostModel costModel;
    TravelContext ctx;

    void SetUp() override {
        // Use very small coordinates so heuristic (distance) is < edge weights
        // 0.0001 degrees is approx 11 meters.
        g.addNode("A", City("A", 0, 0));
        g.addNode("B", City("B", 0.0001, 0));
        g.addNode("C", City("C", 0.0002, 0));
        
        g.addEdge("A", "B", Route(10));
        g.addEdge("B", "C", Route(20));
        g.addEdge("A", "C", Route(100)); // Longer direct path
    }
};

TEST_F(PathfinderTest, DijkstraFindsShortestPath) {
    DijkstraPathfinder dijkstra;
    auto result = dijkstra.findPath(g, "A", "C", costModel, ctx);

    ASSERT_TRUE(result.has_value());
    EXPECT_EQ(result->totalCost, 30); // 10 + 20
    EXPECT_EQ(result->path.size(), 3); // A -> B -> C
}

TEST_F(PathfinderTest, AStarFindsShortestPath) {
    AStarPathfinder astar;
    auto result = astar.findPath(g, "A", "C", costModel, ctx);

    ASSERT_TRUE(result.has_value());
    EXPECT_EQ(result->totalCost, 30);
    EXPECT_EQ(result->path.size(), 3);
}

TEST_F(PathfinderTest, BFSFindsMinHops) {
    BFSPathfinder bfs;
    // BFS ignores weights, so it might take A->C (1 hop) even if cost is 100
    // But wait, BFS finds shortest path in unweighted graph (min edges).
    // A->C is 1 edge. A->B->C is 2 edges.
    // So BFS should choose A->C.
    
    auto result = bfs.findPath(g, "A", "C", costModel, ctx);
    
    ASSERT_TRUE(result.has_value());
    EXPECT_EQ(result->path.size(), 2); // A -> C
    EXPECT_EQ(result->totalCost, 100); // Cost of that path
}

TEST(HaversineTest, CalculationReasonable) {
    City ny("New York", 40.7128, -74.0060);
    City london("London", 51.5074, -0.1278);
    
    double dist = ny.distanceTo(london);
    // Approx distance is 5570 km
    EXPECT_GT(dist, 5500);
    EXPECT_LT(dist, 5600);
}

int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
