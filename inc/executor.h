#ifndef __EXECUTOR_H__
#define __EXECUTOR_H__

#include "command.h"

// 执行命令链（含重定向 + 管道）
void execute_commands(Command cmds[], int n, int background);

#endif // __EXECUTOR_H__