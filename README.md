# Mini Shell

一个用 C 语言实现的简易 Shell，支持以下功能：
- 运行外部命令（使用 fork/exec）
- 内建命令：cd, exit
- 输入输出重定向（<, >, >>）
- 管道（单管道、多管道）
- 后台作业 (&) 和信号处理 (Ctrl+C)

## 构建与运行
```bash
cmake ..
cmake --build .
./mini-shell