// inductor
#include "inductor.h"
#include <cmath>
#include <complex>
#include <stdexcept>

// Constructor
Inductor::Inductor(double L,
                   double freq,
                   const std::string& componentLabel)
    : Component(freq,
                "Inductor",
                componentLabel),
      inductance(L)
{
    if (L <= 0.0) {
        throw std::invalid_argument("Inductance must be positive.");
    }

    if (freq <= 0.0) {
        throw std::invalid_argument("Frequency must be positive for AC inductor impedance.");
    }
}

// Set inductance
void Inductor::setInductance(double L) {

    if (L <= 0.0) {
        throw std::invalid_argument("Inductance must be positive.");
    }

    inductance = L;
}

// Get inductance
double Inductor::getInductance() const {
    return inductance;
}

// Other getters and setters
void Inductor::setFrequency(double f)
{
    Component::setFrequency(f);
}

double Inductor::getFrequency() const
{
    return Component::getFrequency();
}

double Inductor::getMagnitude() const
{
    return Component::getMagnitude();
}

double Inductor::getPhase() const
{
    return Component::getPhase();
}

// Inductor impedance
std::complex<double> Inductor::getImpedance() const {

    if (frequency <= 0.0) {
        throw std::invalid_argument("Frequency must be positive for AC inductor impedance.");
    }

    constexpr double pi = 3.14159265358979323846;

    double omega = 2.0 * pi * frequency;

    std::complex<double> j(0.0, 1.0);

    return j * omega * inductance;
}

// Symbol for printing
std::string Inductor::getSymbol() const
{
    return "[" + getLabel() + "]";
}