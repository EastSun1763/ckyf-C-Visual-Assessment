深渊军团考核代码

记录源码与开发过程

## 简介

- 作者：EastSum1763
- 仓库：ckyf-C-Visual-Assessment
- 开发工具：Visual Studio Code 2026
- 开始日期：2026/12/24

## 目录结构

```text
code/
├── README.md
├── stage1/           
├── stage2/            
├── stage3/           
├── stage4/            
└── legion1/            <深渊军团关卡存档>
	├── _latest		   <最近存档，也是判题机直接加载的文件夹>
	└── MyCode/          <本地维护的源码工程>
```

## 开发环境

- 操作系统：Windows
- 编辑器：Visual Studio Code
- 编程语言：C++17
- 构建工具：CMake 3.20

## 学习记录与踩坑

- 采用VSCode2026维护树形工程结构，但发现判题机存档与加载机制与之相悖，且_latest/是直接覆盖保存，故加入MyCode/用于代码树维护。

## 更新记录

- 2026.12.23 23:35 --配置基本开发环境，准备开始代码进程.
- 2026.12.24 0:08  --完成CMakeLists.txt编译
