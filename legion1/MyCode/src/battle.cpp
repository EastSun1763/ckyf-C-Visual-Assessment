#include "battle.h"
#include "unit.h"
#include "army_manager.h"
#include "robot.h"
#include "stages.h"
#include "report.h"
#include "enemy.h"
#include <vector>
#include <memory>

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
		override {
			auto it = std::make_shared<SumSkel>(id, name, hp, atk, 0, 0.0);
			army_.Add(it);
			it->Announce();
		}

		// 加入一个你已经构造好的敌方单位（用于需要特殊行为的召唤物）
		void SpawnEnemyUnit(std::shared_ptr<class Unit> unit) override {
			if (!unit) return;
			army_.Add(unit);
			unit->Announce();
		}

		// 让某个单位石化若干回合（石化期间不能行动，但仍会被攻击）
		void Petrify(const std::string& unit_id, int turns) override {
			for (auto test : AliveOf(true)) {
				if (test->Id() == unit_id) {
					if (auto* it = dynamic_cast<BaseHero*>(test)) {
						it->PetrRemain_ = turns;

						Msg(it->Name()+"被石化。");
					}
				}
			}
			
			//找要被石化的单位
			
		}
	};

	void RunAllStages() {
		//第一关
		{
			BattleField field;//引入当前战场
			StageMark(1, "腐化前哨");
			Level1(field.army());

			//主循环
			while (true) {
				//英雄方我方
				auto heroes = field.AliveOf(true);
				if (heroes.empty()) break;

				for (auto per : heroes) {
					if (per->Alive()) per->OnTurn(field);
				}

				//敌方
				auto enemies = field.AliveOf(false);
				if (enemies.empty()) break;

				for (auto per : enemies) {
					if (per->Alive()) per->OnTurn(field);
				}
			}

			//能来到这主循环就完了，一定有一方无人，判断
			auto heroes = field.AliveOf(true);

			if (heroes.empty()) {
				std::cout << "LOSE\n";
				return;//游戏结束
			}
		}
		
		//第二关
		{
			BattleField field;
			StageMark(2, "深渊召唤");
			Level2(field.army());

			//主循环
			while (true) {
				//英雄方我方
				auto heroes = field.AliveOf(true);
				if (heroes.empty()) break;

				for (auto per : heroes) {
					if (per->Alive()) per->OnTurn(field);
				}

				//敌方
				auto enemies = field.AliveOf(false);
				if (enemies.empty()) break;

				for (auto per : enemies) {
					if (per->Alive()) per->OnTurn(field);
				}
			}

			//能来到这主循环就完了，一定有一方无人，判断
			auto heroes = field.AliveOf(true);

			if (heroes.empty()) {
				std::cout << "LOSE\n";
				return;//游戏结束
			}
		}

		//第三关
		{
			BattleField field;
			StageMark(3, "深渊巨龙");
			Level3(field.army());

			//主循环
			while (true) {
				//精灵祝福
				if (field.army().Find("soul") != nullptr) {

					//治疗
					auto Aunits = field.AliveOf(true);

					for (auto test : Aunits) if (test->Hp() < test->MaxHp()) test->Heal(12);
				}
				

				//英雄方我方
				auto heroes = field.AliveOf(true);
				if (heroes.empty()) break;

				for (Unit* per : heroes) {
					if (!per->Alive()) continue;
					auto* test = dynamic_cast<BaseHero*>(per);
					if (test->PetrRemain_ > 0) {
						test->PetrRemain_--;
						if (test->PetrRemain_ > 0) continue;
					}
					per->OnTurn(field);
				}

				//敌方
				auto enemies = field.AliveOf(false);
				if (enemies.empty()) break;

				for (auto per : enemies) {
					if (per->Alive()) per->OnTurn(field);
				}
			}

			//能来到这主循环就完了，一定有一方无人，判断
			auto heroes = field.AliveOf(true);

			if (heroes.empty()) {
				std::cout << "LOSE\n";
				return;//游戏结束
			}		
		}
		std::cout << "WIN\n";
		return;//游戏胜利
	}
}  // namespace abyss
