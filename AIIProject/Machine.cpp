#include "Machine.h"

Machine::Machine(const std::string& name) : name(name) {}

std::string Machine::getName() const { return name; }

void Machine::addSensor(const Sensor& sensor) {
    sensors.push_back(sensor);
}

bool Machine::hasSensorType(const std::string& type) const {
    for (const auto& s : sensors) {
        if (s.getType() == type) return true;
    }
    return false;
}

double Machine::getSensorReading(const std::string& type) const {
    for (const auto& s : sensors) {
        if (s.getType() == type) return s.getReading();
    }
    return -1; // return -1 if missing
}

double Machine::computeHealthScore() const {
    if (!hasSensorType("Temperature") ||
        !hasSensorType("Pressure") ||
        !hasSensorType("Vibration")) {
        return -1; // indicate missing sensor
    }

    double temp = getSensorReading("Temperature");
    double pressure = getSensorReading("Pressure");
    double vibration = getSensorReading("Vibration");

    double health = 100 - (temp / 2 + pressure / 10 + vibration * 20);
    if (health < 0) health = 0;
    return health;
}

std::string Machine::getStatus() const {
    if (!hasSensorType("Temperature") ||
        !hasSensorType("Pressure") ||
        !hasSensorType("Vibration")) {
        return "Sensor Offline Warning";
    }

    double health = computeHealthScore();
    if (health < 50) return "Critical Machine Failure Risk";

    return "Machine Operating Normally";
}
