#include "Clients.h"
#include <iostream>
#include <string>

// --- IoT Client ---
IoTClient::IoTClient(Server* srv) : server(srv) {
    config.scannerIp = "192.168.1.10";
    config.deviceId = 1;
    config.isSoundEnabled = true;
}

void IoTClient::openSettings() {
    std::cout << "\n--- IoT Device Configuration ---\n";
    std::cout << "Current IP: " << config.scannerIp << "\n";
    std::cout << "Device ID: " << config.deviceId << "\n";
    std::cout << "Sound: " << (config.isSoundEnabled ? "ON" : "OFF") << "\n";

    std::cout << "Enter new Device ID (or 0 to cancel): ";
    int newId;
    std::cin >> newId;
    if (newId != 0) {
        config.deviceId = newId;
        std::cout << "[IoT] Settings updated. Rebooting module...\n";
    }
}

void IoTClient::simulateScan() {
    int id, zone;
    std::cout << "\n[IoT Scanner] Simulating hardware scan..." << std::endl;
    std::cout << "Enter RFID Tag ID (e.g., 101): ";
    std::cin >> id;
    std::cout << "Enter Detected Zone (1-3): ";
    std::cin >> zone;

    std::cout << "[IoT Scanner] Sending data via MQTT/HTTP..." << std::endl;
    server->processScan(id, zone);
}

// --- Web Client ---
WebClient::WebClient(Server* srv) : server(srv) {}

void WebClient::dashboard() {
    std::string u, p;
    std::cout << "\n[Web Portal] Login required." << std::endl;
    std::cout << "Username (try 'admin'): "; std::cin >> u;
    std::cout << "Password (try 'admin123'): "; std::cin >> p;

    if (server->login(u, p)) {
        std::cout << "\n[Web Portal] Welcome Manager. Loading Dashboard..." << std::endl;
        server->checkInventoryLevels();

        char choice;
        std::cout << "View Logs? (y/n): ";
        std::cin >> choice;
        if (choice == 'y') server->showSystemLogs();
    }
    else {
        std::cout << "[Web Portal] Access Denied." << std::endl;
    }
}

// --- Mobile Client ---
MobileClient::MobileClient(Server* srv) : server(srv) {}

void MobileClient::findItem() {
    std::string query;
    std::cout << "\n[Mobile App] Worker Search Tool" << std::endl;
    std::cout << "Enter product name: ";
    std::cin >> query;

    std::string result = server->searchProduct(query);
    std::cout << "[Mobile App] Result:\n" << result << std::endl;
}