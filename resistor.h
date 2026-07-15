#ifndef RESISTOR_H
#define RESISTOR_H

#include "component.h"
#include <string>

class Resistor : public Component {
private:
    double resistance;  // R in ohms

public:
    // Constructor
    Resistor(double R,
         double freq = 0.0,
         const std::string& componentLabel = "R");

    // Destructor
    ~Resistor() override = default;

    // Setter / getter
    void setResistance(double R);
    double getResistance() const;
    void setFrequency(double f) override;
    double getFrequency() const override;
    double getMagnitude() const override;
    double getPhase() const override;

    // Override impedance function
    std::complex<double> getImpedance() const override;

    std::string getSymbol() const override;
};

#endif