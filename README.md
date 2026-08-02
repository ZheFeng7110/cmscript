# cmscript

CMake 脚本执行器（相当于 `cmake -P`），使用 C++23 实现。

仅作为编译原理的练习项目（参考教程 [Crafting Interpreters](https://www.craftinginterpreters.com/)），不建议直接用于生产环境。

目前实现的功能：
- [x] Scanner
- [ ] Parser
- [ ] ...

## 构建

使用 [mcpp](https://github.com/mcpp-community/mcpp) 构建工具：

```bash
mcpp build              # Release 构建
mcpp run                # 构建并运行
mcpp test               # 构建并运行测试
```

## 许可证

[MIT](./LICENSE)
