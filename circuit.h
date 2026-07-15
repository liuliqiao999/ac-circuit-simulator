#ifndef CIRCUIT_H
#define CIRCUIT_H

#include "component.h"
#include <complex>
#include <memory>
#include <string>

class Circuit {
public:
    std::string name;                    // Circuit name, the user can set up the name of the circuit
    bool switchState;                    // true = closed circuit, false = open circuit
    std::complex<double> inputVoltage;   // Input AC voltage
    std::shared_ptr<Component> network;  // Top-level circuit network

    // Constructor
    Circuit(const std::string& circuitName,
            std::complex<double> voltage,
            bool state = true);

    // Connect network to circuit
    void setNetwork(const std::shared_ptr<Component>& net);

    // Circuit calculations
    std::complex<double> getTotalImpedance() const;
    double getMagnitude() const;
    double getPhase() const;
    std::complex<double> getCurrent() const;

    // Print circuit information
    void printReport() const;
};

#endif