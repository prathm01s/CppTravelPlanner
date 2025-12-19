#ifndef HISTORY_MANAGER_HPP
#define HISTORY_MANAGER_HPP

#include "travel_planner/Models.hpp"
#include <vector>
#include <string>
#include <iostream>
#include <iomanip>

struct TripRecord {
    std::string source;
    std::string destination;
    int distance;
    double co2;
};

class HistoryManager {
private:
    std::vector<TripRecord> history;

public:
    // Callback function compatible with TravelSystem
    void onPathFound(const PathData& data, const std::string& src, const std::string& dest, double co2) {
        history.push_back({src, dest, data.totalDistance, co2});
    }

    void displayHistory() const {
        std::cout << "\n========================================\n";
        std::cout << "           SEARCH HISTORY               \n";
        std::cout << "========================================\n";
        if (history.empty()) {
            std::cout << "No searches yet.\n";
        } else {
            std::cout << std::left << std::setw(15) << "Source" 
                      << std::setw(15) << "Dest" 
                      << std::setw(10) << "Dist(km)" 
                      << std::setw(10) << "CO2(kg)" << "\n";
            std::cout << "----------------------------------------\n";
            for (const auto& rec : history) {
                std::cout << std::left << std::setw(15) << rec.source 
                          << std::setw(15) << rec.destination 
                          << std::setw(10) << rec.distance 
                          << std::setw(10) << std::fixed << std::setprecision(2) << (rec.co2 / 1000.0) << "\n";
            }
        }
        std::cout << "========================================\n";
    }
};

#endif
