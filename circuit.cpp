// circuit
#include "circuit.h"
#include <cmath>
#include <complex>
#include <iostream>
#include <stdexcept>

// Constructor
Circuit::Circuit(const std::string& circuitName,
                 std::complex<double> voltage,
                 bool state)
    : name(circuitName),
      switchState(state),
      inputVoltage(voltage),
      network(nullptr)
{
}

// Connect top-level network
void Circuit::setNetwork(const std::shared_ptr<Component>& net)
{
    if (!net) {
        throw std::invalid_argument(
            "Circuit network cannot be null."
        );
    }

    network = net;
}

// Get total impedance from network
std::complex<double> Circuit::getTotalImpedance() const
{
    if (!network) {
        throw std::runtime_error(
            "No network connected to circuit."
        );
    }

    return network->getImpedance();
}

// Magnitude of total impedance
double Circuit::getMagnitude() const
{
    return std::abs(getTotalImpedance());
}

// Phase angle of total impedance
double Circuit::getPhase() const
{
    return std::arg(getTotalImpedance());
}

// Calculate current using I = V / Z
std::complex<double> Circuit::getCurrent() const
{
    constexpr double tolerance = 1e-12;

    // Open circuit: no current flows
    if (!switchState) {
        return std::complex<double>(0.0, 0.0);
    }

    std::complex<double> Z = getTotalImpedance();

    // Short circuit protection
    if (std::abs(Z) < tolerance) {
        throw std::runtime_error(
            "Short circuit detected: total impedance is approximately zero."
        );
    }

    return inputVoltage / Z;
}

// Print full circuit report
void Circuit::printReport() const
{
    std::cout << "\n========== Circuit Report ==========\n";

    std::cout << "Circuit name: "
              << name << std::endl;

    std::cout << "Switch state: "
              << (switchState ? "ON" : "OFF")
              << std::endl;

    std::cout << "Input voltage: "
              << inputVoltage << " V"
              << std::endl;

    if (network) {
        std::cout << "Circuit diagram: "
                  << network->getSymbol()
                  << std::endl;
    }

    std::cout << "Total impedance: "
              << getTotalImpedance()
              << " ohm"
              << std::endl;

    std::cout << "Magnitude of impedance: "
              << getMagnitude()
              << " ohm"
              << std::endl;

    std::cout << "Phase of impedance: "
              << getPhase()
              << " rad"
              << std::endl;

    if (!switchState) {
        std::cout << "Circuit is open, so current = 0 A"
                  << std::endl;
    } else {
        std::complex<double> current = getCurrent();

        std::cout << "Circuit current: "
                  << current << " A"
                  << std::endl;

        std::cout << "Current magnitude: "
                  << std::abs(current)
                  << " A"
                  << std::endl;

        std::cout << "Current phase: "
                  << std::arg(current)
                  << " rad"
                  << std::endl;
    }

    std::cout << "====================================\n";
}