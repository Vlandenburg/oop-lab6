#pragma once
#include <vector>
#include <string>
#include <iostream>
#include <fstream>
#include <algorithm>

// Интерфейс наблюдателя
class Observer {
public:
    virtual void update(const std::string& message) = 0;
    virtual ~Observer() = default;
};

class Subject {
    std::vector<Observer*> observers;
public:
    void attach(Observer* obs) { observers.push_back(obs); }
    void detach(Observer* obs) { 
        observers.erase(std::remove(observers.begin(), observers.end(), obs), observers.end());
    }
    void notify(const std::string& msg) {
        for (auto* obs : observers) obs->update(msg);
    }
};

// Логгер в консоль
class ConsoleLogger : public Observer {
public:
    void update(const std::string& msg) override {
        std::cout << "[LOG]: " << msg << std::endl;
    }
};

// Логгер в файл
class FileLogger : public Observer {
    std::ofstream file{"log.txt", std::ios::app};
public:
    void update(const std::string& msg) override {
        if (file.is_open()) file << msg << std::endl;
    }
};