# AGENTS.md — cmscript

## 项目

一个 C++23 CMake 脚本执行器（相当于 `cmake -P`）。使用 C++23 模块（`import std`），构建工具为 **mcpp**。

## 构建与运行

```bash
mcpp build              # Release 构建
mcpp run                # 构建并运行
mcpp run -- args        # 构建并运行（带命令行参数）
mcpp test               # 构建并运行测试
mcpp clean && mcpp build  # 完整清理后重新构建
mcpp toolchain list     # 检查/排障工具链
```

mcpp 的使用参考技能 `./.agents/skills/mcpp-usage`

## 代码风格

基于 Google 风格，通过 `.clang-format` 覆盖以下规则：
- 4 空格缩进，120 列宽限制
- 左对齐指针（`Type* ptr`）和引用（`Type& ref`）
- 不排序 include — **禁止**添加 `#include` 排序注释
- 函数大括号另起一行；控制流大括号同行

## 目前状态

该项目为练习项目，智能体不能直接生成代码，只能辅助分析问题、回答疑问、生成测试
