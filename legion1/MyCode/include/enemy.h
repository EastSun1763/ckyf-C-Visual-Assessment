// 所有敌方单位的类声明
#ifndef ENEMY_H_
#define ENEMY_H_

#include "unit.h"
#include <cmath>

namespace abyss {

// 在这里声明你的敌人类型
	class BaseEnemy:public Unit {
		int res_;
		double Pyres_;//物理抗性
	public:
		BaseEnemy(std::string id, std::string name, int hp, int atk,int res,double Pyres) :
			Unit(id, name , hp, atk), res_(res), Pyres_(Pyres) { }

		int Power() const override { return Atk(); };
		void OnTurn(BattleContext& ctx) override;

		bool IsHero() const override { return false; }

		//受伤函数
		int TakeDamage(int damage) override {
			const double real = std::min(damage*(1-Pyres_) - res_,1.0* hp_);
			const int actual = (int)std::lround(std::max(real,0.0));
			hp_ -= actual;
			return actual;
		}
	};

	//哥布林
	class Goblin :public BaseEnemy {
	public:
		Goblin(std::string id, std::string name, int hp, int atk, int res, double Pyres):
			BaseEnemy(std::move(id),std::move(name), hp, atk, res, Pyres) { }
	};

	//骷髅射手
	class SkelArcher :public BaseEnemy{
	public:
		SkelArcher(std::string id,std::string name,int hp,int atk, int res, double Pyres):
			BaseEnemy(std::move(id) ,std::move(name), hp, atk, res, Pyres) { }
	};

}  // namespace abyss

#endif  // ENEMY_H_
