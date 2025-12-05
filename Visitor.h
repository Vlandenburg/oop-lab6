#pragma once
#include "NPC.h"

// Интерфейс
class Visitor {
public:
    virtual void visit(Orc& orc) = 0;
    virtual void visit(Knight& knight) = 0;
    virtual void visit(Bear& bear) = 0;
};

// Реализация методов accept (должна быть видна после объявления Visitor)
inline void Orc::accept(Visitor& v) { v.visit(*this); }
inline void Knight::accept(Visitor& v) { v.visit(*this); }
inline void Bear::accept(Visitor& v) { v.visit(*this); }

// Логика боя
class BattleVisitor : public Visitor {
    std::shared_ptr<NPC> defender; // Тот, на кого нападают
    double range;

public:
    BattleVisitor(std::shared_ptr<NPC> def, double r) : defender(def), range(r) {}

    // Если нападает Орк
    void visit(Orc& attacker) override {
        if (attacker.coords.dist(defender->coords) > range) return;
        
        // Орк убивает Медведя
        if (auto bear = std::dynamic_pointer_cast<Bear>(defender)) {
            kill(attacker, *bear);
        }
    }

    // Если нападает Рыцарь
    void visit(Knight& attacker) override {
        if (attacker.coords.dist(defender->coords) > range) return;

        // Рыцарь убивает Орка
        if (auto orc = std::dynamic_pointer_cast<Orc>(defender)) {
            kill(attacker, *orc);
        }
    }

    // Если нападает Медведь
    void visit(Bear& attacker) override {
        if (attacker.coords.dist(defender->coords) > range) return;

        // Медведь убивает Рыцаря
        if (auto knight = std::dynamic_pointer_cast<Knight>(defender)) {
            kill(attacker, *knight);
        }
    }

private:
    void kill(NPC& attacker, NPC& victim) {
        if (victim.isAlive()) {
            victim.kill();
            attacker.notify(attacker.name + " killed " + victim.name);
        }
    }
};