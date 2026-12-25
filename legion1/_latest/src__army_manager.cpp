#include "army_manager.h"

namespace abyss {

// 在这里实现管理类
	void AliveTable::Add(std::shared_ptr<Unit> unit) { units_.push_back(unit); }
	void AliveTable::Remove(const std::string id) {
		for (auto it = units_.begin();it != units_.end();) {
			if ((*it)->Id() == id) {
				it = units_.erase(it);
			}
			else {
				++it;
			}
		}
	}
	Unit* AliveTable::Find(const std::string id) {
		auto it = std::find_if(units_.begin(), units_.end(), [id](const std::shared_ptr<Unit>& a) {
			return a->Id() == id;});
		if (it == units_.end()) return nullptr;
		else return it->get();
	}
	std::vector<class Unit*> AliveTable::AliveOf(bool hero_side) {
		std::vector<class Unit*> unit_;
		for (auto test : units_) {
			if ((test->IsHero() == hero_side) && test->Alive()) {
				unit_.push_back(test.get());
			}
		}
		return unit_;
	}
}  // namespace abyss
