#ifndef SUBSCRIBERS_HPP
#define SUBSCRIBERS_HPP

#include "travel_planner/EventBus.hpp"
#include "travel_planner/Logger.hpp"
#include "travel_planner/HistoryManager.hpp"
#include <iostream>

class LoggingSubscriber {
public:
    void onRouteComputed(const RouteComputedEvent& e) {
        LOG_INFO("Route computed: " + e.source + " -> " + e.destination + 
                 " using " + e.costPolicyName + ". Cost: " + std::to_string(e.pathData.totalCost));
    }

    void onGraphUpdated(const GraphUpdatedEvent& e) {
        LOG_INFO("Graph updated: " + e.details);
    }
    
    void onCommandFailed(const CommandFailedEvent& e) {
        LOG_ERROR("Command " + e.commandName + " failed: " + e.reason);
    }
};

class HistorySubscriber {
private:
    HistoryManager& historyManager;
public:
    explicit HistorySubscriber(HistoryManager& hm) : historyManager(hm) {}

    void onRouteComputed(const RouteComputedEvent& e) {
        historyManager.onPathFound(e.pathData, e.source, e.destination, e.pathData.totalCO2); 
    }
};

class MetricsSubscriber {
private:
    int routeQueries = 0;
public:
    void onRouteComputed(const RouteComputedEvent& e) {
        routeQueries++;
    }
    
    void printMetrics() const {
        std::cout << "\n[Metrics] Total Route Queries: " << routeQueries << "\n";
    }
};

#endif
