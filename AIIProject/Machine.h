#ifndef MACHINE_H
#define MACHINE_H

#include "Sensor.h"
#include <vector>
#include <string>

class Machine {
private:
    std::string name;
    std::vector<Sensor> sensors;

public:
    Machine(const std::string& name);

    std::string getName() const;
    void addSensor(const Sensor& sensor);

    bool hasSensorType(const std::string& type) const;
    double getSensorReading(const std::string& type) const;

    double computeHealthScore() const;
    std::string getStatus() const;
};

#endif
