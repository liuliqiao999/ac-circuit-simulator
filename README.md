# AC Circuit Simulator

An object-oriented AC circuit simulator written in modern C++.

The simulator reads a text-based description of an electrical circuit together with a component library, automatically constructs the corresponding circuit network, and computes the equivalent impedance and circuit current under a specified operating frequency.

This project demonstrates object-oriented software design, recursive data structures, file parsing, and complex impedance analysis implemented in modern C++.

---

## Features

- Object-oriented implementation in modern C++
- Recursive circuit construction
- Automatic circuit parsing from external files
- Support for resistors, capacitors, and inductors
- Arbitrary series and nested parallel circuit configurations
- Complex impedance calculation
- Input validation and error handling
- Formatted circuit report generation

---

# Software Design

The software is designed around an abstract `Component` base class.

Individual electrical components inherit from this base class, while composite circuit structures (`Series` and `Parallel`) are implemented recursively using polymorphism and smart pointers.

The project is organised into five major modules:

- **Component hierarchy** – implements electrical components and impedance calculations.
- **Composite circuit classes** – recursively represents series and parallel subnetworks.
- **ComponentLibrary** – stores and manages reusable electrical components.
- **CircuitParser** – parses external input files and constructs the complete circuit automatically.
- **Circuit** – stores the completed circuit and generates the final circuit analysis.

---

# Mathematical Model

The impedance of each electrical component is calculated using standard AC circuit theory.

### Resistor

\[
Z_R = R
\]

The impedance is purely real and independent of frequency.

### Capacitor

\[
Z_C=\frac{1}{j\omega C}
\]

where

- \(\omega = 2\pi f\)
- \(C\) is the capacitance
- \(j=\sqrt{-1}\)

The impedance depends on the operating frequency and introduces a phase shift.

### Inductor

\[
Z_L=j\omega L
\]

where

- \(\omega = 2\pi f\)
- \(L\) is the inductance

The impedance increases with frequency.

### Series Circuit

The equivalent impedance of a series circuit is

\[
Z_{\mathrm{series}}=\sum_i Z_i.
\]

### Parallel Circuit

The equivalent impedance of a parallel circuit is

\[
\frac{1}{Z_{\mathrm{parallel}}}
=
\sum_i
\frac{1}{Z_i}.
\]

### Circuit Current

After obtaining the equivalent impedance, the circuit current is calculated using

\[
I=\frac{V}{Z}.
\]

---

# Input Files

The simulator reads two external text files.

## Component Library

The component library stores all available electrical components together with their numerical values.

Example

```text
R1 100
C1 1e-6
L1 0.01
```

where

- `R` denotes a resistor (Ω)
- `C` denotes a capacitor (F)
- `L` denotes an inductor (H)

The first column stores the component identifier, while the second column stores its corresponding value.

---

## Circuit Description

The circuit description defines the topology of the electrical network.

Example

```text
R1 P1 R2
P1 C1 S1
S1 L1 R3
```

The parser supports

- series circuits
- nested parallel branches
- recursive circuit construction

Identifiers beginning with `P` represent parallel branches, while nested series branches are constructed recursively.

---

# Building

Compile using

```bash
make
```

or

```bash
g++ -std=c++17 -Wall -Wextra -pedantic \
main.cpp \
component.cpp \
resistor.cpp \
capacitor.cpp \
inductor.cpp \
series.cpp \
parallel.cpp \
circuit.cpp \
ComponentLibrary.cpp \
CircuitParser.cpp \
-o circuit
```

Run the simulator using

```bash
./circuit
```

---

# Program Workflow

The simulator performs the following steps automatically:

1. Load the component library.
2. Read the circuit topology.
3. Construct the complete circuit recursively.
4. Compute the equivalent impedance.
5. Calculate the circuit current.
6. Generate a formatted circuit report.

---

# Object-Oriented Design

This project demonstrates

- inheritance
- polymorphism
- abstract base classes
- recursive composite structures
- smart pointers
- STL containers
- file parsing
- complex number computation
- input validation
- formatted reporting

---

# Future Improvements

Possible future extensions include

- SPICE netlist support
- graphical circuit visualisation
- additional passive and active circuit components
- unit testing
- frequency sweep analysis
- interactive command-line interface

---

# About

This project was developed as part of my software engineering portfolio and demonstrates object-oriented programming, recursive data structures, and numerical modelling techniques implemented in modern C++.

For questions, suggestions, or improvements, feel free to open an Issue or submit a Pull Request.