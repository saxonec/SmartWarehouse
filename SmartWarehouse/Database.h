#pragma once
#include "Models.h"
#include <map>
#include <vector>
#include <string>

class Database {
private:
    std::map<int, Product> products;
    std::map<int, Zone> zones;
    std::vector<AuditLog> logs;
    std::vector<User> users;

public:
    Database();

    Product* getProductById(int id);
    std::vector<Product> getAllProducts();
    void updateProductZone(int id, int newZone);

    Zone* getZoneById(int id);

    void addLog(std::string action, std::string details);
    std::vector<AuditLog> getLogs();

    User* authenticate(std::string username, std::string password);

    void saveData();
    void loadData();
};