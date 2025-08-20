#include "FactoryMonitor.h"
#include <fstream>
#include <sstream>
#include <iostream>

void FactoryMonitor::loadDataFromCSV(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Error: Cannot open file " << filename << "\n";
        return;
    }

    std::string line;
    while (std::getline(file, line)) {
        std::stringstream ss(line);
        std::string machineName, sensorType, valueStr;

        if (std::getline(ss, machineName, ',') &&
            std::getline(ss, sensorType, ',') &&
            std::getline(ss, valueStr, ',')) 
        {
            double value = std::stod(valueStr);

            // Ensure machine exists before adding sensor
            if (machines.find(machineName) == machines.end()) {
                machines.emplace(machineName, Machine(machineName));
            }

            machines.at(machineName).addSensor(Sensor(machineName, sensorType, value));
        }
    }
}

void FactoryMonitor::printMachineStatus() const {
    for (const auto& pair : machines) {
        const Machine& m = pair.second;
        double health = m.computeHealthScore();

        std::cout << "Machine: " << m.getName() << "\n";
        if (health >= 0) {
            std::cout << "Health Score: " << health << "\n";
        }
        std::cout << "Status: " << m.getStatus() << "\n\n";
    }
}
