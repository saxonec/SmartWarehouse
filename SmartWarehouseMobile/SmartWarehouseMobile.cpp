#include <iostream>
#include "../SmartWarehouse/Database.h"
#include "../SmartWarehouse/Server.h"
#include "../SmartWarehouse/Clients.h"

void setupConsoleMobile() {
    setlocale(LC_ALL, "Ukrainian");
}

int main() {
    setupConsoleMobile();

    Database db;
    db.loadData();

    Server server(&db);
    MobileClient mobile(&server);

    std::cout << "\n================================" << std::endl;
    std::cout << "   MOBILE TERMINAL v1.0        " << std::endl;
    std::cout << "   (Тільки для персоналу)      " << std::endl;
    std::cout << "================================" << std::endl;

    while (true) {
        std::cout << "\n[MENU]" << std::endl;
        std::cout << "1. Знайти товар" << std::endl;
        std::cout << "2. Оновити дані (перечитати БД)" << std::endl;
        std::cout << "0. Вихід" << std::endl;
        std::cout << "> ";

        int choice;
        std::cin >> choice;

        switch (choice) {
        case 1:
            mobile.findItem();
            break;
        case 2:
            db.loadData();
            std::cout << "Дані успішно оновлено з серверу." << std::endl;
            break;
        case 0:
            return 0;
        default:
            std::cout << "Невірна команда." << std::endl;
        }
    }
}