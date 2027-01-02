#include "robot.h"

namespace abyss {

// 在这里实现三个我方单位
Warrior::Warrior(std::string id, std::string name)
    : Unit(std::move(id), std::move(name), 150, 24) {}

int Warrior::TakeDamage(int damage) {
    const int reduced = std::max(0, damage - 2);
    return Unit::TakeDamage(reduced);
}

Shield::Shield(std::string id, std::string name)
    : Unit(std::move(id), std::move(name), 180, 11) {}

int Shield::TakeDamage(int damage) {
    const int reduced = std::max(0, damage - 4);
    return Unit::TakeDamage(reduced);
}

Cleric::Cleric(std::string id, std::string name)
    : Unit(std::move(id), std::move(name), 130, 4) {}

int Cleric::TakeDamage(int damage) {
    return Unit::TakeDamage(damage);
}

void Cleric::OnTurn(BattleContext& ctx) {
    auto heroes = ctx.AliveOf(true);
    Unit* worst = nullptr;
    int max_lost = 0;

    for (Unit* u : heroes) {
        int lost = u->MaxHp() - u->Hp();
        if (lost > max_lost) {
            max_lost = lost;
            worst = u;
        }
    }

    if (worst != nullptr) {
        worst->Heal(15);
    }
}

}  // namespace abyss

