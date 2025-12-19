#ifndef MODELS_HPP
#define MODELS_HPP

#include <string>
#include <iostream>
#include <cmath>

enum class TransportMode {
    Car,
    Train,
    Flight
};

inline std::string modeToString(TransportMode mode) {
    switch (mode) {
        case TransportMode::Car: return "Car";
        case TransportMode::Train: return "Train";
        case TransportMode::Flight: return "Flight";
        default: return "Unknown";
    }
}

struct City {
    std::string name;
    double latitude;
    double longitude;

    // Default constructor
    City() : name(""), latitude(0.0), longitude(0.0) {}
    
    // Parameterized constructor
    City(std::string n, double lat = 0.0, double lon = 0.0) 
        : name(std::move(n)), latitude(lat), longitude(lon) {}

    bool operator==(const City& other) const {
        return name == other.name;
    }

    // Haversine Formula to calculate distance between two cities in km
    double distanceTo(const City& other) const {
        constexpr double R = 6371.0; // Earth radius in km
        constexpr double TO_RAD = M_PI / 180.0;

        double dLat = (other.latitude - latitude) * TO_RAD;
        double dLon = (other.longitude - longitude) * TO_RAD;
        double lat1 = latitude * TO_RAD;
        double lat2 = other.latitude * TO_RAD;

        double a = std::sin(dLat / 2) * std::sin(dLat / 2) +
                   std::sin(dLon / 2) * std::sin(dLon / 2) * std::cos(lat1) * std::cos(lat2);
        double c = 2 * std::atan2(std::sqrt(a), std::sqrt(1 - a));

        return R * c;
    }
};

struct Route {
    int distance; // km
    int duration; // minutes
    double price; // USD/EUR etc.
    TransportMode mode;

    Route(int d = 0, int t = 0, TransportMode m = TransportMode::Car, double p = 0.0) 
        : distance(d), duration(t), price(p), mode(m) {
            // Auto-calculate price if 0 based on mode (simple heuristic)
            if (price == 0.0) {
                switch(mode) {
                    case TransportMode::Car: price = d * 0.5; break;
                    case TransportMode::Train: price = d * 0.2; break;
                    case TransportMode::Flight: price = d * 0.8 + 50; break;
                }
            }
        }

    // Calculate CO2 Emissions (g)
    // Car: ~120g/km, Train: ~40g/km, Flight: ~250g/km
    double calculateCO2() const {
        switch (mode) {
            case TransportMode::Car: return distance * 120.0;
            case TransportMode::Train: return distance * 40.0;
            case TransportMode::Flight: return distance * 250.0;
            default: return 0.0;
        }
    }
};

struct PathData {
    std::vector<std::string> path;
    double totalCost; // Generic cost (could be dist, time, money)
    double totalCO2;  // Explicit CO2 tracking
    int totalDistance; // Explicit Distance tracking (km)
    int totalDuration; // Explicit Duration tracking (min)
};

struct TravelContext {
    double maxPrice = 10000.0;
    double maxTime = 10000.0;
};

#endif
