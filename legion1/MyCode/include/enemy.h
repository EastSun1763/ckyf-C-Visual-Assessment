// 所有敌方单位的类声明
#ifndef ENEMY_H_
#define ENEMY_H_

#include "unit.h"

namespace abyss {

// 在这里声明你的敌人类型

	//哥布林
	class gob1 :public Unit {
		int Resistance_;
		double PyRst_;//物理抗性
	public:
		gob1(std::string id, std::string name, int hp, int atk):
			Unit("gob1","哥布林",55,16),Resistance_(0),PyRst_(0.0){ }

		int Power() const override;
		void OnTurn(BattleContext& ctx) override;

		bool IsHero() const override { return false; }
	};

	class gob2 :public Unit {
		int Resistance_;
		double PyRst_;
	public:
		gob2(std::string id, std::string name, int hp, int atk) :
			Unit("gob1", "哥布林", 55, 16), Resistance_(0), PyRst_(0.0) { }

		int Power() const override;
		void OnTurn(BattleContext& ctx) override;

		bool IsHero() const override { return false; }
	};

	//骷髅射手
	class a1 :public Unit {
		int Resistance_;
		double PyRst_;
	public:
		a1(std::string id,std::string name,int hp,int atk):
			Unit("a1","骷髅射手",40,12),Resistance_(0),PyRst_(0.0){ }
		bool IsHero() const override { return false; }
	};

	class a2 :public Unit {
		int Resistance_;
		double PyRst_;
	public:
		a2(std::string id, std::string name, int hp, int atk) :
			Unit("a1", "骷髅射手", 40, 12), Resistance_(0), PyRst_(0.0) { }

		int Power() const override;
		void OnTurn(BattleContext& ctx) override;

		bool IsHero() const override { return false; }
	};

	class a3 :public Unit {
		int Resistance_;
		double PyRst_;
	public:
		a3(std::string id, std::string name, int hp, int atk) :
			Unit("a1", "骷髅射手", 40, 12), Resistance_(0), PyRst_(0.0) { }

		int Power() const override;
		void OnTurn(BattleContext& ctx) override;

		bool IsHero() const override { return false; }
	};

}  // namespace abyss

#endif  // ENEMY_H_
