#ifndef FACTORYMONITOR_H
#define FACTORYMONITOR_H

#include "Machine.h"
#include <map>
#include <string>

class FactoryMonitor {
private:
    std::map<std::string, Machine> machines;

public:
    void loadDataFromCSV(const std::string& filename);
    void printMachineStatus() const;
};

#endif
