// component base class

#include "component.h"
#include <cmath>

// Constructor
Component::Component(double freq,
                     const std::string& n,
                     const std::string& componentLabel)
    : frequency(freq),
      name(n),
      label(componentLabel)
{
}

// Destructor
Component::~Component() {}

// Set frequency
void Component::setFrequency(double f) {
    frequency = f;
}

// Get frequency
double Component::getFrequency() const {
    return frequency;
}

// Get name
std::string Component::getName() const {
    return name;
}

// Get label
std::string Component::getLabel() const {
    return label;
}

// Magnitude of impedance
double Component::getMagnitude() const {
    return std::abs(getImpedance());
}

// Phase of impedance (in radians)
double Component::getPhase() const {
    return std::arg(getImpedance());
}
