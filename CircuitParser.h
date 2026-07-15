#ifndef CIRCUIT_PARSER_H
#define CIRCUIT_PARSER_H

#include "ComponentLibrary.h"
#include "component.h"

#include <map>
#include <memory>
#include <set>
#include <string>
#include <vector>

class CircuitParser {
private:
    std::vector<std::string> mainTokens;// main series circuit tokens from the first line of circuit.txt

    // Store named circuit blocks (P/S)
    std::map<
        std::string,
        std::vector<std::string>
    > blockDefinitions; 

    // Track used components and blocks to detect duplicates
    std::set<std::string> usedComponents; 
    std::set<std::string> usedBlocks;

    // Helper functions for parsing, split one line into tokens
    std::vector<std::string> splitLine(
        const std::string& line
    ) const;

    // check physical component
    bool isComponentID(
        const std::string& id
    ) const;

    // check parallel block
    bool isParallelID(
        const std::string& id
    ) const;

    // check series block
    bool isSeriesID(
        const std::string& id
    ) const;

    // check whether ID is any circuit block (P or S)
    bool isBlockID(
        const std::string& id
    ) const;
    
    // validate positive value
    double parsePositiveValue(
        const std::string& valueText,
        int lineNumber
    ) const;

    // read the text file for circuit network
    void readCircuitFile(
        const std::string& filename
    );

    // convert token into circuit object
    std::shared_ptr<Component> resolveToken(
        const std::string& token,
        const ComponentLibrary& library,
        double frequency,
        std::set<std::string>& recursionStack
    );

    // Recursively build series/parallel block 
    std::shared_ptr<Component> buildBlock(
        const std::string& blockName,
        const ComponentLibrary& library,
        double frequency,
        std::set<std::string>& recursionStack
    );

public:
    CircuitParser() = default;// Default constructor

    // load components from text file and create a component library
    ComponentLibrary loadComponentFile(
        const std::string& filename,
        double frequency
    ) const;

    // parse the circuit network from text file
    std::shared_ptr<Component> parseCircuitFile(
        const std::string& filename,
        const ComponentLibrary& library,
        double frequency
    );
};

#endif