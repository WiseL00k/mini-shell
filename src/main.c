#define _GNU_SOURCE
#include <stdio.h>
#include <string.h>
#include <fcntl.h>
#include <sys/wait.h>
#include "parser.h"
#include "executor.h"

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
            printf("\n[后台作业 %d 已结束]\nmini-shell> ", pid);
            fflush(stdout);
        }
    }
}

int main(void)
{
    char line[1024];
    Command cmds[MAX_CMDS];

    while (1)
    {
        // 安装信号处理函数
        signal(SIGINT, sigint_handler);
        // 安装后台子进程回收器
        signal(SIGCHLD, sigchld_handler);
        printf("mini-shell> ");
        if (!fgets(line, sizeof(line), stdin))
            break;
        if (strcmp(line, "exit\n") == 0)
            break;

        int background;
        int n = parse_command(line, cmds, &background);
        if (n > 0)
        {
            execute_commands(cmds, n, background);
        }
    }
    return 0;
}
