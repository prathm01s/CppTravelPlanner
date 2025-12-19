#ifndef GRAPH_HPP
#define GRAPH_HPP

#include <unordered_map>
#include <vector>
#include <string>
#include <utility>
#include <memory>
#include <algorithm>
#include "travel_planner/Exceptions.hpp"

// Generic Graph Class
// T: Node Data Type (e.g., City)
// E: Edge Data Type (e.g., Route)
template <typename T, typename E>
class Graph {
public:
    struct Edge {
        std::string destination;
        E data;
    };

private:
    // Map city name (ID) to Node Data
    std::unordered_map<std::string, T> nodes;
    
    // Adjacency list: city name -> list of edges
    std::unordered_map<std::string, std::vector<Edge>> adj;

public:
    Graph() = default;

    // Move semantics
    Graph(Graph&& other) noexcept = default;
    Graph& operator=(Graph&& other) noexcept = default;

    // Disable copy to encourage efficient usage (optional, but good for large graphs)
    Graph(const Graph&) = default;
    Graph& operator=(const Graph&) = default;

    void addNode(const std::string& id, const T& data) {
        nodes[id] = data;
    }

    void addEdge(const std::string& u, const std::string& v, const E& edgeData, bool bidir = true) {
        if (nodes.find(u) == nodes.end()) throw CityNotFoundException(u);
        if (nodes.find(v) == nodes.end()) throw CityNotFoundException(v);

        adj[u].push_back({v, edgeData});
        if (bidir) {
            adj[v].push_back({u, edgeData});
        }
    }

    bool contains(const std::string& id) const {
        return nodes.find(id) != nodes.end();
    }

    const T& getNode(const std::string& id) const {
        auto it = nodes.find(id);
        if (it == nodes.end()) throw CityNotFoundException(id);
        return it->second;
    }

    const std::vector<Edge>& getNeighbors(const std::string& id) const {
        auto it = adj.find(id);
        if (it == adj.end()) {
            static const std::vector<Edge> empty;
            return empty;
        }
        return it->second;
    }

    std::vector<std::string> getNodeIds() const {
        std::vector<std::string> ids;
        ids.reserve(nodes.size());
        for (const auto& pair : nodes) {
            ids.push_back(pair.first);
        }
        return ids;
    }
    
    // Helper to get all nodes
    const std::unordered_map<std::string, T>& getAllNodes() const {
        return nodes;
    }
};

#endif
