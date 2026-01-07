#include <iostream>
#include "Database.h"
#include "Server.h"
#include "Clients.h"

void setupConsole() {
    setlocale(LC_ALL, "Ukrainian");
}

int main() {
    setupConsole();

    Database db;
    Server server(&db);

    // IoTScanner scanner(&server);
    IoTClient iot(&server);
    WebClient web(&server);
    MobileClient mobile(&server);

    int choice;
    while (true) {
        std::cout << "\n==========================================" << std::endl;
        std::cout << "   Asset Tracking System (Architecture Demo)   " << std::endl;
        std::cout << "==========================================" << std::endl;
        std::cout << "1. [IoT]     Scan Item (Hardware Sim)" << std::endl;
        std::cout << "2. [Mobile]  Worker Search App" << std::endl;
        std::cout << "3. [Web]     Manager Dashboard & Logs" << std::endl;
        std::cout << "4. [IoT]     Settings (Configuration)" << std::endl;
        std::cout << "0. Exit & Save Data" << std::endl;
        std::cout << "Select interface: ";
        std::cin >> choice;

        switch (choice) {
        case 1: iot.simulateScan(); break;
        case 2: mobile.findItem(); break;
        case 3: web.dashboard(); break;
        case 4: iot.openSettings(); break;
        case 0:
            db.saveData();
            return 0;
        default: std::cout << "Invalid option." << std::endl;
        }
    }
}