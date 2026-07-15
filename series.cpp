// series circuit implementation
#include "series.h"
#include <stdexcept>

// Constructor
Series::Series(double freq)
    : Component(freq, "Series") // Set name to "Series", treat Series as a special compoent with its own name
{
    if (freq <= 0.0) {
        throw std::invalid_argument(
            "Frequency must be positive."
        );
    }
}

// Add component
void Series::addComponent(
    const std::shared_ptr<Component>& component)
{
    if (!component) {
        throw std::invalid_argument(
            "Null component cannot be added."
        );
    }

    components.push_back(component);
}

void Series::setFrequency(double f)
{
    Component::setFrequency(f);
}

double Series::getFrequency() const
{
    return Component::getFrequency();
}

double Series::getMagnitude() const
{
    return Component::getMagnitude();
}

double Series::getPhase() const
{
    return Component::getPhase();
}

// Total series impedance
std::complex<double> Series::getImpedance() const
{
    std::complex<double> total(0.0, 0.0);

    for (const auto& component : components) {
        total += component->getImpedance();
    }
    return total;
}

// Symbolic representation of series connection
std::string Series::getSymbol() const
{
    std::string result;

    for (size_t i = 0; i < components.size(); ++i) {
        result += components[i]->getSymbol();

        if (i != components.size() - 1) {
            result += "---";
        }
    }

    return result;
}