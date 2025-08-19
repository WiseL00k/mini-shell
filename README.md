# Mini Shell

一个用 C 语言实现的简易 Shell，目前支持以下功能：
- 运行外部命令（使用 fork/exec）
- 内建命令：cd, exit, history
- 输入输出重定向（<, >, >>）
- 管道（单管道、多管道）
- 后台作业 (&) 和信号处理 (Ctrl+C)
- 上下键显示历史命令(↑, ↓)

## Mini-Shell 功能开发路线

| 阶段 | 已实现 / 新增功能                                            | 学习点 / 系统调用                                            |
| ---- | ------------------------------------------------------------ | ------------------------------------------------------------ |
| 0    | **基础功能（已完成）**：外部命令执行、内建命令 `cd`/`exit`、输入输出重定向 `<`/`>`/`>>`、管道、后台作业 `&` + Ctrl+C 信号处理 | fork, execvp, waitpid, dup2, pipe, signal, WIFEXITED/WIFSIGNALED |
| 1    | 用户体验增强：命令历史、提示符显示、Tab 自动补全             | readline 库、getcwd(), getenv()                              |
| 2    | 内建命令扩展：`pwd`, `export`, `unset`、命令别名、逻辑运算符 `&&`, ` |                                                              |
| 3    | 作业控制增强：`fg`, `bg`、后台作业列表、作业暂停和恢复（Ctrl+Z） | tcsetpgrp(), tcgetpgrp(), setpgid(), kill(), 信号 SIGTSTP/SIGCONT |
| 4    | 高级输入输出与管道：多重管道组合、文件描述符灵活管理、标准错误重定向 `2>`/`&>`、命名管道（FIFO） | dup2(), mkfifo(), STDERR_FILENO, 动态管道数组                |
| 5    | 脚本与环境扩展：执行 shell 脚本、变量替换 `$HOME` 等、子 shell `(cd /tmp; ls)` | 文件解析、字符串解析、子进程环境隔离、fork/execvp、环境变量管理 |

## 依赖

```bash
sudo apt install libreadline-dev
```

## 构建与运行

```bash
cmake ..
cmake --build .
./mini-shell