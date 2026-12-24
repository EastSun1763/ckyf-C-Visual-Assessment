// 我方三个单位的类声明
#ifndef ROBOT_H_
#define ROBOT_H_

#include "unit.h"
#include <memory>

namespace abyss {

// 在这里声明你的三个我方单位类

	//卡尔文
	class Teammate1 :public Unit {
		int Resistance_;
	public:
		Teammate1(std::string id, std::string name, int hp, int atk) :
			Unit("warrior", "卡尔文", 150, 24), Resistance_(2){ }
		
		int Power() const override;
		void OnTurn(BattleContext& ctx) override;
		
		bool IsHero() const override { return true; }
	};

	//布莱恩
	class Teammate2 :public Unit {
		int Resistance_;
	public:
		Teammate2(std::string id,std::string name,int hp,int atk):
			Unit("shield","布莱恩",180,11),Resistance_(4){ }

		int Power() const override;
		void OnTurn(BattleContext& ctx) override;

		bool IsHero() const override { return true; }
	};

	//艾琳
	class Teammate3 :public Unit {
		int Resistance_;
		int HealthUp_;
	public:
		Teammate3(std::string id, std::string name, int hp, int atk) :
			Unit("cleric", "艾琳", 130, 4), Resistance_(0), HealthUp_(15) { }

		int Power() const override;
		void OnTurn(BattleContext& ctx) override {
			//治疗
			std::vector<class Unit* > Aunits = ctx.AliveOf(true);
			auto it = std::min_element(Aunits.begin(), Aunits.end(), [](const Unit* a, const Unit* b) {
				return (a->MaxHp()-a->Hp()) > (b->MaxHp()-b->Hp());});
			if (it != Aunits.end()) {
				(*it)->Heal(HealthUp_);
			}
		};

		bool IsHero() const override { return true; }
	};

}  // namespace abyss

#endif  // ROBOT_H_
