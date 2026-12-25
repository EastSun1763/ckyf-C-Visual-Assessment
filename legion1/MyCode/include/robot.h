// 我方三个单位的类声明
#ifndef ROBOT_H_
#define ROBOT_H_

#include "unit.h"
#include "report.h"
#include <memory>

namespace abyss {

// 在这里声明你的三个我方单位类
	class BaseHero :public Unit {
	private:
		int res_;
	public:
		int PetrRemain_ = 0;//默认没有

		BaseHero(std::string id, std::string name, int hp, int atk, int res) :
			Unit(id , name , hp , atk), res_(res) {
		}

		int Power() const override { return Atk(); };
		void OnTurn(BattleContext& ctx) override;

		bool IsHero() const override { return true; }

		//受伤函数
		int TakeDamage(int damage) override{
			const int real = std::max(damage - res_, 0);
			const int actual = std::min(real, hp_);
			hp_ -= actual;
			return actual;
		}

		//灵魂侵蚀函数
		int Infected(int inf) {
			const int actual = std::min(hp_, inf);
			hp_ -= actual;
			return actual;
		}
	};


	//卡尔文
	class Teammate1 :public BaseHero {
	public:
		Teammate1(std::string id, std::string name, int hp, int atk,int res) :
			BaseHero(std::move(id), std::move(name), hp, atk, res) { }
	};

	//布莱恩
	class Teammate2 :public BaseHero {
	public:
		Teammate2(std::string id,std::string name,int hp,int atk,int res):
			BaseHero(std::move(id), std::move(name), hp, atk, res) { }
	};

	//艾琳
	class Teammate3 :public BaseHero {
		int HealthUp_;
	public:
		int turns_ = 0;
		Teammate3(std::string id, std::string name, int hp, int atk, int res) :
			BaseHero(std::move(id), std::move(name), hp, atk, res) ,HealthUp_(15){ }

		void OnTurn(BattleContext& ctx) override {
			turns_++;

			//解除石化
			auto heroes = ctx.AliveOf(true);

			for (auto per : heroes) {
				if (dynamic_cast<BaseHero*>(per)->PetrRemain_) {
					dynamic_cast<BaseHero*>(per)->PetrRemain_ = 0;
					Msg("艾琳净化了被石化的同伴。");
					return;
				}
			}

			//治疗
			auto Aunits = ctx.AliveOf(true);

			bool Injured=false;//默认没人受伤
			for (auto test : Aunits) {
				if (test->Hp() < test->MaxHp()) {
					Injured = true;
					break;
				}
				Injured = false;
			}

			if (Injured) {
				auto it = std::min_element(Aunits.begin(), Aunits.end(), [](const Unit* a, const Unit* b) {
					return (a->MaxHp()-a->Hp()) > (b->MaxHp()-b->Hp());});
				if (it != Aunits.end()) {
					(*it)->Heal(HealthUp_);
				}
			}
		};
	};

}  // namespace abyss

#endif  // ROBOT_H_
