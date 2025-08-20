#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <stdexcept>
 
class Sensor {
private:
    double value;
public:
    explicit Sensor(double val) {
        if (val < 0) throw std::invalid_argument("Sensor value cannot be negative.");
        value = val;
    }
 
    double getValue() const { return value; }
};
 
class Machine {
private:
    int id;
    Sensor temp;
    Sensor pressure;
    Sensor vibration;
 
public:
    Machine(int machineId, double tempVal, double pressureVal, double vibrationVal)
        : id(machineId), temp(tempVal), pressure(pressureVal), vibration(vibrationVal) {}
 
    double calculateHealth() const {
        // Health formula using clear constants instead of magic numbers
        const double TEMP_WEIGHT = 0.5;     // 1/2
        const double PRESSURE_WEIGHT = 0.1; // 1/10
        const double VIBRATION_WEIGHT = 20; // vibration * 20
 
        double health = 100 - (temp.getValue() * TEMP_WEIGHT
                               + pressure.getValue() * PRESSURE_WEIGHT
                               + vibration.getValue() * VIBRATION_WEIGHT);
        return health;
    }
 
    void printStatus() const {
        double health = calculateHealth();
        std::cout << "Machine " << id << " health: " << health << std::endl;
        if (health < 50) std::cout << "ALERT!" << std::endl;
    }
};
 
class FactoryMonitor {
private:
    std::vector<Machine> machines;
 
public:
    void loadMachinesFromCSV(const std::string& filename) {
        std::ifstream file(filename);
        if (!file.is_open()) {
            throw std::runtime_error("Cannot open file: " + filename);
        }
 
        std::string line;
        int lineNumber = 0;
 
        while (std::getline(file, line)) {
            lineNumber++;
            std::stringstream ss(line);
            std::string tempStr, pressureStr, vibrationStr;
 
            if (!std::getline(ss, tempStr, ',') ||
                !std::getline(ss, pressureStr, ',') ||
                !std::getline(ss, vibrationStr, ',')) {
                throw std::runtime_error("Malformed CSV at line " + std::to_string(lineNumber));
            }
 
            try {
                double tempVal = std::stod(tempStr);
                double pressureVal = std::stod(pressureStr);
                double vibrationVal = std::stod(vibrationStr);
 
                machines.emplace_back(lineNumber - 1, tempVal, pressureVal, vibrationVal);
            } catch (const std::invalid_argument&) {
                throw std::runtime_error("Invalid number format at line " + std::to_string(lineNumber));
            }
        }
 
        if (machines.empty()) {
            throw std::runtime_error("CSV file is empty.");
        }
    }
 
    void monitorAll() const {
        for (const auto& machine : machines) {
            machine.printStatus();
        }
    }
};
 
int main() {
    FactoryMonitor monitor;
    try {
        monitor.loadMachinesFromCSV("machinesof.csv"); // CSV format: temp,pressure,vibration
        monitor.monitorAll();
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }
 
    return 0;
}