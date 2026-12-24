#include "battle.h"
#include "unit.h"
#include "army_manager.h"
#include "robot.h"
#include "stages.h"
#include "report.h"

namespace abyss {

// 在这里实现三关的主循环
	//battle.h不给写，在这里写一个战场类来重载四个虚函数，后面石化的流程也要在这里写
	class BattleField:public BattleContext {
	private:
		AliveTable army_;
	public:
		AliveTable& army() { return army_; }

		// AliveOf拉上来写
		std::vector<class Unit*> AliveOf(bool hero_side) override {
			return army_.AliveOf(hero_side);
		};

		// 在敌方阵营加入一个单位（会立即输出 SPAWN）
		void SpawnEnemy(const std::string& id, const std::string& name,int hp, int atk) 
		override {}

		// 加入一个你已经构造好的敌方单位（用于需要特殊行为的召唤物）
		void SpawnEnemyUnit(std::shared_ptr<class Unit> unit) override {}

		// 让某个单位石化若干回合（石化期间不能行动，但仍会被攻击）
		void Petrify(const std::string& unit_id, int turns) override {}
	};

	void RunAllStages() {
		//主循环
		while (true) {

		}
	}
}  // namespace abyss
