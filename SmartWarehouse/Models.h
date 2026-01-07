#pragma once
#include <string>
#include <vector>

enum class UserRole {
    ADMIN,
    MANAGER,
    WORKER
};

struct User {
    int id;
    std::string username;
    std::string password;
    UserRole role;
};

struct Product {
    int id;
    std::string name;
    std::string description;
    int zoneId;
    int quantity;
};

struct AuditLog {
    int logId;
    std::string timestamp;
    std::string actionType;
    std::string details;
};

struct Zone {
    int id;
    std::string name;
    int capacity;
    int currentCount;
};