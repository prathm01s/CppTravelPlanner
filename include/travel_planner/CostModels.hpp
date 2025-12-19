#ifndef COST_MODELS_HPP
#define COST_MODELS_HPP

#include "travel_planner/Models.hpp"
#include <string>

class ICostModel {
public:
    virtual ~ICostModel() = default;
    virtual double calculateCost(const Route& route, const TravelContext& ctx) const = 0;
    virtual std::string getName() const = 0;
};

class DistanceCostModel : public ICostModel {
public:
    double calculateCost(const Route& route, const TravelContext&) const override {
        return static_cast<double>(route.distance);
    }
    std::string getName() const override { return "Distance (km)"; }
};

class TimeCostModel : public ICostModel {
public:
    double calculateCost(const Route& route, const TravelContext&) const override {
        return static_cast<double>(route.duration);
    }
    std::string getName() const override { return "Time (min)"; }
};

class MonetaryCostModel : public ICostModel {
public:
    double calculateCost(const Route& route, const TravelContext&) const override {
        return route.price;
    }
    std::string getName() const override { return "Cost ($)"; }
};

class CO2CostModel : public ICostModel {
public:
    double calculateCost(const Route& route, const TravelContext&) const override {
        return route.calculateCO2();
    }
    std::string getName() const override { return "CO2 Emissions (g)"; }
};

#endif
