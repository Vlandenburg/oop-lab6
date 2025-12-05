#include <iostream>
#include <vector>
#include <string>
#include <limits> // Для очистки буфера
#include <cctype> // Для toupper/tolower
#include <algorithm>
#include "Factory.h"
#include "Visitor.h"

// Функция для приведения ввода к формату "Orc", "Knight", "Bear"
std::string fixType(std::string s) {
    if (s.empty()) return "";
    // Первая буква - заглавная
    s[0] = std::toupper(s[0]);
    // Остальные - строчные
    for (size_t i = 1; i < s.size(); ++i) {
        s[i] = std::tolower(s[i]);
    }
    return s;
}

// Сохранение в файл
void save(const std::vector<std::shared_ptr<NPC>>& npcs, const std::string& filename) {
    std::ofstream fs(filename);
    fs << npcs.size() << "\n";
    for (const auto& npc : npcs) {
        std::string typeStr;
        if (npc->type == ORC) typeStr = "Orc";
        else if (npc->type == KNIGHT) typeStr = "Knight";
        else typeStr = "Bear";
        fs << typeStr << " " << npc->name << " " << npc->coords.x << " " << npc->coords.y << "\n";
    }
    std::cout << "Saved to " << filename << std::endl;
}

// Загрузка из файла
std::vector<std::shared_ptr<NPC>> load(const std::string& filename) {
    std::vector<std::shared_ptr<NPC>> result;
    std::ifstream fs(filename);
    if (!fs.is_open()) {
        std::cout << "Error opening file: " << filename << std::endl;
        return result;
    }
    
    int count; fs >> count;
    std::string type, name;
    int x, y;
    while (count-- > 0 && fs >> type >> name >> x >> y) {
        try {
            result.push_back(Factory::create(type, name, x, y));
        } catch (...) {
            std::cout << "Error loading NPC: " << type << std::endl;
        }
    }
    std::cout << "Loaded from " << filename << std::endl;
    return result;
}

void printMap(const std::vector<std::shared_ptr<NPC>>& npcs) {
    std::cout << "\n--- Map Status ---\n";
    if (npcs.empty()) {
        std::cout << "(Map is empty)\n";
    }
    for (const auto& npc : npcs) {
        std::string t = (npc->type == ORC) ? "Orc" : (npc->type == KNIGHT) ? "Knight" : "Bear";
        std::cout << t << " " << npc->name << " (" << npc->coords.x << ", " << npc->coords.y << ") "
                  << (npc->isAlive() ? "ALIVE" : "DEAD") << "\n";
    }
    std::cout << "------------------\n";
}

int main() {
    std::vector<std::shared_ptr<NPC>> npcs;
    ConsoleLogger consoleLog;
    FileLogger fileLog;

    while (true) {
        std::cout << "\nSelect action:\n";
        std::cout << "1. Add NPC\n";
        std::cout << "2. Save to file\n";
        std::cout << "3. Load from file\n";
        std::cout << "4. Show Map\n";
        std::cout << "5. START BATTLE (Range: 100)\n";
        std::cout << "6. Exit\n";
        std::cout << "> ";

        int choice;
        // Защита ввода меню
        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Error: Please enter a number!\n";
            continue;
        }

        if (choice == 1) {
            std::string type, name;
            int x, y;

            // --- ВВОД ТИПА С ПРОВЕРКОЙ ---
            while (true) {
                std::cout << "Enter type (Orc, Knight, Bear): ";
                std::cin >> type;
                type = fixType(type); // Превращает "orc" в "Orc"
                
                if (type == "Orc" || type == "Knight" || type == "Bear") {
                    break; // Тип правильный, идем дальше
                }
                std::cout << "Invalid type! Must be Orc, Knight or Bear.\n";
            }

            std::cout << "Enter name: ";
            std::cin >> name;
            
            // --- ВВОД КООРДИНАТ С ЗАЩИТОЙ ---
            while (true) {
                std::cout << "Enter X (0-500): ";
                if (std::cin >> x && x >= 0 && x <= 500) break;
                else {
                    std::cin.clear(); std::cin.ignore(10000, '\n');
                    std::cout << "Invalid X! Must be a number 0-500.\n";
                }
            }

            while (true) {
                std::cout << "Enter Y (0-500): ";
                if (std::cin >> y && y >= 0 && y <= 500) break;
                else {
                    std::cin.clear(); std::cin.ignore(10000, '\n');
                    std::cout << "Invalid Y! Must be a number 0-500.\n";
                }
            }

            // Создаем NPC
            try {
                auto npc = Factory::create(type, name, x, y);
                npc->attach(&consoleLog);
                npc->attach(&fileLog);
                npcs.push_back(npc);
                std::cout << "Successfully added " << type << " " << name << "!\n";
            } catch (const std::exception& e) {
                std::cout << "Error creating NPC: " << e.what() << "\n";
            }
        }
        else if (choice == 2) {
            std::string filename;
            std::cout << "Enter filename: ";
            std::cin >> filename;
            save(npcs, filename);
        }
        else if (choice == 3) {
            std::string filename;
            std::cout << "Enter filename: ";
            std::cin >> filename;
            npcs = load(filename);
            for (auto& npc : npcs) {
                npc->attach(&consoleLog);
                npc->attach(&fileLog);
            }
        }
        else if (choice == 4) {
            printMap(npcs);
        }
        else if (choice == 5) {
            double range;
            std::cout << "Enter battle range: ";
            // Ввод дальности с проверкой
            if (!(std::cin >> range) || range < 0) {
                std::cin.clear();
                std::cin.ignore(10000, '\n');
                std::cout << "Invalid range! Using default 100.0\n";
                range = 100.0;
            }

            std::cout << "\n!!! BATTLE STARTED (Range: " << range << ") !!!\n";
            bool fightHappened = false;

            for (auto& attacker : npcs) {
                for (auto& defender : npcs) {
                    if (attacker != defender && attacker->isAlive() && defender->isAlive()) {
                        BattleVisitor v(defender, range);
                        attacker->accept(v);
                        fightHappened = true;
                    }
                }
            }
            printMap(npcs);
        }
        else if (choice == 6) {
            break;
        }
        else {
            std::cout << "Invalid choice! Enter number 1-6.\n";
        }
    }

    return 0;
}