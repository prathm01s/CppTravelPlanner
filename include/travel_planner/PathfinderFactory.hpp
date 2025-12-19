#ifndef PATHFINDER_FACTORY_HPP
#define PATHFINDER_FACTORY_HPP

#include "travel_planner/Pathfinder.hpp"
#include "travel_planner/PathfinderDecorators.hpp"
#include "travel_planner/Models.hpp"
#include <memory>

enum class PathfinderType {
    Dijkstra,
    AStar,
    BFS
};

class PathfinderFactory {
public:
    static std::unique_ptr<IPathfinder<City, Route>> createPathfinder(PathfinderType type, bool enableBenchmark = true) {
        std::unique_ptr<IPathfinder<City, Route>> strategy;

        switch (type) {
            case PathfinderType::Dijkstra:
                strategy = std::make_unique<DijkstraPathfinder>();
                break;
            case PathfinderType::AStar:
                strategy = std::make_unique<AStarPathfinder>();
                break;
            case PathfinderType::BFS:
                strategy = std::make_unique<BFSPathfinder>();
                break;
            default:
                strategy = std::make_unique<DijkstraPathfinder>();
        }

        if (enableBenchmark) {
            return std::make_unique<BenchmarkDecorator<City, Route>>(std::move(strategy));
        }
        return strategy;
    }
};

#endif
