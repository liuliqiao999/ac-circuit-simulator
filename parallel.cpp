//  circuit implementation
#include "parallel.h"
#include <complex>
#include <stdexcept>

// Constructor
Parallel::Parallel(double freq)
    : Component(freq, "Parallel")
{
    if (freq <= 0.0) {
        throw std::invalid_argument(
            "Frequency must be positive."
        );
    }
}

// Add component
void Parallel::addComponent(
    const std::shared_ptr<Component>& component
)
{
    if (!component) {
        throw std::invalid_argument(
            "Null component cannot be added."
        );
    }

    components.push_back(component);
}

void Parallel::setFrequency(double f)
{
    Component::setFrequency(f);
}

double Parallel::getFrequency() const
{
    return Component::getFrequency();
}

double Parallel::getMagnitude() const
{
    return Component::getMagnitude();
}

double Parallel::getPhase() const
{
    return Component::getPhase();
}

// Parallel equivalent impedance
std::complex<double> Parallel::getImpedance() const
{
    constexpr double tolerance = 1e-12;

    if (components.empty()) {
        throw std::runtime_error(
            "Parallel branch contains no components."
        );
    }

    std::complex<double> reciprocalSum(0.0, 0.0);

    for (const auto& component : components) {

        std::complex<double> z =
            component->getImpedance();

        // Short circuit protection
        if (std::abs(z) < tolerance) {

            throw std::runtime_error(
                "Short circuit detected in parallel branch."
            );
        }

        reciprocalSum += 1.0 / z;
    }

    // Open circuit protection
    if (std::abs(reciprocalSum) < tolerance) {

        throw std::runtime_error(
            "Equivalent impedance becomes infinite."
        );
    }

    return 1.0 / reciprocalSum;
}

// Symbolic representation of parallel connection
std::string Parallel::getSymbol() const
{
    std::string result = "(";

    for (size_t i = 0; i < components.size(); ++i) {
        result += components[i]->getSymbol();

        if (i != components.size() - 1) {
            result += " || ";
        }
    }

    result += ")";

    return result;
}