// capacitor
#include "capacitor.h"
#include <cmath>
#include <complex>
#include <stdexcept>

// Constructor
Capacitor::Capacitor(double C,
                     double freq,
                     const std::string& componentLabel)
    : Component(freq,
                "Capacitor",
                componentLabel),
      capacitance(C)
{
    if (C <= 0.0) {
        throw std::invalid_argument("Capacitance must be positive.");
    }

    if (freq <= 0.0) {
        throw std::invalid_argument("Frequency must be positive for AC capacitor impedance.");
    }
}

// Setters and getters
void Capacitor::setCapacitance(double C) {
    if (C <= 0.0) {
        throw std::invalid_argument("Capacitance must be positive.");
    }

    capacitance = C;
}

double Capacitor::getCapacitance() const {
    return capacitance;
}

void Capacitor::setFrequency(double f)
{
    Component::setFrequency(f);
}

double Capacitor::getFrequency() const
{
    return Component::getFrequency();
}

double Capacitor::getMagnitude() const
{
    return Component::getMagnitude();
}

double Capacitor::getPhase() const
{
    return Component::getPhase();
}

// Impedance
std::complex<double> Capacitor::getImpedance() const {
    if (frequency <= 0.0) {
        throw std::invalid_argument("Frequency must be positive for AC capacitor impedance.");
    }

    constexpr double pi = 3.14159265358979323846;
    double omega = 2.0 * pi * frequency;

    std::complex<double> j(0.0, 1.0);

    return 1.0 / (j * omega * capacitance);
}

// Symbol for printing
std::string Capacitor::getSymbol() const
{
    return "[" + getLabel() + "]";
}