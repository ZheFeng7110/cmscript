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

mcpp 自动从 `src/` 推断构建目标 — `mcpp.toml` 中无需显式配置 `[targets]`。

## 代码风格

基于 Google 风格，通过 `.clang-format` 覆盖以下规则：
- 4 空格缩进，120 列宽限制
- 左对齐指针（`Type* ptr`）和引用（`Type& ref`）
- 不排序 include — **禁止**添加 `#include` 排序注释
- 函数大括号另起一行；控制流大括号同行

## 架构

- `src/main.cpp` — 唯一入口（bin 目标）
- `tests/` — 测试目录（使用 mcpp `[[test]]` 编译单元，或在 `[targets.<name>]` 中设置 `kind = "test"`）
