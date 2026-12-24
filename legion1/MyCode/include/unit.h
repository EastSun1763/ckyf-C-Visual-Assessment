// ============================================================
//  单位基类与战场接口（只读，不可修改）
//
//  这里只提供「判题机需要的固定契约」：
//    · 事件输出格式（SPAWN / ATTACK / DIE / HEAL）
//    · 阵营判定 IsHero()
//    · 三个可 override 的虚函数：Power / OnTurn / TakeDamage
//
//  护甲、抗性、形态切换、召唤、石化等具体机制，
//  全部由你在派生类里自己实现。
// ============================================================
#ifndef UNIT_H_
#define UNIT_H_

#include <algorithm>
#include <iostream>
#include <memory>
#include <string>
#include <utility>
#include <vector>

namespace abyss {

// 战场接口：你在 battle.cpp 里实现它，供单位在 OnTurn 中调用
class BattleContext {
 public:
  virtual ~BattleContext() = default;

  // 在敌方阵营加入一个单位（会立即输出 SPAWN）
  virtual void SpawnEnemy(const std::string& id, const std::string& name,
                          int hp, int atk) = 0;

  // 加入一个你已经构造好的敌方单位（用于需要特殊行为的召唤物）
  virtual void SpawnEnemyUnit(std::shared_ptr<class Unit> unit) = 0;

  // 取某阵营里所有还活着的单位（不含自己也算，由调用方过滤）
  virtual std::vector<class Unit*> AliveOf(bool hero_side) = 0;

  // 让某个单位石化若干回合（石化期间不能行动，但仍会被攻击）
  virtual void Petrify(const std::string& unit_id, int turns) = 0;
};

class Unit {
 public:
  Unit(std::string id, std::string name, int hp, int atk)
      : id_(std::move(id)),
        name_(std::move(name)),
        hp_(hp),
        max_hp_(hp),
        atk_(atk) {
    std::cout << "CTOR " << id_ << '\n';
  }
  virtual ~Unit() { std::cout << "DESTROY " << id_ << '\n'; }

  // ---- 必须实现 ----
  virtual bool IsHero() const = 0;

  // ---- 判题会检查你是否 override 了这两个虚函数 ----
  virtual int Power() const { return atk_; }
  virtual void OnTurn(BattleContext& ctx) { (void)ctx; }

  // ---- 事件协议需要（格式固定，不要改）----
  const std::string& Id() const { return id_; }
  const std::string& Name() const { return name_; }
  int Hp() const { return hp_; }
  int Atk() const { return atk_; }
  int MaxHp() const { return max_hp_; }
  bool Alive() const { return hp_ > 0; }

  void Announce() const {
    std::cout << "SPAWN " << id_ << ' ' << name_ << ' ' << hp_ << ' ' << atk_
              << '\n';
  }

  // 造成伤害。基类只做「不超过剩余血量」的截断；
  // 护甲、抗性请在你的派生类里 override 本函数。
  virtual int TakeDamage(int damage) {
    const int actual = std::min(damage, hp_);
    hp_ -= actual;
    return actual;
  }

  // 治疗。会输出 HEAL 事件。
  void Heal(int amount) {
    const int before = hp_;
    hp_ = std::min(max_hp_, hp_ + amount);
    std::cout << "HEAL " << id_ << ' ' << (hp_ - before) << '\n';
  }

 protected:
  std::string id_;
  std::string name_;
  int hp_;
  int max_hp_;
  int atk_;
};

}  // namespace abyss

#endif  // UNIT_H_
