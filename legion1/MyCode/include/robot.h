// 我方三个单位的类声明
#ifndef ROBOT_H_
#define ROBOT_H_

#include "unit.h"
#include <memory>

namespace abyss {

// 在这里声明你的三个我方单位类
	class BaseHero :public Unit {
		int Resistance_;
	public:
		BaseHero(std::string id, std::string name, int hp, int atk, int Resistance) :
			Unit(id , name , hp , atk), Resistance_(Resistance) {
		}

		int Power() const override;
		void OnTurn(BattleContext& ctx) override;

		bool IsHero() const override { return true; }
	};


	//卡尔文
	class Teammate1 :public BaseHero {
	public:
		Teammate1(std::string id, std::string name, int hp, int atk,int Resistance) :
			BaseHero("warrior", "卡尔文", 150, 24,2){ }
	};

	//布莱恩
	class Teammate2 :public BaseHero {
	public:
		Teammate2(std::string id,std::string name,int hp,int atk,int Resistance):
			BaseHero("shield","布莱恩",180,11,4){ }
	};

	//艾琳
	class Teammate3 :public BaseHero {
		int HealthUp_;
	public:
		Teammate3(std::string id, std::string name, int hp, int atk) :
			BaseHero("cleric", "艾琳", 130, 4, 0), HealthUp_(15) { }

		void OnTurn(BattleContext& ctx) override {
			//治疗
			std::vector<class Unit* > Aunits = ctx.AliveOf(true);
			auto it = std::min_element(Aunits.begin(), Aunits.end(), [](const Unit* a, const Unit* b) {
				return (a->MaxHp()-a->Hp()) > (b->MaxHp()-b->Hp());});
			if (it != Aunits.end()) {
				(*it)->Heal(HealthUp_);
			}
		};
	};

}  // namespace abyss

#endif  // ROBOT_H_
