// 三关的敌人配置
//
// 每一关的敌人名单与数值见左侧任务简报的「关卡设计表」。
// 你要自己设计一种数据结构，把三关的配置表达出来。
#include "stages.h"
#include "robot.h"
#include "enemy.h"
#include "report.h"

namespace abyss {

// 在这里定义三关的配置
	void Level1(AliveTable& army) {

		//我方
		auto warrior = std::make_shared<Teammate1>("warrior", "卡尔文", 150, 24, 2);
		auto shield = std::make_shared<Teammate2>("shield", "布莱恩", 180, 11, 4);
		auto cleric = std::make_shared<Teammate3>("cleric", "艾琳", 130, 4, 0);

		army.Add(warrior);
		army.Add(shield);
		army.Add(cleric);

		warrior->Announce();
		shield->Announce();
		cleric->Announce();

		//敌方
		auto gob1 = std::make_shared<Goblin>("gob1", "哥布林", 55, 16, 0, 0.0);
		gob1->Announce();

		auto gob2 = std::make_shared<Goblin>("gob2", "哥布林", 55, 16, 0, 0.0);
		gob2->Announce();

		auto a1 = std::make_shared<SkelArcher>("a1", "骷髅弓箭手", 40, 12, 0, 0.0);
		a1->Announce();

		auto a2 = std::make_shared<SkelArcher>("a2", "骷髅弓箭手", 40, 12, 0, 0.0);
		a2->Announce();

		auto a3 = std::make_shared<SkelArcher>("a3", "骷髅弓箭手", 40, 12, 0, 0.0);
		a3->Announce();

		army.Add(gob1);
		army.Add(gob2);
		army.Add(a1);
		army.Add(a2);
		army.Add(a3);	

		//旁白
		Msg("腐化前哨，敌影逼近。");
	}

	void Level2(AliveTable& army) {
		//我方
		auto warrior = std::make_shared<Teammate1>("warrior", "卡尔文", 150, 24, 2);
		auto shield = std::make_shared<Teammate2>("shield", "布莱恩", 180, 11, 4);
		auto cleric = std::make_shared<Teammate3>("cleric", "艾琳", 130, 4, 0);

		warrior->Announce();
		shield->Announce();
		cleric->Announce();

		army.Add(warrior);
		army.Add(shield);
		army.Add(cleric);

		//敌方
		auto mage = std::make_shared<AbyssMage>("mage", "深渊法师", 130, 15, 0, 0.0);
		mage->Announce();

		auto sg1 = std::make_shared<SkelWarden>("sg1", "骨甲卫士", 75, 18, 0, 0.3);
		sg1->Announce();

		auto sg2 = std::make_shared<SkelWarden>("sg2", "骨甲卫士", 75, 18, 0, 0.3);
		sg2->Announce();

		army.Add(mage);
		army.Add(sg1);
		army.Add(sg2);

		//旁白
		Msg("深渊法师在裂缝里念咒。");
	}

	void Level3(AliveTable& army) {
		//我方
		auto warrior = std::make_shared<Teammate1>("warrior", "卡尔文", 150, 24, 2);
		auto shield = std::make_shared<Teammate2>("shield", "布莱恩", 180, 11, 4);
		auto cleric = std::make_shared<Teammate3>("cleric", "艾琳", 130, 4, 0);

		warrior->Announce();
		shield->Announce();
		cleric->Announce();

		army.Add(warrior);
		army.Add(shield);
		army.Add(cleric);

		//敌方
		auto dragon = std::make_shared<AbyssDragon>("dragon", "深渊巨龙", 360, 32, 0, 0.5);
		dragon->Announce();

		army.Add(dragon);

		Msg("巨龙盘踞在深处。");
	}
}  // namespace abyss
