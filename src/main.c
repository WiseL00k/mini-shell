#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <sys/wait.h>
#include <unistd.h>
#include <ctype.h>
#include "parser.h"
#include "executor.h"
#include "utils.h"
#include "history.h"
#include <readline/readline.h>

// Ctrl+C handler
void sigint_handler(int sig)
{
    if (sig == SIGINT)
    {
        printf("\nmini-shell> ");
        fflush(stdout);
    }
}

void sigchld_handler(int sig)
{
    int status;
    pid_t pid;
    if (sig == SIGCHLD)
    {
        // 回收所有已结束的子进程
        while ((pid = waitpid(-1, &status, WNOHANG)) > 0)
        {
            fflush(stdout);
        }
    }
}

int main(void)
{
    Command cmds[MAX_CMDS];

    while (1)
    {
        // 安装信号处理函数
        signal(SIGINT, sigint_handler);
        // 安装后台子进程回收器
        signal(SIGCHLD, sigchld_handler);

        char *line = readline("mini-shell> ");
        if (is_blank(line)) // 如果是空行
            continue;       // 跳过
        // 加入历史
        if (line && *line)
        {                      // 非空输入
            add_history(line); // 保存到历史
        }
        if (strcmp(line, "exit") == 0)
            break;
        else if (strcmp(line, "history") == 0)
        {
            show_history();
        }
        else
        {
            int background;
            int n = parse_command(line, cmds, &background);
            if (n > 0)
            {
                execute_commands(cmds, n, background);
            }
        }
        free(line); // 释放 readline 分配的内存
    }

    // 清空历史命令
    clear_history();
    return 0;
}
