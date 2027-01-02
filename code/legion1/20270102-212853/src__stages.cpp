// 三关的敌人配置
//
// 每一关的敌人名单与数值见左侧任务简报的「关卡设计表」。
// 你要自己设计一种数据结构，把三关的配置表达出来。
#include "battle.h"
#include "report.h"
#include "unit.h"
#include "robot.h"
#include "enemy.h"
#include "army_manager.h"

namespace abyss {

void RunAllStages() {
    StageMark(1,"哥布林前哨");
    Msg("战斗开始");
}

}// 在这里定义三关的配置


