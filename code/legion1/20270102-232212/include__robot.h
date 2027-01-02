// 我方三个单位的类声明
#ifndef ROBOT_H_
#define ROBOT_H_

#include "unit.h"

namespace abyss {
    class Warrior : public Unit 
    {
public:
    Warrior(std::string id, std::string name);
    bool IsHero() const override { return true; }
    int TakeDamage(int damage) override;
};

class Shield : public Unit {
public:
    Shield(std::string id, std::string name);
    bool IsHero() const override { return true; }
    int TakeDamage(int damage) override;
};

class Cleric : public Unit {
public:
    Cleric(std::string id, std::string name);
    bool IsHero() const override { return true; }
    int TakeDamage(int damage) override;
    void OnTurn(BattleContext& ctx) override;
};

// 在这里声明你的三个我方单位类

}  // namespace abyss

#endif  // ROBOT_H_
