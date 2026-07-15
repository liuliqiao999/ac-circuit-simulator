#ifndef INDUCTOR_H
#define INDUCTOR_H

#include "component.h"
#include <string>

class Inductor : public Component {
private:
    double inductance;   // Henry

public:
    // Constructor
    Inductor(double L,
         double freq,
         const std::string& componentLabel = "L");

    // Destructor
    ~Inductor() override = default;

    // Setter / getter
    void setInductance(double L);
    double getInductance() const;
    void setFrequency(double f) override;
    double getFrequency() const override;
    double getMagnitude() const override;
    double getPhase() const override;

    // Override impedance function
    std::complex<double> getImpedance() const override;

    std::string getSymbol() const override;
};

#endif