#include "Server.h"
#include <iostream>
#include <sstream>

Server::Server(Database* database) : db(database) {}

bool Server::processScan(int rfidTag, int newZoneId) {

    Product* p = db->getProductById(rfidTag);
    if (!p) {
        db->addLog("IOT_ERROR", "Scan failed: Unknown tag " + std::to_string(rfidTag));
        std::cout << "[SERVER] ERROR: Unknown tag." << std::endl;
        return false;
    }

    Zone* targetZone = db->getZoneById(newZoneId);
    if (!targetZone) {
        std::cout << "[SERVER] ERROR: Zone " << newZoneId << " does not exist.\n";
        return false;
    }

    if (targetZone->currentCount >= targetZone->capacity) {
        db->addLog("MOVE_ERROR", "Zone " + std::to_string(newZoneId) + " is FULL!");
        std::cout << "[SERVER] ERROR: Target zone is full! Capacity: " << targetZone->capacity << "\n";
        return false;
    }

    int oldZone = p->zoneId;
    db->updateProductZone(rfidTag, newZoneId);
    targetZone->currentCount++;
    std::stringstream ss;
    ss << "Product " << p->name << " moved: Zone " << oldZone << " -> " << newZoneId;
    db->addLog("IOT_MOVE", ss.str());

    std::cout << "[SERVER] SUCCESS: " << ss.str() << std::endl;
    return true;
}

std::string Server::searchProduct(std::string keyword) {
    auto all = db->getAllProducts();
    std::stringstream result;
    bool found = false;

    for (const auto& p : all) {
        if (p.name.find(keyword) != std::string::npos) {
            result << "Found: [" << p.name << "] at Zone " << p.zoneId << ", Qty: " << p.quantity << "\n";
            found = true;
        }
    }
    return found ? result.str() : "No products found.";
}

void Server::checkInventoryLevels() {
    auto all = db->getAllProducts();
    std::cout << "\n--- [Business Logic] Stock Check ---" << std::endl;
    for (const auto& p : all) {
        if (p.quantity < criticalLevel) {
            std::cout << "ALERT: Product [" << p.name << "] is low (" << p.quantity << "). Auto-ordering..." << std::endl;
            db->addLog("AUTO_ORDER", "Ordered more " + p.name);
        }
        else {
            std::cout << "OK: [" << p.name << "]" << std::endl;
        }
    }
    std::cout << "------------------------------------\n";
}

bool Server::login(std::string user, std::string pass) {
    User* u = db->authenticate(user, pass);
    if (u) {
        db->addLog("AUTH", "User logged in: " + user);
        return true;
    }
    db->addLog("AUTH_FAIL", "Failed login attempt: " + user);
    return false;
}

void Server::showSystemLogs() {
    auto logs = db->getLogs();
    std::cout << "\n=== SYSTEM AUDIT LOGS ===" << std::endl;
    for (const auto& log : logs) {
        std::cout << "[" << log.timestamp << "] " << log.actionType << ": " << log.details << std::endl;
    }
    std::cout << "=========================\n";
}