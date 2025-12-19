#ifndef PATHFINDER_HPP
#define PATHFINDER_HPP

#include "travel_planner/graph.hpp"
#include "travel_planner/Models.hpp"
#include "travel_planner/Exceptions.hpp"
#include "travel_planner/CostModels.hpp"
#include <vector>
#include <string>
#include <queue>
#include <unordered_map>
#include <limits>
#include <algorithm>
#include <memory>
#include <optional>

// Result type using std::optional (C++17)
using PathResult = std::optional<PathData>;

// Strategy Interface
template <typename T, typename E>
class IPathfinder {
public:
    virtual ~IPathfinder() = default;
    virtual PathResult findPath(const Graph<T, E>& graph, const std::string& start, const std::string& end, const ICostModel& costModel, const TravelContext& ctx) = 0;
};

// Dijkstra Implementation
class DijkstraPathfinder : public IPathfinder<City, Route> {
public:
    PathResult findPath(const Graph<City, Route>& graph, const std::string& start, const std::string& end, const ICostModel& costModel, const TravelContext& ctx) override {
        if (!graph.contains(start)) throw CityNotFoundException(start);
        if (!graph.contains(end)) throw CityNotFoundException(end);

        using pii = std::pair<double, std::string>;
        std::priority_queue<pii, std::vector<pii>, std::greater<>> pq;
        std::unordered_map<std::string, double> dist;
        std::unordered_map<std::string, std::string> parent;

        // Initialize distances
        for (const auto& id : graph.getNodeIds()) {
            dist[id] = std::numeric_limits<double>::max();
        }

        dist[start] = 0;
        pq.push({0, start});

        while (!pq.empty()) {
            auto [d, u] = pq.top();
            pq.pop();

            if (d > dist[u]) continue;
            if (u == end) break; 

            for (const auto& edge : graph.getNeighbors(u)) {
                const std::string& v = edge.destination;
                double weight = costModel.calculateCost(edge.data, ctx);

                if (dist[u] + weight < dist[v]) {
                    dist[v] = dist[u] + weight;
                    parent[v] = u;
                    pq.push({dist[v], v});
                }
            }
        }

        if (dist[end] == std::numeric_limits<double>::max()) {
            return std::nullopt;
        }

        // Reconstruct path
        std::vector<std::string> path;
        std::string curr = end;
        double totalCO2 = 0.0;
        int totalDistance = 0;
        int totalDuration = 0;
        
        while (curr != start) {
            path.push_back(curr);
            // Calculate CO2 for the edge we just traversed (backwards)
            // We need to find the edge from parent[curr] to curr
            std::string p = parent[curr];
            for(const auto& edge : graph.getNeighbors(p)) {
                if(edge.destination == curr) {
                    totalCO2 += edge.data.calculateCO2();
                    totalDistance += edge.data.distance;
                    totalDuration += edge.data.duration;
                    break;
                }
            }
            curr = p;
        }
        path.push_back(start);
        std::reverse(path.begin(), path.end());

        return PathData{ path, dist[end], totalCO2, totalDistance, totalDuration };
    }
};

// BFS Implementation (Ignores Cost Model for pathfinding, but calculates cost for result)
class BFSPathfinder : public IPathfinder<City, Route> {
public:
    PathResult findPath(const Graph<City, Route>& graph, const std::string& start, const std::string& end, const ICostModel& costModel, const TravelContext& ctx) override {
        if (!graph.contains(start)) throw CityNotFoundException(start);
        
        std::queue<std::string> q;
        std::unordered_map<std::string, std::string> parent;
        std::unordered_map<std::string, bool> visited;

        q.push(start);
        visited[start] = true;
        bool found = false;

        while(!q.empty()){
            std::string u = q.front();
            q.pop();

            if(u == end){
                found = true;
                break;
            }

            for(const auto& edge : graph.getNeighbors(u)){
                if(!visited[edge.destination]){
                    visited[edge.destination] = true;
                    parent[edge.destination] = u;
                    q.push(edge.destination);
                }
            }
        }

        if(!found) return std::nullopt;

        std::vector<std::string> path;
        std::string curr = end;
        while(curr != start){
            path.push_back(curr);
            curr = parent[curr];
        }
        path.push_back(start);
        std::reverse(path.begin(), path.end());

        // Calculate total cost based on the model for the found path
        double totalCost = 0;
        double totalCO2 = 0;
        int totalDistance = 0;
        int totalDuration = 0;
        for(size_t i=0; i<path.size()-1; ++i){
            for(const auto& edge : graph.getNeighbors(path[i])){
                if(edge.destination == path[i+1]){
                    totalCost += costModel.calculateCost(edge.data, ctx);
                    totalCO2 += edge.data.calculateCO2();
                    totalDistance += edge.data.distance;
                    totalDuration += edge.data.duration;
                    break;
                }
            }
        }

        return PathData{ path, totalCost, totalCO2, totalDistance, totalDuration };
    }
};

// A* Implementation
class AStarPathfinder : public IPathfinder<City, Route> {
public:
    PathResult findPath(const Graph<City, Route>& graph, const std::string& start, const std::string& end, const ICostModel& costModel, const TravelContext& ctx) override {
        if (!graph.contains(start)) throw CityNotFoundException(start);
        if (!graph.contains(end)) throw CityNotFoundException(end);

        using pii = std::pair<double, std::string>;
        std::priority_queue<pii, std::vector<pii>, std::greater<>> pq;
        
        std::unordered_map<std::string, double> g_score; 
        std::unordered_map<std::string, std::string> parent;

        for (const auto& id : graph.getNodeIds()) {
            g_score[id] = std::numeric_limits<double>::max();
        }

        const City& targetCity = graph.getNode(end);

        g_score[start] = 0;
        // Heuristic: Admissible heuristics for different cost models
        // Distance: Haversine distance (already implemented)
        // Time: Distance / Max Speed (Flight ~900 km/h)
        // Money: Distance * Min Price per km (Train ~0.2/km)
        // CO2: Distance * Min CO2 per km (Train ~40g/km)
        
        auto calculateHeuristic = [&](const std::string& node) -> double {
            double dist = graph.getNode(node).distanceTo(targetCity);
            std::string modelName = costModel.getName();
            
            if (modelName == "Distance (km)") {
                return dist;
            } else if (modelName == "Time (min)") {
                // Max speed ~900 km/h = 15 km/min
                return dist / 15.0;
            } else if (modelName == "Cost (USD)") {
                // Min price ~0.2 per km
                return dist * 0.2;
            } else if (modelName == "CO2 Emissions (g)") {
                // Min CO2 ~40g per km
                return dist * 40.0;
            }
            return 0.0;
        };

        double initialH = calculateHeuristic(start);
        pq.push({0 + initialH, start});

        while (!pq.empty()) {
            auto [f, u] = pq.top();
            pq.pop();

            if (f > g_score[u] + calculateHeuristic(u) + 0.0001) continue; // Optimization: Skip outdated entries
            if (u == end) break;

            for (const auto& edge : graph.getNeighbors(u)) {
                const std::string& v = edge.destination;
                double weight = costModel.calculateCost(edge.data, ctx);
                
                double tentative_g = g_score[u] + weight;

                if (tentative_g < g_score[v]) {
                    parent[v] = u;
                    g_score[v] = tentative_g;
                    
                    double h = calculateHeuristic(v);
                    pq.push({tentative_g + h, v});
                }
            }
        }

        if (g_score[end] == std::numeric_limits<double>::max()) {
            return std::nullopt;
        }

        // Reconstruct path
        std::vector<std::string> path;
        std::string curr = end;
        double totalCO2 = 0.0;
        int totalDistance = 0;
        int totalDuration = 0;
        while (curr != start) {
            path.push_back(curr);
            std::string p = parent[curr];
            for(const auto& edge : graph.getNeighbors(p)) {
                if(edge.destination == curr) {
                    totalCO2 += edge.data.calculateCO2();
                    totalDistance += edge.data.distance;
                    totalDuration += edge.data.duration;
                    break;
                }
            }
            curr = p;
        }
        path.push_back(start);
        std::reverse(path.begin(), path.end());

        return PathData{ path, g_score[end], totalCO2, totalDistance, totalDuration };
    }
};

#endif
