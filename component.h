#ifndef COMPONENT_H
#define COMPONENT_H

#include <complex>
#include <string>

class Component {
protected:
    double frequency;
    std::string name;
    std::string label;

public:
    Component(double freq = 0.0,
              const std::string& n = "Component",
              const std::string& componentLabel = "");

    virtual ~Component();

    virtual void setFrequency(double f);
    virtual double getFrequency() const ;

    virtual std::complex<double> getImpedance() const = 0;

    virtual double getMagnitude() const;
    virtual double getPhase() const;

    virtual std::string getName() const;
    virtual std::string getLabel() const;

    virtual std::string getSymbol() const = 0;
};

#endif