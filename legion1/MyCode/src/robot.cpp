#include "robot.h"
#include "report.h"

namespace abyss {

// 在这里实现三个我方单位
	void BaseHero::OnTurn(BattleContext& ctx) {
		auto AUEnemy = ctx.AliveOf(false);
		if (AUEnemy.empty()) return;
		else{
			Unit* target = AUEnemy.front();			
			auto temp = dynamic_cast<BaseHero*>(target);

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
