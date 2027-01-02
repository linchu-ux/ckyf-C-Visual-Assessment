// 所有敌方单位的类声明
#ifndef ENEMY_H_
#define ENEMY_H_

#include "unit.h"

namespace abyss {

// 在这里声明你的敌人类型
class Goblin : public Unit {
public:
    Goblin(std::string id, std::string name);
    bool IsHero() const override { return false; }
};

class SkeletonArcher : public Unit {
public:
    SkeletonArcher(std::string id, std::string name);
    bool IsHero() const override { return false; }
};

}  // namespace abyss

#endif  // ENEMY_H_