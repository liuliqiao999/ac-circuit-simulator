#ifndef PARALLEL_H
#define PARALLEL_H

#include "component.h"
#include <memory>
#include <vector>
#include <string>

class Parallel : public Component {
private:
    std::vector<std::shared_ptr<Component>> components;

public:
    // Constructor
    Parallel(double freq);

    // Destructor
    ~Parallel() override = default;

    // Add component
    void addComponent(
        const std::shared_ptr<Component>& component
    );
    void setFrequency(double f) override;
    double getFrequency() const override;
    double getMagnitude() const override;
    double getPhase() const override;

    // Equivalent impedance
    std::complex<double> getImpedance() const override;

    std::string getSymbol() const override;
};

#endif