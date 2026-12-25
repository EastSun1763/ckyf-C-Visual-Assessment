# 深渊军团 · C++ 视觉考核

> 记录源码与开发过程

## 简介

本仓库记录 C++ 视觉考核中「深渊军团」扩展包的开发过程。主工程位于 `legion1/MyCode`，使用 C++17 与 CMake 组织为多文件工程，完成三关连战：腐化前哨、深渊召唤、深渊巨龙。

- 作者：EastSun1763
- 仓库：[ckyf-C-Visual-Assessment](https://github.com/EastSun1763/ckyf-C-Visual-Assessment)
- 开发工具：Visual Studio Code 2026
- 开始日期：2026-12-23
- 当前进度：已完成基础开发环境、CMake 工程配置、我方与敌方基础单位类、存活管理类、第一关初始阵容配置与第一关战斗循环初版；第 2、3 关及后续技能待实现。

## 目录结构

```text
code/
├── README.md
├── .gitignore
├── tools/
│   ├── sync_latest.py      把 MyCode 同步为 _latest 的扁平结构
│   └── sync_latest.cmd     Windows 双击/终端入口
├── stage1/ … stage6/       判题机生成的历史存档（本地保留，不纳入 Git）
└── legion1/
    ├── _latest/            判题机“加载”所读取的扁平文件（由同步工具刷新）
    └── MyCode/             在 VS Code 中维护的标准工程源码树
        ├── CMakeLists.txt
        ├── include/
        │   ├── unit.h         只读：单位基类与战场接口
        │   ├── report.h       只读：事件输出函数
        │   ├── battle.h       只读：RunAllStages 声明
        │   ├── robot.h        我方单位类
        │   ├── enemy.h        敌方单位类
        │   ├── army_manager.h 存活单位管理类
        │   └── stages.h       三关配置函数声明
        └── src/
            ├── main.cpp       只读：程序入口
            ├── robot.cpp      我方单位实现
            ├── enemy.cpp      敌方单位实现
            ├── army_manager.cpp
            ├── stages.cpp     关卡阵容配置
            └── battle.cpp     战场上下文与战斗主循环
```

### MyCode 与 `_latest` 的对应关系

`MyCode` 保持标准 `include/`、`src/` 结构，供 VS Code 与 CMake 使用；判题机的「加载」只认 `legion1/_latest/` 下的扁平文件名。同步工具会把 10 个可编辑文件按判题机的命名规则复制过去：

| MyCode 中的相对路径 | `_latest` 中的文件名 |
| --- | --- |
| `CMakeLists.txt` | `CMakeLists.txt` |
| `include/robot.h` | `include__robot.h` |
| `src/robot.cpp` | `src__robot.cpp` |
| `include/enemy.h` | `include__enemy.h` |
| `src/enemy.cpp` | `src__enemy.cpp` |
| `include/army_manager.h` | `include__army_manager.h` |
| `src/army_manager.cpp` | `src__army_manager.cpp` |
| `src/battle.cpp` | `src__battle.cpp` |
| `include/stages.h` | `include__stages.h` |
| `src/stages.cpp` | `src__stages.cpp` |

只读的 `include/unit.h`、`include/report.h`、`include/battle.h`、`src/main.cpp` 以及构建产物、`reference_events.txt`、`Tasklist/` 不会同步。

## 开发环境

- 操作系统：Windows
- 编辑器：Visual Studio Code 2026
- 编程语言：C++17
- 构建工具：CMake 3.20+（Ninja + MSVC，x64 Debug）
- 构建目标：静态库 `legion_core`、可执行文件 `legion`

## 构建与运行

1. 在 VS Code 中用 CMake 打开 `legion1/MyCode` 下的 `CMakeLists.txt`，选择 x64 Debug 配置并构建目标 `legion`。
2. `legion_core` 包含除 `main.cpp` 外的全部 `.cpp`，并通过 `target_include_directories` 公开 `include/`；`legion` 由 `main.cpp` 链接 `legion_core` 生成。
3. 本地构建输出位于 `legion1/MyCode/out/build/x64-debug/`（由 IDE 生成，已被 `.gitignore` 忽略）。
4. 判题时在「地牢判题机」的 legion1 编辑器中同步 `MyCode` 的可编辑文件并运行。判题机的「保存」会在 `legion1/<时间戳>/` 追加扁平化快照，同时刷新 `_latest`；「加载」只读取 `_latest`。

### 同步到判题机（`_latest`）

改完 `MyCode` 后，在仓库根目录运行任一种：

```powershell
python tools\sync_latest.py
```

或双击 `tools\sync_latest.cmd`。脚本会把 `MyCode` 的 10 个可编辑文件按上表扁平化并覆盖写入 `legion1\_latest\`，然后回到判题机点「加载」再运行即可；不用手动逐个改文件名。`_latest` 是生成物，不要把它当源码树修改。

（判题机的「保存」也会刷新 `_latest`，但只写入当时编辑器里的内容并另建时间戳目录；以 `MyCode` 为准时，改完记得重新跑一次同步脚本。）

## 学习记录与踩坑

- 判题机的存档并不等于工程源码树：每次保存新建时间戳目录、把路径压成 `include__robot.h` 这样的扁平文件名，并且只保存可编辑文件；`_latest` 则是每次保存覆盖写入的最近副本，也是「加载」按钮唯一的读取来源。因此改用 `MyCode` 维护标准 `include/`、`src/` 源码树，判题机的存档只当备份。
- 判题机的四个只读文件（`unit.h`、`report.h`、`battle.h`、`main.cpp`）在界面里无法编辑或复制；点运行后它的临时构建目录里会出现原始副本，可从中原样拷入 `MyCode`，只读文件始终保持原样。
- 判题机用浏览器窗口承载界面，并以网页心跳判断窗口是否关闭；窗口最小化或被长时间遮挡导致心跳中断时，启动器会自行退出。因此以 VS Code 作为主开发环境，改动及时同步到判题机运行并保存。
- CMake 多文件工程：除 `main.cpp` 外的 `.cpp` 编成静态库 `legion_core`，公共头文件目录 `include/` 通过 `PUBLIC` 传递给可执行目标 `legion`；`.vs/`、`out/`、`build/` 不入库。
- 多态与继承：`Unit` 提供 `Power()`、`OnTurn(BattleContext& ctx)`、`TakeDamage(int)` 三个可重写虚函数；我方以 `BaseHero`、敌方以 `BaseEnemy` 抽取公共逻辑（护甲按点数减免、物理抗性按百分比减免），特殊规则再在派生类中重写。战斗循环通过虚函数调用，不需要知道具体类型。
- 单位由 `AliveTable` 以 `std::shared_ptr<Unit>` 持有，`AliveOf(hero_side)` 按加入顺序返回存活的 `Unit*`；`OnTurn` 里的 `ctx.AliveOf(...)` 实际调用的是 `battle.cpp` 中具体 `BattleField` 的实现。
- 判题机的「加载」只认 `legion1/_latest/` 的扁平文件，而 VS Code/CMake 需要标准的 `include/`、`src/` 结构。与其二选一，不如保留 `MyCode` 为唯一源码树，用 `tools/sync_latest.py` 把 10 个可编辑文件按扁平命名同步到 `_latest`；只读文件和 `main.cpp` 不参与同步，也不必手动逐个改名。

## 更新记录

- 2026-12-23 23:35 — 配置基本开发环境，准备开始代码开发。
- 2026-12-24 00:08 — 完成 `CMakeLists.txt` 的编译配置（C++17、`legion_core`、`legion`、`include/`）。
- 2026-12-24 13:45 — 完成我方基础单位类 `robot.h`。
- 2026-12-24 14:22 — 完成基础敌方单位类型 `enemy.h`。
- 2026-12-24 20:18 — 完成存活管理类 `AliveTable` 的增删查与存活筛选。
- 2026-12-24 21:30 — 完成第一关初始阵容配置，补全单位类与单位管理实现。
- 2026-12-24 21:35 — 完善 README，整理项目文档。
- 2026-12-25 10:54 — 写入第一关战斗循环初版。
- 2026-12-25 11:04 — 新增 `tools/sync_latest.py` / `sync_latest.cmd`，自动把 `MyCode` 同步为 `_latest` 的扁平结构，并刷新 `_latest`；README 补充对照表与同步说明。
- 2026-12-25 14:46 — 依照第一关流程完成第二关，验证均通过，进入第三关编译.
- 2026-12-25 16:41 — 完成龙灵前阶段编译。
- 2026-12-25 17:42 — 完成初编译，发现奇怪bug，100+100+110=310/340。少掉30分。
- 2026-12-25 19:12 — 修改掉冻结判定=0为＞0，修改治疗筛选，去掉艾琳本身，还是一样。最后去掉免疫祝福，才得以拿满，实际与题目不符，算一个瑕疵？
