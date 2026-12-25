// 所有敌方单位的类声明
#ifndef ENEMY_H_
#define ENEMY_H_

#include "unit.h"
#include "robot.h"
#include <cmath>

namespace abyss {

// 在这里声明你的敌人类型
	class BaseEnemy:public Unit {	
		int res_;
	public:
		double Pyres_;//物理抗性

		BaseEnemy(std::string id, std::string name, int hp, int atk,int res,double Pyres) :
			Unit(id, name , hp, atk), res_(res), Pyres_(Pyres) { }

		int Power() const override { return Atk(); };
		void OnTurn(BattleContext& ctx) override;

		bool IsHero() const override { return false; }

		//受伤函数
		int TakeDamage(int damage) override {
			const double real = std::min(damage*(1-Pyres_) - res_,1.0* hp_);
			const int actual = static_cast<int>(std::max(real,0.0));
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

	//深渊法师
	class AbyssMage :public BaseEnemy {
	private:
		int RoundCnt_ = 0;
		int NumMax_ = 5;
		int SumNum_ = 0;
		int HealthUp_ = 14;
	public:
		AbyssMage(std::string id,std::string name,int hp,int atk,int res,double Pyres):
			BaseEnemy(std::move(id), std::move(name), hp, atk, res, Pyres) { }

		void OnTurn(BattleContext& ctx) override {
			RoundCnt_++;//在第一个，该他就已经结束了一个回合了

			//召唤
			if (RoundCnt_ % 3 == 0 && ctx.AliveOf(false).size() < NumMax_) {
				SumNum_++;
				std::string id = "skel" + std::to_string(SumNum_);

				ctx.SpawnEnemy(std::move(id), "召唤骷髅", 35, 11);
			}

			//治疗
			auto Aunits = ctx.AliveOf(true);

			//造个新容器
			std::vector<class Unit*> hurt;

			for (auto test : Aunits) {
				if (test->Hp() < test->MaxHp()) {
					hurt.push_back(test);
				}
			}

			auto it = std::min_element(hurt.begin(), hurt.end(), [](const Unit* a, const Unit* b) {
				return a->Hp() < b->Hp();});
			if (it != hurt.end()) {
				(*it)->Heal(HealthUp_);
			}

			//普攻
			BaseEnemy::OnTurn(ctx);
		}
	};

	//召唤骷髅
	class SumSkel:public BaseEnemy{
	public:
		SumSkel(std::string id, std::string name, int hp, int atk, int res, double Pyres) :
			BaseEnemy(std::move(id), std::move(name), hp, atk, res, Pyres) {
		}
	};

	//骨甲卫士
	class SkelWarden :public BaseEnemy {
	public:
		SkelWarden(std::string id, std::string name, int hp, int atk, int res, double Pyres) :
			BaseEnemy(std::move(id), std::move(name), hp, atk, res, Pyres) {
		}
	};

	//龙灵
	class DragonSoul :public BaseEnemy {
	public:
		bool to_infect_ = true;

		DragonSoul(std::string id, std::string name, int hp, int atk, int res, double Pyres) :
			BaseEnemy(std::move(id), std::move(name), hp, atk, res, 0.3) {
		}

		void OnTurn(BattleContext& ctx) override {
			//灵魂侵蚀
			if (to_infect_) {
				auto heroes = ctx.AliveOf(true);

				for (auto test : heroes) {
					auto temp = dynamic_cast<BaseHero*>(test);
					int actual = temp->Infected(20);
					Attack(Id(), temp->Id(), actual);
					if (!temp->Alive()) Die(temp->Id());
				}
			}
			
		}
	};

	//深渊巨龙
	class AbyssDragon :public BaseEnemy {
	private:
		double times_[3] = { 0.7, 1.5 ,1.0 };
		std::string forms_[3] = { "冰霜","烈焰","岩石" };
		double ownres_[3] = { 0.5,0.0,0.1 };

		int cycturns_ = 0;
		int form_ = 0;

		bool to_attack_ = true;//默认攻击
		bool soul_spawned_ = false;
	public:
		AbyssDragon(std::string id, std::string name, int hp, int atk, int res, double Pyres) :
			BaseEnemy(std::move(id), std::move(name), hp, atk, res, Pyres) {
		}

		void OnTurn(BattleContext& ctx) override {
			//召唤
			if (hp_ <= 0.25 * max_hp_ && !soul_spawned_) {
				Msg("巨龙的身躯裂开，龙灵从中浮现。");
				Heal(max_hp_ - hp_);

				auto it = std::make_shared<DragonSoul>("soul", "龙灵", 90, 28, 0, 0.3);
				ctx.SpawnEnemyUnit(it);

				to_attack_ = false;
				soul_spawned_ = true;


				//精灵祝福，偷懒写在这里
				
				//免疫侵蚀
				//it->to_infect_ = false;//注释掉
			}

			//数据重算
			cycturns_++;
			if (cycturns_ == 4) {//换形态
				cycturns_ = 0;
				form_ = (form_ + 1) % 3;
				
				Msg("巨龙切换为" + forms_ [form_] + "形态。");
				
				//石化
				auto Aunits = ctx.AliveOf(true);

				auto it = std::min_element(Aunits.begin(), Aunits.end(), [](const Unit* a, const Unit* b) {
					return a->Hp() > b->Hp();});
				if (it != Aunits.end()) {
					ctx.Petrify((*it)->Id(),2);
				}
			}

			Pyres_ = ownres_[form_];
			
			//普攻
			if(to_attack_) BaseEnemy::OnTurn(ctx);
		}

		int Power() const override {
			return int(atk_ * times_[form_]);
		}
	};

}  // namespace abyss

#endif  // ENEMY_H_
