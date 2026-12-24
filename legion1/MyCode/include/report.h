// ============================================================
//  事件输出（只读）
//
//  三种事件的格式在这里固定下来，直接用这三个函数就不会写错格式。
// ============================================================
#ifndef REPORT_H_
#define REPORT_H_

#include <iostream>
#include <string>

namespace abyss {

// 旁白。内容可以自由发挥。
inline void Msg(const std::string& text) {
  std::cout << "MSG " << text << '\n';
}

// 单位阵亡。
inline void Die(const std::string& id) {
  std::cout << "DIE " << id << '\n';
}

// 一次攻击。dmg 必须是**实际扣掉的血量**。
inline void Attack(const std::string& attacker_id, const std::string& target_id,
                   int dmg) {
  std::cout << "ATTACK " << attacker_id << ' ' << target_id << ' ' << dmg
            << '\n';
}

// 分段标记：三关之间用它分隔。
inline void StageMark(int index, const std::string& name) {
  std::cout << "STAGE " << index << ' ' << name << '\n';
}

}  // namespace abyss

#endif  // REPORT_H_
