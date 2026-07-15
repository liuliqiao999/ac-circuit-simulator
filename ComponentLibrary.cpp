// component library 

#include "ComponentLibrary.h"
#include <iostream>
#include <stdexcept>

// Add component to library
void ComponentLibrary::addComponent(
    const std::string& id,
    const std::shared_ptr<Component>& component
)
{
    if (!component) {

        throw std::invalid_argument(
            "Cannot add null component to library."
        );
    }

    // Prevent repeated component labels
    if (library.find(id) != library.end()) {

        throw std::runtime_error(
            "Component ID already exists in library."
        );
    }

    library[id] = component;
}

// Retrieve component from library
std::shared_ptr<Component>
ComponentLibrary::getComponent(
    const std::string& id
) const
{
    auto it = library.find(id);

    if (it == library.end()) {

        throw std::runtime_error(
            "Component not found in library."
        );
    }

    return it->second;
}

// Check whether component exists
bool ComponentLibrary::contains(
    const std::string& id
) const
{
    return library.find(id) != library.end();
}

// Print all components in library
void ComponentLibrary::printLibrary() const
{
    std::cout
        << "\n========== Component Library ==========\n";

    if (library.empty()) {

        std::cout
            << "Library is empty."
            << std::endl;

        return;
    }

    for (const auto& pair : library) {

        std::cout
            << "ID: "
            << pair.first
            << " | Type: "
            << pair.second->getName()
            << " | Symbol: "
            << pair.second->getSymbol()
            << " | Impedance: "
            << pair.second->getImpedance()
            << " ohm"
            << std::endl;
    }

    std::cout
        << "=======================================\n";
}