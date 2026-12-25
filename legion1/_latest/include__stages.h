// 三关配置的声明
#ifndef STAGES_H_
#define STAGES_H_

#include "army_manager.h"

namespace abyss {

// 在这里声明构造三关的函数
	void Level1(AliveTable& army);
	void Level2(AliveTable& army);
	void Level3(AliveTable& army);
}  // namespace abyss

#endif  // STAGES_H_
