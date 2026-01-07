#include "Database.h"
#include <ctime>
#include <iostream>
#include <fstream>
#include <sstream>

std::string getCurrentDateTime() {
    time_t now = time(0);
    struct tm tstruct;
    char buf[80];
    localtime_s(&tstruct, &now);
    strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", &tstruct);
    return std::string(buf);
}

Database::Database() {
    products[101] = { 101, "Beskar Steel", "Premium Mandalorian Alloy", 1, 50 };
    products[102] = { 102, "Tibanna Gas", "High energy fuel", 1, 4 };
    products[103] = { 103, "Kyber Crystal", "Rare raw crystal", 2, 10 };

    zones[1] = { 1, "Reception", 100, 50 };
    zones[2] = { 2, "Storage A", 200, 10 };
    zones[3] = { 3, "Shipping", 5, 0 };

    users.push_back({ 1, "admin", "admin123", UserRole::ADMIN });
    users.push_back({ 2, "manager", "money", UserRole::MANAGER });
}

Product* Database::getProductById(int id) {
    if (products.find(id) != products.end()) {
        return &products[id];
    }
    return nullptr;
}

std::vector<Product> Database::getAllProducts() {
    std::vector<Product> list;
    for (auto const& [key, val] : products) {
        list.push_back(val);
    }
    return list;
}

void Database::updateProductZone(int id, int newZone) {
    if (products.find(id) != products.end()) {
        products[id].zoneId = newZone;
    }
}

Zone* Database::getZoneById(int id) {
    if (zones.find(id) != zones.end()) {
        return &zones[id];
    }
    return nullptr;
}

void Database::addLog(std::string action, std::string details) {
    static int counter = 1;
    logs.push_back({ counter++, getCurrentDateTime(), action, details });
}

std::vector<AuditLog> Database::getLogs() {
    return logs;
}

User* Database::authenticate(std::string username, std::string password) {
    for (auto& user : users) {
        if (user.username == username && user.password == password) {
            return &user;
        }
    }
    return nullptr;
}

void Database::saveData() {
    std::ofstream file("products_db.txt");
    if (file.is_open()) {
        for (auto const& [id, p] : products) {
            file << p.id << "|" << p.name << "|" << p.zoneId << "|" << p.quantity << "\n";
        }
        file.close();
        std::cout << "[DB] Data saved to disk (products_db.txt).\n";
    }
    else {
        std::cout << "[DB] Error saving file!\n";
    }
}

void Database::loadData() {
    std::ifstream file("products_db.txt");
    if (file.is_open()) {
        std::string line;
        while (std::getline(file, line)) {
            std::stringstream ss(line);
            std::string segment;
            std::vector<std::string> parts;

            while (std::getline(ss, segment, '|')) {
                parts.push_back(segment);
            }

            if (parts.size() >= 4) {
                int id = std::stoi(parts[0]);
                products[id].id = id;
                products[id].name = parts[1];
                products[id].zoneId = std::stoi(parts[2]);
                products[id].quantity = std::stoi(parts[3]);
            }
        }
        file.close();
    }
}