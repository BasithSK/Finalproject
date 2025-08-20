#ifndef SENSOR_H
#define SENSOR_H

#include <string>

class Sensor {
private:
    std::string id;      // Machine name
    std::string type;    // "Temperature", "Pressure", "Vibration"
    double reading;

public:
    Sensor(const std::string& id, const std::string& type, double reading);

    std::string getId() const;
    std::string getType() const;
    double getReading() const;

    void setReading(double value);
};

#endif
