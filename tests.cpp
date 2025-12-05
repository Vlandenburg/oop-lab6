#include <gtest/gtest.h>
#include <memory>
#include "Factory.h"
#include "Visitor.h"
#include "Observer.h"

// --- Вспомогательный класс для тестирования Observer ---
// Он запоминает последнее сообщение, чтобы мы могли проверить его в тесте
class TestLogger : public Observer {
public:
    std::string lastMessage;
    void update(const std::string& message) override {
        lastMessage = message;
    }
    void clear() { lastMessage = ""; }
};

// --- Тест Фабрики ---
TEST(FactoryTest, CreateTypes) {
    auto orc = Factory::create("Orc", "Thrall", 0, 0);
    auto knight = Factory::create("Knight", "Arthur", 10, 10);
    auto bear = Factory::create("Bear", "Pooh", 20, 20);

    EXPECT_EQ(orc->type, ORC);
    EXPECT_EQ(knight->type, KNIGHT);
    EXPECT_EQ(bear->type, BEAR);
    EXPECT_EQ(orc->name, "Thrall");
}

TEST(FactoryTest, InvalidType) {
    EXPECT_THROW(Factory::create("Alien", "X", 0, 0), std::runtime_error);
}

// --- Тест Observer ---
TEST(ObserverTest, Notification) {
    auto orc = Factory::create("Orc", "TestOrc", 0, 0);
    TestLogger logger;
    orc->attach(&logger);

    orc->notify("Hello World");
    EXPECT_EQ(logger.lastMessage, "Hello World");

    orc->detach(&logger);
    logger.clear();
    orc->notify("New Message");
    EXPECT_EQ(logger.lastMessage, ""); // Сообщение не должно прийти
}

// --- Тесты логики боя (Вариант 7) ---

// 1. Орк убивает Медведя
TEST(BattleTest, OrcKillsBear) {
    auto orc = Factory::create("Orc", "Attacker", 0, 0);
    auto bear = Factory::create("Bear", "Victim", 0, 0); // Та же клетка
    TestLogger logger;
    orc->attach(&logger);

    BattleVisitor v(bear, 100.0);
    orc->accept(v);

    EXPECT_FALSE(bear->isAlive());
    EXPECT_TRUE(orc->isAlive());
    // Проверяем лог
    EXPECT_NE(logger.lastMessage.find("killed"), std::string::npos);
}

// 2. Медведь убивает Рыцаря
TEST(BattleTest, BearKillsKnight) {
    auto bear = Factory::create("Bear", "Attacker", 0, 0);
    auto knight = Factory::create("Knight", "Victim", 5, 5); 
    
    BattleVisitor v(knight, 100.0);
    bear->accept(v);

    EXPECT_FALSE(knight->isAlive());
    EXPECT_TRUE(bear->isAlive());
}

// 3. Рыцарь убивает Орка
TEST(BattleTest, KnightKillsOrc) {
    auto knight = Factory::create("Knight", "Attacker", 0, 0);
    auto orc = Factory::create("Orc", "Victim", 10, 0); 
    
    BattleVisitor v(orc, 100.0);
    knight->accept(v);

    EXPECT_FALSE(orc->isAlive());
    EXPECT_TRUE(knight->isAlive());
}

// 4. Проверка "Мирных" комбинаций (или обратных атак)
// Например, Орк НЕ убивает Рыцаря (Рыцарь убивает Орка, но тут атакует Орк)
TEST(BattleTest, OrcVsKnight_NoEffect) {
    auto orc = Factory::create("Orc", "Attacker", 0, 0);
    auto knight = Factory::create("Knight", "Defender", 0, 0); 
    
    BattleVisitor v(knight, 100.0);
    orc->accept(v); // Орк пытается атаковать Рыцаря

    EXPECT_TRUE(knight->isAlive());
    EXPECT_TRUE(orc->isAlive());
}

// 5. Проверка дистанции
TEST(BattleTest, RangeCheck) {
    auto orc = Factory::create("Orc", "Attacker", 0, 0);
    auto bear = Factory::create("Bear", "Victim", 200, 200); // Далеко
    
    // Дистанция атаки 100, между ними > 280
    BattleVisitor v(bear, 100.0);
    orc->accept(v);

    EXPECT_TRUE(bear->isAlive()); // Медведь должен выжить
}

int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}