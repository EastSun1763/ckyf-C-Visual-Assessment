// 所有敌方单位的类声明
#ifndef ENEMY_H_
#define ENEMY_H_

#include "unit.h"

namespace abyss {

// 在这里声明你的敌人类型
	class BaseEnemy:public Unit {
		int Resistance_;
		double PyRst_;//物理抗性
	public:
		BaseEnemy(std::string id, std::string name, int hp, int atk,int Resistance,double PyRst) :
			Unit(id, name , hp, atk), Resistance_(Resistance), PyRst_(PyRst) { }

		int Power() const override;
		void OnTurn(BattleContext& ctx) override;

		bool IsHero() const override { return false; }
	};

	//哥布林
	class Goblin :public BaseEnemy {
	public:
		Goblin(std::string id, std::string name, int hp, int atk):
			BaseEnemy(id ,"哥布林",55,16,0,0.0){ }
	};

	//骷髅射手
	class SkelArcher :public BaseEnemy{
	public:
		SkelArcher(std::string id,std::string name,int hp,int atk):
			BaseEnemy(id ,"骷髅射手",40,12,0,0.0){ }
		bool IsHero() const override { return false; }
	};

}  // namespace abyss

#endif  // ENEMY_H_
