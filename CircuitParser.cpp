// Circuit parser class
#include "CircuitParser.h"

#include "resistor.h"
#include "capacitor.h"
#include "inductor.h"
#include "series.h"
#include "parallel.h"

#include <fstream>
#include <sstream>
#include <stdexcept>

std::vector<std::string> CircuitParser::splitLine(
    const std::string& line
) const
{
    std::vector<std::string> tokens;
    std::istringstream stream(line);
    std::string token;

    while (stream >> token) {
        if (token[0] == '#') {
            break;
        }

        tokens.push_back(token);
    }

    return tokens;
}

bool CircuitParser::isComponentID(
    const std::string& id
) const
{
    return !id.empty() &&
           (id[0] == 'R' ||
            id[0] == 'C' ||
            id[0] == 'L');
}

bool CircuitParser::isParallelID(
    const std::string& id
) const
{
    return !id.empty() && id[0] == 'P';
}

bool CircuitParser::isSeriesID(
    const std::string& id
) const
{
    return !id.empty() && id[0] == 'S';
}

bool CircuitParser::isBlockID(
    const std::string& id
) const
{
    return isParallelID(id) || isSeriesID(id);
}

double CircuitParser::parsePositiveValue(
    const std::string& valueText,
    int lineNumber
) const
{
    std::size_t position = 0;
    double value = 0.0;

    try {
        value = std::stod(valueText, &position);
    }
    catch (const std::exception&) {
        throw std::runtime_error(
            "Invalid numerical value at line " +
            std::to_string(lineNumber) +
            " in components file."
        );
    }

    if (position != valueText.length()) {
        throw std::runtime_error(
            "Invalid numerical value at line " +
            std::to_string(lineNumber) +
            " in components file."
        );
    }

    if (value <= 0.0) {
        throw std::runtime_error(
            "Component value must be positive at line " +
            std::to_string(lineNumber) +
            " in components file."
        );
    }

    return value;
}

ComponentLibrary CircuitParser::loadComponentFile(
    const std::string& filename,
    double frequency
) const
{
    if (frequency <= 0.0) {
        throw std::invalid_argument(
            "Frequency must be positive."
        );
    }

    std::ifstream file(filename);

    if (!file) {
        throw std::runtime_error(
            "Could not open components file: " + filename
        );
    }

    ComponentLibrary library;

    std::string line;
    int lineNumber = 0;

    while (std::getline(file, line)) {
        ++lineNumber;

        std::vector<std::string> tokens = splitLine(line);

        if (tokens.empty()) {
            continue;
        }

        if (tokens.size() != 2) {
            throw std::runtime_error(
                "Invalid components file at line " +
                std::to_string(lineNumber) +
                ". Each line must contain exactly two columns: ID VALUE."
            );
        }

        const std::string& id = tokens[0];
        const std::string& valueText = tokens[1];

        if (!isComponentID(id)) {
            throw std::runtime_error(
                "Invalid component ID '" +
                id +
                "' at line " +
                std::to_string(lineNumber) +
                ". Component IDs must begin with R, C, or L."
            );
        }

        if (library.contains(id)) {
            throw std::runtime_error(
                "Duplicate component ID '" +
                id +
                "' at line " +
                std::to_string(lineNumber) +
                "."
            );
        }

        double value = parsePositiveValue(
            valueText,
            lineNumber
        );

        if (id[0] == 'R') {
            library.addComponent(
                id,
                std::make_shared<Resistor>(
                    value,
                    frequency,
                    id
                )
            );
        }
        else if (id[0] == 'C') {
            library.addComponent(
                id,
                std::make_shared<Capacitor>(
                    value,
                    frequency,
                    id
                )
            );
        }
        else if (id[0] == 'L') {
            library.addComponent(
                id,
                std::make_shared<Inductor>(
                    value,
                    frequency,
                    id
                )
            );
        }
    }

    return library;
}

void CircuitParser::readCircuitFile(
    const std::string& filename
)
{
    std::ifstream file(filename);

    if (!file) {
        throw std::runtime_error(
            "Could not open circuit file: " + filename
        );
    }

    mainTokens.clear();
    blockDefinitions.clear();
    usedComponents.clear();
    usedBlocks.clear();

    std::string line;
    int lineNumber = 0;
    bool firstNonEmptyLine = true;

    while (std::getline(file, line)) {
        ++lineNumber;

        std::vector<std::string> tokens = splitLine(line);

        if (tokens.empty()) {
            continue;
        }

        if (firstNonEmptyLine) {
            mainTokens = tokens;
            firstNonEmptyLine = false;
            continue;
        }

        const std::string blockName = tokens[0];

        if (!isBlockID(blockName)) {
            throw std::runtime_error(
                "Invalid circuit file at line " +
                std::to_string(lineNumber) +
                ". Lines after the first line must start "
                "with P for parallel or S for series."
            );
        }

        if (tokens.size() < 2) {
            throw std::runtime_error(
                "Block '" +
                blockName +
                "' is empty at line " +
                std::to_string(lineNumber) +
                "."
            );
        }

        if (blockDefinitions.count(blockName) > 0) {
            throw std::runtime_error(
                "Block '" +
                blockName +
                "' is defined more than once."
            );
        }

        tokens.erase(tokens.begin());
        blockDefinitions[blockName] = tokens;
    }

    if (mainTokens.empty()) {
        throw std::runtime_error(
            "Circuit file is empty. The first non-empty line "
            "must define the main series circuit."
        );
    }
}

std::shared_ptr<Component> CircuitParser::resolveToken(
    const std::string& token,
    const ComponentLibrary& library,
    double frequency,
    std::set<std::string>& recursionStack
)
{
    if (library.contains(token)) {
        if (usedComponents.count(token) > 0) {
            throw std::runtime_error(
                "Component '" +
                token +
                "' is used more than once in circuit.txt. "
                "Each physical component may only appear once."
            );
        }

        usedComponents.insert(token);
        return library.getComponent(token);
    }

    if (isBlockID(token)) {
        if (blockDefinitions.count(token) == 0) {
            throw std::runtime_error(
                "Block '" +
                token +
                "' is used but not defined."
            );
        }

        if (usedBlocks.count(token) > 0) {
            throw std::runtime_error(
                "Block '" +
                token +
                "' is used more than once in circuit.txt."
            );
        }

        usedBlocks.insert(token);

        return buildBlock(
            token,
            library,
            frequency,
            recursionStack
        );
    }

    throw std::runtime_error(
        "Unknown circuit item '" +
        token +
        "'. It must be a component ID or a defined P/S block."
    );
}

std::shared_ptr<Component> CircuitParser::buildBlock(
    const std::string& blockName,
    const ComponentLibrary& library,
    double frequency,
    std::set<std::string>& recursionStack
)
{
    if (recursionStack.count(blockName) > 0) {
        throw std::runtime_error(
            "Circular reference detected involving block '" +
            blockName +
            "'."
        );
    }

    recursionStack.insert(blockName);

    if (isParallelID(blockName)) {
        auto branch = std::make_shared<Parallel>(frequency);

        const auto& tokens = blockDefinitions.at(blockName);

        for (const auto& token : tokens) {
            branch->addComponent(
                resolveToken(
                    token,
                    library,
                    frequency,
                    recursionStack
                )
            );
        }

        recursionStack.erase(blockName);
        return branch;
    }

    if (isSeriesID(blockName)) {
        auto branch = std::make_shared<Series>(frequency);

        const auto& tokens = blockDefinitions.at(blockName);

        for (const auto& token : tokens) {
            branch->addComponent(
                resolveToken(
                    token,
                    library,
                    frequency,
                    recursionStack
                )
            );
        }

        recursionStack.erase(blockName);
        return branch;
    }

    throw std::runtime_error(
        "Invalid block name '" +
        blockName +
        "'."
    );
}

std::shared_ptr<Component> CircuitParser::parseCircuitFile(
    const std::string& filename,
    const ComponentLibrary& library,
    double frequency
)
{
    if (frequency <= 0.0) {
        throw std::invalid_argument(
            "Frequency must be positive."
        );
    }

    readCircuitFile(filename);

    auto mainSeries = std::make_shared<Series>(frequency);

    std::set<std::string> recursionStack;

    for (const auto& token : mainTokens) {
        mainSeries->addComponent(
            resolveToken(
                token,
                library,
                frequency,
                recursionStack
            )
        );
    }

    return mainSeries;
}