#ifndef COMPONENT_LIBRARY_H
#define COMPONENT_LIBRARY_H

#include "component.h"
#include <map>
#include <memory>
#include <string>

class ComponentLibrary {
private:
    std::map<
        std::string,
        std::shared_ptr<Component>
    > library;

public:
    ComponentLibrary() = default;

    void addComponent(
        const std::string& id,
        const std::shared_ptr<Component>& component
    );

    std::shared_ptr<Component>
    getComponent(const std::string& id) const;

    bool contains(const std::string& id) const;

    void printLibrary() const;
};

#endif