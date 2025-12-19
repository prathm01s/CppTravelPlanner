#ifndef COMMANDS_HPP
#define COMMANDS_HPP

#include "travel_planner/TravelSystem.hpp"
#include "travel_planner/PathfinderFactory.hpp"
#include "travel_planner/HistoryManager.hpp"
#include "travel_planner/CostModels.hpp"
#include <iostream>
#include <string>
#include <memory>
#include <limits>

// Command Interface
class ICommand {
public:
    virtual ~ICommand() = default;
    virtual void execute() = 0;
    virtual std::string getDescription() const = 0;
};

// Concrete Commands

class LoadDataCommand : public ICommand {
private:
    TravelSystem& system;
public:
    explicit LoadDataCommand(TravelSystem& sys) : system(sys) {}
    
    void execute() override {
        std::string cityFile, routeFile;
        std::cout << "Enter cities filename (default: cities.txt): ";
        std::cin >> cityFile;
        std::cout << "Enter routes filename (default: routes.txt): ";
        std::cin >> routeFile;
        
        if (cityFile == ".") cityFile = "cities.txt";
        if (routeFile == ".") routeFile = "routes.txt";
        
        system.loadData(cityFile, routeFile);
    }
    
    std::string getDescription() const override { return "Load Data Files"; }
};

class ListCitiesCommand : public ICommand {
private:
    TravelSystem& system;
public:
    explicit ListCitiesCommand(TravelSystem& sys) : system(sys) {}
    
    void execute() override {
        system.listCities();
    }
    
    std::string getDescription() const override { return "List Available Cities"; }
};

class FindRouteCommand : public ICommand {
private:
    TravelSystem& system;
    PathfinderType type;
    std::string name;
public:
    FindRouteCommand(TravelSystem& sys, PathfinderType t, std::string n) 
        : system(sys), type(t), name(std::move(n)) {}
    
    void execute() override {
        std::string src, dest;
        std::cout << "Enter Source City: ";
        std::cin >> src;
        std::cout << "Enter Destination City: ";
        std::cin >> dest;
        
        // Select Cost Model
        std::cout << "Select Optimization Criteria:\n";
        std::cout << "1. Distance (km)\n";
        std::cout << "2. Time (min)\n";
        std::cout << "3. Cost ($)\n";
        std::cout << "4. CO2 Emissions (g)\n";
        int choice;
        std::cin >> choice;

        std::unique_ptr<ICostModel> costModel;
        switch(choice) {
            case 1: costModel = std::make_unique<DistanceCostModel>(); break;
            case 2: costModel = std::make_unique<TimeCostModel>(); break;
            case 3: costModel = std::make_unique<MonetaryCostModel>(); break;
            case 4: costModel = std::make_unique<CO2CostModel>(); break;
            default: costModel = std::make_unique<DistanceCostModel>(); break;
        }

        // Use Factory to create strategy
        auto strategy = PathfinderFactory::createPathfinder(type, true); // Benchmark enabled
        system.setPathfindingStrategy(std::move(strategy));
        
        system.findShortestPath(src, dest, *costModel);
    }
    
    std::string getDescription() const override { return "Plan Route (" + name + ")"; }
};

class ShowHistoryCommand : public ICommand {
private:
    HistoryManager& history;
public:
    explicit ShowHistoryCommand(HistoryManager& hist) : history(hist) {}
    
    void execute() override {
        history.displayHistory();
    }
    
    std::string getDescription() const override { return "Show Search History"; }
};

class ExitCommand : public ICommand {
public:
    void execute() override {
        std::cout << "Exiting application...\n";
        exit(0);
    }
    std::string getDescription() const override { return "Exit"; }
};

#endif
