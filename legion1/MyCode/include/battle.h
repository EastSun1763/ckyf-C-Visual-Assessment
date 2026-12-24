// ============================================================
//  战斗入口（只读）
// ============================================================
#ifndef BATTLE_H_
#define BATTLE_H_

namespace abyss {

// 依次打完本 DLC 的三关。
// 每一关开始前调用 StageMark()，全部打完后输出 WIN 或 LOSE。
void RunAllStages();
	
}  // namespace abyss

#endif  // BATTLE_H_
