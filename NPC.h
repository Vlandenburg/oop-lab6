#pragma once
#include <string>
#include <cmath>
#include <memory>
#include "Observer.h"


class Visitor;

struct Point {
    int x, y;
    double dist(const Point& other) const {
        return std::sqrt(std::pow(x - other.x, 2) + std::pow(y - other.y, 2));
    }
};

enum NpcType { ORC, KNIGHT, BEAR };

// Базовый класс
class NPC : public Subject {
public:
    NpcType type;
    std::string name;
    Point coords;
    bool alive = true;

    NPC(NpcType t, const std::string& n, int x, int y) : type(t), name(n), coords{x, y} {}
    virtual ~NPC() = default;

    virtual void accept(Visitor& v) = 0; // Метод для Visitor
    
    // Вспомогательные методы
    bool isAlive() const { return alive; }
    void kill() { alive = false; }
};

// Конкретные классы
class Orc : public NPC {
public:
    Orc(std::string n, int x, int y) : NPC(ORC, n, x, y) {}
    void accept(Visitor& v) override;
};

class Knight : public NPC {
public:
    Knight(std::string n, int x, int y) : NPC(KNIGHT, n, x, y) {}
    void accept(Visitor& v) override;
};

class Bear : public NPC {
public:
    Bear(std::string n, int x, int y) : NPC(BEAR, n, x, y) {}
    void accept(Visitor& v) override;
};