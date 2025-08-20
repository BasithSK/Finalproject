#include "FactoryMonitor.h"

int main() {
    FactoryMonitor monitor;
    monitor.loadDataFromCSV("machines.csv");  // CSV file in same folder
    monitor.printMachineStatus();
    return 0;
}
