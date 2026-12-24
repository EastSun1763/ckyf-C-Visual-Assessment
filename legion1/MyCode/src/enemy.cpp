#include "enemy.h"
#include "report.h"

namespace abyss {

// 在这里实现所有敌人类型
	void BaseEnemy::OnTurn(BattleContext& ctx) {
		auto AUHe = ctx.AliveOf(true);
		if (AUHe.empty()) return;
		else {
			Unit* target=nullptr;

			//布莱恩活着就打他
			for (auto test : AUHe) {
				if (test->Id() == "shield") {
					if (test->Alive()) {
						target = test; 
					}
					break;
				}
			}

			//死了就打第一个			
			if(target==nullptr) target = AUHe.front();

			//拿到伤害
			int raw=Power();
			
			//攻击
			int actual = target->TakeDamage(raw);
			Attack(Id(), target->Id(), actual);

			//被击杀
			if (!target->Alive()) Die(target->Id());

			return;
		}
	}
}  // namespace abyss
