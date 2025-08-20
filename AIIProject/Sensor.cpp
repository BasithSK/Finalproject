#include "Sensor.h"

Sensor::Sensor(const std::string& id, const std::string& type, double reading)
    : id(id), type(type), reading(reading) {}

std::string Sensor::getId() const { return id; }
std::string Sensor::getType() const { return type; }
double Sensor::getReading() const { return reading; }

void Sensor::setReading(double value) { reading = value; }
