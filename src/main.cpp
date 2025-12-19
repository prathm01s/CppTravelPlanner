#include <iostream>
#include <string>
#include <vector>
#include <memory>
#include <limits>
#include "travel_planner/TravelSystem.hpp"
#include "travel_planner/Exceptions.hpp"
#include "travel_planner/Logger.hpp"
#include "travel_planner/Commands.hpp"
#include "travel_planner/HistoryManager.hpp"
#include "travel_planner/EventBus.hpp"
#include "travel_planner/Subscribers.hpp"

void clearInput() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

class Menu {
private:
    std::vector<std::unique_ptr<ICommand>> commands;
public:
    void addCommand(std::unique_ptr<ICommand> cmd) {
        commands.push_back(std::move(cmd));
    }

    void display() const {
        std::cout << "\n========================================\n";
        std::cout << "       TRAVEL PLANNER SYSTEM v6.0       \n";
        std::cout << "========================================\n";
        for (size_t i = 0; i < commands.size(); ++i) {
            std::cout << (i + 1) << ". " << commands[i]->getDescription() << "\n";
        }
        std::cout << "========================================\n";
        std::cout << "Enter your choice: ";
    }

    void executeCommand(size_t index) {
        if (index > 0 && index <= commands.size()) {
            try {
                commands[index - 1]->execute();
            } catch (const TravelException& e) {
                std::cerr << "Error: " << e.what() << "\n";
                LOG_ERROR(e.what());
            } catch (const std::exception& e) {
                std::cerr << "Unexpected Error: " << e.what() << "\n";
                LOG_ERROR(e.what());
            }
        } else {
            std::cout << "Invalid choice.\n";
        }
    }
};

int main(int argc, char* argv[]) {
    // 1. Initialize Event Bus
    auto eventBus = std::make_shared<EventBus>();

    // 2. Initialize Core Systems
    TravelSystem system(eventBus);
    HistoryManager history;
    Menu menu;

    // 3. Initialize Subscribers
    auto loggingSubscriber = std::make_shared<LoggingSubscriber>();
    auto historySubscriber = std::make_shared<HistorySubscriber>(history);
    auto metricsSubscriber = std::make_shared<MetricsSubscriber>();

    // 4. Subscribe to Events
    eventBus->subscribe<RouteComputedEvent>([loggingSubscriber](const RouteComputedEvent& e) {
        loggingSubscriber->onRouteComputed(e);
    });
    eventBus->subscribe<GraphUpdatedEvent>([loggingSubscriber](const GraphUpdatedEvent& e) {
        loggingSubscriber->onGraphUpdated(e);
    });
    eventBus->subscribe<CommandFailedEvent>([loggingSubscriber](const CommandFailedEvent& e) {
        loggingSubscriber->onCommandFailed(e);
    });

    eventBus->subscribe<RouteComputedEvent>([historySubscriber](const RouteComputedEvent& e) {
        historySubscriber->onRouteComputed(e);
    });

    eventBus->subscribe<RouteComputedEvent>([metricsSubscriber](const RouteComputedEvent& e) {
        metricsSubscriber->onRouteComputed(e);
    });

    LOG_INFO("Application started (v6.0 Event-Driven).");

    // Setup Commands
    menu.addCommand(std::make_unique<LoadDataCommand>(system));
    menu.addCommand(std::make_unique<ListCitiesCommand>(system));
    menu.addCommand(std::make_unique<FindRouteCommand>(system, PathfinderType::Dijkstra, "Dijkstra"));
    menu.addCommand(std::make_unique<FindRouteCommand>(system, PathfinderType::AStar, "A* Search"));
    menu.addCommand(std::make_unique<FindRouteCommand>(system, PathfinderType::BFS, "BFS - Min Hops"));
    menu.addCommand(std::make_unique<ShowHistoryCommand>(history));
    menu.addCommand(std::make_unique<ExitCommand>());

    // Auto-load
    try {
        system.loadData("cities.txt", "routes.txt");
    } catch (...) {
        LOG_WARN("Default files not found.");
    }

    while (true) {
        menu.display();
        int choice;
        if (!(std::cin >> choice)) {
            std::cout << "Invalid input. Please enter a number.\n";
            clearInput();
            continue;
        }
        menu.executeCommand(choice);
        
        // Optional: Print metrics periodically or on exit
        // metricsSubscriber->printMetrics();
    }

    return 0;
}
