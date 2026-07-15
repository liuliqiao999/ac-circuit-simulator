// resistor

#include "resistor.h"
#include <stdexcept>
#include <complex>

// Constructor
Resistor::Resistor(double R,
                   double freq,
                   const std::string& componentLabel)
    : Component(freq,
                "Resistor",
                componentLabel),
      resistance(R)
{
    if (R <= 0.0) {
        throw std::invalid_argument("Resistance must be positive.");
    }
}

// Set resistance
void Resistor::setResistance(double R) {

    if (R <= 0.0) {
        throw std::invalid_argument("Resistance must be positive.");
    }

    resistance = R;
}

// Get resistance
double Resistor::getResistance() const {
    return resistance;
}

void Resistor::setFrequency(double f)
{
    Component::setFrequency(f);
}

double Resistor::getFrequency() const
{
    return Component::getFrequency();
}

double Resistor::getMagnitude() const
{
    return Component::getMagnitude();
}

double Resistor::getPhase() const
{
    return Component::getPhase();
}

// Impedance
std::complex<double> Resistor::getImpedance() const {
    return std::complex<double>(resistance, 0.0);
}

std::string Resistor::getSymbol() const
{
    return "[" + getLabel() + "]";
}