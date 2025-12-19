#ifndef EVENTS_HPP
#define EVENTS_HPP

#include <chrono>
#include <string>
#include <vector>
#include "travel_planner/Models.hpp"

struct Event {
    virtual ~Event() = default;
    std::chrono::system_clock::time_point timestamp = std::chrono::system_clock::now();
};

struct RouteComputedEvent : public Event {
    PathData pathData;
    std::string source;
    std::string destination;
    std::string costPolicyName;

    RouteComputedEvent(PathData data, std::string src, std::string dest, std::string policy)
        : pathData(std::move(data)), source(std::move(src)), destination(std::move(dest)), costPolicyName(std::move(policy)) {}
};

struct GraphUpdatedEvent : public Event {
    enum class UpdateType { LOADED, NODE_ADDED, EDGE_REMOVED };
    UpdateType type;
    std::string details;

    GraphUpdatedEvent(UpdateType t, std::string d) : type(t), details(std::move(d)) {}
};

struct CommandFailedEvent : public Event {
    std::string commandName;
    std::string reason;

    CommandFailedEvent(std::string cmd, std::string r) : commandName(std::move(cmd)), reason(std::move(r)) {}
};

#endif
