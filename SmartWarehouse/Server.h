#pragma once
#include "Database.h"
#include <string>

class Server {
private:
    Database* db;
    int criticalLevel = 10;

public:
    Server(Database* database);

    bool processScan(int rfidTag, int newZoneId); // Об'єднана функція

    std::string searchProduct(std::string keyword);
    void checkInventoryLevels();

    bool login(std::string user, std::string pass);
    void showSystemLogs();
};