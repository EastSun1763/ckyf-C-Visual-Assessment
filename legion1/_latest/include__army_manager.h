// 军队管理类：所有单位的增删查改
#ifndef ARMY_MANAGER_H_
#define ARMY_MANAGER_H_

#include <memory>
#include <string>
#include <vector>

#include "unit.h"

namespace abyss {

// 在这里声明你的管理类
	class AliveTable {
	private:
		std::vector<std::shared_ptr<Unit>> units_;
	public:
		void Add(std::shared_ptr<Unit> unit);
		void Remove(const std::string id);
		Unit* Find(const std::string id);
		std::vector<class Unit*> AliveOf(bool hero_side);
	};
}  // namespace abyss

#endif  // ARMY_MANAGER_H_
