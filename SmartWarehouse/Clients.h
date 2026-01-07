#pragma once
#include "Server.h"

class IoTClient {
private:
    Server* server;
    struct Settings {
        std::string scannerIp;
        int deviceId;
        bool isSoundEnabled;
    } config;

public:
    IoTClient(Server* srv);
    void simulateScan();
    void openSettings();
};

class WebClient {
private:
    Server* server;
public:
    WebClient(Server* srv);
    void dashboard();
};

class MobileClient {
private:
    Server* server;
public:
    MobileClient(Server* srv);
    void findItem();
};