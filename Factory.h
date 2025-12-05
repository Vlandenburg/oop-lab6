#pragma once
#include "NPC.h"
#include <memory>
#include <stdexcept>
// Удобные умные указатели
class Factory {
public:
    static std::shared_ptr<NPC> create(const std::string& type, const std::string& name, int x, int y) {
        if (type == "Orc") return std::make_shared<Orc>(name, x, y);
        if (type == "Knight") return std::make_shared<Knight>(name, x, y);
        if (type == "Bear") return std::make_shared<Bear>(name, x, y);
        throw std::runtime_error("Unknown type: " + type);
    }
};