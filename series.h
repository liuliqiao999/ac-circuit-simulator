#ifndef SERIES_H
#define SERIES_H

#include "component.h"
#include <memory>
#include <vector>
#include <string>

class Series : public Component {
private:
    std::vector<std::shared_ptr<Component>> components;// Components in series connection

public:
    Series(double freq);// Constructor with frequency parameter

    ~Series() override = default;// rule of zero, no custom destructor needed

    void addComponent(const std::shared_ptr<Component>& component);// Add component to series connection
    void setFrequency(double f) override; // frequency setter
    double getFrequency() const override; // frequency getter
    double getMagnitude() const override; // magnitude of total impedance
    double getPhase() const override;  // phase angle in radians

    std::complex<double> getImpedance() const override;// Total impedance

    std::string getSymbol() const override;// Symbolic representation of series connetion
};

#endif