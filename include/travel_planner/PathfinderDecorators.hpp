#ifndef PATHFINDER_DECORATORS_HPP
#define PATHFINDER_DECORATORS_HPP

#include "travel_planner/Pathfinder.hpp"
#include "travel_planner/Logger.hpp"
#include <chrono>
#include <memory>
#include <iostream>

// Base Decorator
template <typename T, typename E>
class PathfinderDecorator : public IPathfinder<T, E> {
protected:
    std::unique_ptr<IPathfinder<T, E>> wrapped;
public:
    explicit PathfinderDecorator(std::unique_ptr<IPathfinder<T, E>> p) 
        : wrapped(std::move(p)) {}

    PathResult findPath(const Graph<T, E>& graph, const std::string& start, const std::string& end, const ICostModel& costModel, const TravelContext& ctx) override {
        return wrapped->findPath(graph, start, end, costModel, ctx);
    }
};

// Benchmark Decorator: Measures execution time
template <typename T, typename E>
class BenchmarkDecorator : public PathfinderDecorator<T, E> {
public:
    explicit BenchmarkDecorator(std::unique_ptr<IPathfinder<T, E>> p) 
        : PathfinderDecorator<T, E>(std::move(p)) {}

    PathResult findPath(const Graph<T, E>& graph, const std::string& start, const std::string& end, const ICostModel& costModel, const TravelContext& ctx) override {
        auto startTime = std::chrono::high_resolution_clock::now();
        
        PathResult result = this->wrapped->findPath(graph, start, end, costModel, ctx);
        
        auto endTime = std::chrono::high_resolution_clock::now();
        auto duration = std::chrono::duration_cast<std::chrono::microseconds>(endTime - startTime).count();
        
        std::string msg = "Pathfinding completed in " + std::to_string(duration) + " microseconds.";
        LOG_INFO(msg);
        std::cout << "   [Performance] " << msg << "\n";
        
        return result;
    }
};

#endif
