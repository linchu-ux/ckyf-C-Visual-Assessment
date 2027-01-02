// 军队管理类：所有单位的增删查改
#ifndef ARMY_MANAGER_H_
#define ARMY_MANAGER_H_

#include <memory>
#include <string>
#include <vector>

#include "unit.h"

namespace abyss {

// 在这里声明你的管理类
class ArmyManager {
public:
    void AddHero(std::shared_ptr<Unit> unit) {
        heroes_.push_back(std::move(unit));
    }

    void AddEnemy(std::shared_ptr<Unit> unit) {
        enemies_.push_back(std::move(unit));
    }

    std::vector<std::shared_ptr<Unit>>& Heroes() { return heroes_; }
    std::vector<std::shared_ptr<Unit>>& Enemies() { return enemies_; }

    std::vector<Unit*> AliveHeroes() {
        std::vector<Unit*> res;
        for (auto& u : heroes_) {
            if (u->Alive()) res.push_back(u.get());
        }
        return res;
    }

    std::vector<Unit*> AliveEnemies() {
        std::vector<Unit*> res;
        for (auto& u : enemies_) {
            if (u->Alive()) res.push_back(u.get());
        }
        return res;
    }

    Unit* FindAliveHeroById(const std::string& id) {
        for (auto& u : heroes_) {
            if (u->Alive() && u->Id() == id) return u.get();
        }
        return nullptr;
    }

    Unit* FirstAliveHero() {
        for (auto& u : heroes_) {
            if (u->Alive()) return u.get();
        }
        return nullptr;
    }

    Unit* FirstAliveEnemy() {
        for (auto& u : enemies_) {
            if (u->Alive()) return u.get();
        }
        return nullptr;
    }

    bool AllEnemiesDead() {
        return AliveEnemies().empty();
    }

    bool AllHeroesDead() {
        return AliveHeroes().empty();
    }

private:
    std::vector<std::shared_ptr<Unit>> heroes_;
    std::vector<std::shared_ptr<Unit>> enemies_;
};

}  // namespace abyss

#endif  // ARMY_MANAGER_H_
