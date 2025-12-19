#ifndef EVENT_BUS_HPP
#define EVENT_BUS_HPP

#include "travel_planner/Events.hpp"
#include <functional>
#include <unordered_map>
#include <vector>
#include <typeindex>
#include <memory>
#include <algorithm>

class EventBus {
public:
    using Handler = std::function<void(const Event&)>;

    template <typename EventType>
    void subscribe(std::function<void(const EventType&)> handler) {
        handlers[std::type_index(typeid(EventType))].push_back(
            [handler](const Event& event) {
                handler(static_cast<const EventType&>(event));
            }
        );
    }

    void publish(const Event& event) {
        auto it = handlers.find(std::type_index(typeid(event)));
        if (it != handlers.end()) {
            for (const auto& handler : it->second) {
                handler(event);
            }
        }
    }

private:
    std::unordered_map<std::type_index, std::vector<Handler>> handlers;
};

#endif
