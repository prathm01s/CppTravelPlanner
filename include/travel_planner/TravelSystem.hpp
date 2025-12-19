#ifndef TRAVEL_SYSTEM_HPP
#define TRAVEL_SYSTEM_HPP

#include "travel_planner/graph.hpp"
#include "travel_planner/Models.hpp"
#include "travel_planner/Pathfinder.hpp"
#include "travel_planner/Exceptions.hpp"
#include "travel_planner/Logger.hpp"
#include "travel_planner/EventBus.hpp"
#include "travel_planner/CostModels.hpp"
#include <string>
#include <iostream>
#include <fstream>
#include <sstream>
#include <memory>
#include <iomanip>
#include <future>
#include <thread>
#include <functional>
#include <numeric>

class TravelSystem {
private:
    // Using the generic graph with City and Route
    Graph<City, Route> graph;
    
    // Strategy pointer
    std::unique_ptr<IPathfinder<City, Route>> pathfinder;
    
    // Event Bus
    std::shared_ptr<EventBus> eventBus;

    bool graphLoaded;

public:
    explicit TravelSystem(std::shared_ptr<EventBus> bus) : eventBus(bus), graphLoaded(false) {
        // Default strategy
        pathfinder = std::make_unique<DijkstraPathfinder>();
    }

    void setPathfindingStrategy(std::unique_ptr<IPathfinder<City, Route>> strategy) {
        pathfinder = std::move(strategy);
    }

    // Helper to parse transport mode
    TransportMode parseMode(const std::string& s) {
        if (s == "Car") return TransportMode::Car;
        if (s == "Train") return TransportMode::Train;
        if (s == "Flight") return TransportMode::Flight;
        return TransportMode::Car;
    }

    void loadData(const std::string& cityFile, const std::string& routeFile) {
        LOG_INFO("Starting async data load...");
        
        // Launch loading tasks asynchronously
        auto loadFuture = std::async(std::launch::async, [this, cityFile, routeFile]() {
            
            // 1. Load Cities
            std::ifstream cFile(cityFile);
            if (!cFile.is_open()) throw FileLoadException(cityFile);
            
            std::string line;
            while (std::getline(cFile, line)) {
                if (line.empty() || line[0] == '#') continue;
                std::stringstream ss(line);
                std::string name;
                double lat, lon;
                if (ss >> name >> lat >> lon) {
                    graph.addNode(name, City(name, lat, lon));
                }
            }
            cFile.close();
            LOG_INFO("Cities loaded from " + cityFile);

            // 2. Load Routes
            std::ifstream rFile(routeFile);
            if (!rFile.is_open()) throw FileLoadException(routeFile);
            
            while (std::getline(rFile, line)) {
                if (line.empty() || line[0] == '#') continue;
                std::stringstream ss(line);
                std::string u, v, modeStr;
                int dist, duration;
                
                // Format: Src Dest Dist Duration Mode
                if (ss >> u >> v >> dist >> duration >> modeStr) {
                    if (graph.contains(u) && graph.contains(v)) {
                        Route route(dist, duration, parseMode(modeStr));
                        graph.addEdge(u, v, route);
                    }
                }
            }
            rFile.close();
            LOG_INFO("Routes loaded from " + routeFile);
            
            return true;
        });

        try {
            // Wait for completion
            if (loadFuture.get()) {
                graphLoaded = true;
                std::cout << "Data loaded successfully.\n";
                eventBus->publish(GraphUpdatedEvent{GraphUpdatedEvent::UpdateType::LOADED, "Loaded " + cityFile + " and " + routeFile});
            }
        } catch (const std::exception& e) {
            std::string err = std::string("Data load failed: ") + e.what();
            LOG_ERROR(err);
            eventBus->publish(CommandFailedEvent{"LoadData", err});
            throw; // Re-throw to be caught by main
        }
    }

    void findShortestPath(const std::string& source, const std::string& destination, const ICostModel& costModel) {
        if (!graphLoaded) {
            std::cout << "Please load a map first.\n";
            eventBus->publish(CommandFailedEvent{"FindRoute", "Graph not loaded"});
            return;
        }

        LOG_INFO("Finding path from " + source + " to " + destination + " optimizing " + costModel.getName());

        try {
            TravelContext ctx; // Default context for now
            PathResult result = pathfinder->findPath(graph, source, destination, costModel, ctx);

            if (!result.has_value()) {
                LOG_WARN("No path found between " + source + " and " + destination);
                eventBus->publish(CommandFailedEvent{"FindRoute", "No path found"});
                throw NoPathFoundException(source, destination);
            }

            const auto& data = result.value();

            std::cout << "\n----------------------------------------\n";
            std::cout << "Optimal Route (" << costModel.getName() << "): " << source << " -> " << destination << "\n";
            std::cout << "Total Cost: " << data.totalCost << "\n";
            std::cout << "Est. CO2 Emission: " << std::fixed << std::setprecision(2) << (data.totalCO2 / 1000.0) << " kg\n";
            
            std::cout << "Path: ";
            for (size_t i = 0; i < data.path.size(); ++i) {
                std::cout << data.path[i] << (i < data.path.size() - 1 ? " -> " : "");
            }
            std::cout << "\n----------------------------------------\n";

            // Publish Event
            eventBus->publish(RouteComputedEvent(data, source, destination, costModel.getName()));

        } catch (const TravelException& e) {
            std::cerr << "Error: " << e.what() << "\n";
            eventBus->publish(CommandFailedEvent{"FindRoute", e.what()});
        }
    }

    void listCities() const {
        if (!graphLoaded) {
            std::cout << "No map loaded.\n";
            return;
        }
        std::cout << "\nAvailable Cities:\n";
        auto cities = graph.getNodeIds();
        for (const auto& city : cities) {
            std::cout << "- " << city << "\n";
        }
    }
};

#endif
