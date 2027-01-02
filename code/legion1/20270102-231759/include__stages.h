// 三关配置的声明
#ifndef STAGES_H_
#define STAGES_H_

#include "army_manager.h"

namespace abyss {

// 在这里声明构造三关的函数
void SpawnStage1Enemies(ArmyManager& mgr) {
    auto gob1 = std::make_shared<Goblin>("gob1", "哥布林");
    gob1->Announce();
    mgr.AddEnemy(gob1);

    auto gob2 = std::make_shared<Goblin>("gob2", "哥布林");
    gob2->Announce();
    mgr.AddEnemy(gob2);

    auto a1 = std::make_shared<SkeletonArcher>("a1", "骷髅弓箭手");
    a1->Announce();
    mgr.AddEnemy(a1);

    auto a2 = std::make_shared<SkeletonArcher>("a2", "骷髅弓箭手");
    a2->Announce();
    mgr.AddEnemy(a2);

    auto a3 = std::make_shared<SkeletonArcher>("a3", "骷髅弓箭手");
    a3->Announce();
    mgr.AddEnemy(a3);
}  // namespace abyss

#endif  // STAGES_H_
