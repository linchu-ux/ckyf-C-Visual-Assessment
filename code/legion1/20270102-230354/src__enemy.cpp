#include "enemy.h"

namespace abyss {

// 在这里实现所有敌人类型
Goblin::Goblin(std::string id, std::string name)
    : Unit(std::move(id), std::move(name), 55, 16) {}

SkeletonArcher::SkeletonArcher(std::string id, std::string name)
    : Unit(std::move(id), std::move(name), 40, 12) {}
}  // namespace abyss

