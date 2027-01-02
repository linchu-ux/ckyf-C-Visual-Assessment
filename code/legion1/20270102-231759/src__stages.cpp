#include "battle.h"
#include "army_manager.h"
#include "enemy.h"
#include "report.h"
#include "robot.h"
#include "stages.h"

namespace abyss {

class BattleEngine : public BattleContext {
public:
    explicit BattleEngine(ArmyManager& mgr) : mgr_(mgr) {}

    void SpawnEnemy(const std::string& id, const std::string& name, int hp, int atk) override {
        (void)hp;
        (void)atk;
        auto e = std::make_shared<Goblin>(id, name);
        e->Announce();
        mgr_.AddEnemy(e);
    }

    void SpawnEnemyUnit(std::shared_ptr<Unit> unit) override {
        if (unit) {
            unit->Announce();
            mgr_.AddEnemy(unit);
        }
    }

    std::vector<Unit*> AliveOf(bool hero_side) override {
        return hero_side ? mgr_.AliveHeroes() : mgr_.AliveEnemies();
    }

    void Petrify(const std::string& unit_id, int turns) override {
        (void)unit_id;
        (void)turns;
    }

private:
    ArmyManager& mgr_;
};

void RunAllStages() {
    StageMark(1, "哥布林前哨");
    Msg("战斗开始");

    ArmyManager mgr;
    BattleEngine ctx(mgr);

    // 我方三人按顺序登场
    auto warrior = std::make_shared<Warrior>("warrior", "卡尔文");
    warrior->Announce();
    mgr.AddHero(warrior);

    auto shield = std::make_shared<Shield>("shield", "布莱恩");
    shield->Announce();
    mgr.AddHero(shield);

    auto cleric = std::make_shared<Cleric>("cleric", "艾琳");
    cleric->Announce();
    mgr.AddHero(cleric);

    // 第 1 关敌人
    SpawnStage1Enemies(mgr);

    int guard = 0;
    while (!mgr.AllEnemiesDead() && !mgr.AllHeroesDead() && guard < 300) {
        ++guard;

        // 我方依次出手
        for (auto& uptr : mgr.Heroes()) {
            Unit* u = uptr.get();
            if (!u->Alive()) continue;

            u->OnTurn(ctx);

            Unit* target = mgr.FirstAliveEnemy();
            if (target == nullptr) break;

            int dmg = target->TakeDamage(u->Power());
            Attack(u->Id(), target->Id(), dmg);

            if (!target->Alive()) {
                Die(target->Id());
            }
        }

        if (mgr.AllEnemiesDead()) break;

        // 敌方依次出手
        for (auto& uptr : mgr.Enemies()) {
            Unit* e = uptr.get();
            if (!e->Alive()) continue;

            // 优先打布莱恩，布莱恩死了再打第一个活着的我方
            Unit* target = mgr.FindAliveHeroById("shield");
            if (target == nullptr) {
                target = mgr.FirstAliveHero();
            }
            if (target == nullptr) break;

            int dmg = target->TakeDamage(e->Power());
            Attack(e->Id(), target->Id(), dmg);

            if (!target->Alive()) {
                Die(target->Id());
            }
        }

        if (mgr.AllHeroesDead()) break;
    }

    if (mgr.AllEnemiesDead()) {
        Msg("第 1 关胜利");
    } else {
        Msg("游戏结束");
    }
}

} // namespace abyss