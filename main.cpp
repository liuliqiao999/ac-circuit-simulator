// Main program
#include "CircuitParser.h"
#include "circuit.h"

#include <complex>
#include <iostream>
#include <memory>

int main()
{
    const double frequency = 1000.0; // Hz and input frequency set up here
    const std::complex<double> inputVoltage(10.0, 0.0); // V , complex value for input voltage set up here

    // print the operating frequency
    std::cout << "Operating frequency: "
              << frequency
              << " Hz"
              << std::endl;

    CircuitParser parser;

    // Load components from txt file 
    ComponentLibrary library =
        parser.loadComponentFile(
            "components.txt",
            frequency
        );
    // Print all components in library
    library.printLibrary();

    std::shared_ptr<Component> network =
        parser.parseCircuitFile(
            "circuit.txt",
            library,
            frequency
        );
    
    //Set up the circuit with the parsed network and perform calculations 
    Circuit circuit(
        "Example AC Circuit",
        inputVoltage,
        true // switch state
    );
    // connect all components 
    circuit.setNetwork(network);
    
    // Print the circuit report with all calculated values
    circuit.printReport();

    return 0;
}
