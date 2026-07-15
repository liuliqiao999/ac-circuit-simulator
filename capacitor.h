#ifndef CAPACITOR_H
#define CAPACITOR_H

#include "component.h"
#include <string>

class Capacitor : public Component {
private:
    double capacitance;   // Farads

public:
    Capacitor(double C,
          double freq,
          const std::string& componentLabel = "C");

    ~Capacitor() override = default;

    void setCapacitance(double C);
    double getCapacitance() const;
    void setFrequency(double f) override;
    double getFrequency() const override;
    double getMagnitude() const override;
    double getPhase() const override;

    std::complex<double> getImpedance() const override;

    std::string getSymbol() const override;
};

#endif