#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/wait.h>
#include "executor.h"

// 执行命令链（含重定向 + 管道）
void execute_commands(Command cmds[], int n, int background)
{
    int pipefd[2 * (n - 1)];
    pid_t pids[MAX_CMDS];

    // 建立所需的所有管道
    for (int i = 0; i < n - 1; i++)
    {
        if (pipe(pipefd + i * 2) < 0)
        {
            perror("pipe");
            exit(1);
        }
    }

    // 遍历每个命令并 fork
    for (int i = 0; i < n; i++)
    {
        pid_t pid = fork();
        if (pid < 0)
        {
            perror("fork");
            exit(1);
        }
        if (pid == 0)
        { // 子进程
            // 子进程恢复默认SIGINT处理
            signal(SIGINT, SIG_DFL);

            // 输入重定向
            if (cmds[i].infile)
            {
                int fd = open(cmds[i].infile, O_RDONLY);
                if (fd < 0)
                {
                    perror("open infile");
                    exit(1);
                }
                dup2(fd, STDIN_FILENO);
                close(fd);
            }
            // 输出重定向
            if (cmds[i].outfile)
            {
                int fd;
                if (cmds[i].append)
                    fd = open(cmds[i].outfile, O_WRONLY | O_CREAT | O_APPEND, 0644);
                else
                    fd = open(cmds[i].outfile, O_WRONLY | O_CREAT | O_TRUNC, 0644);
                if (fd < 0)
                {
                    perror("open outfile");
                    exit(1);
                }
                dup2(fd, STDOUT_FILENO);
                close(fd);
            }

            // 管道输入
            if (i > 0)
            {
                dup2(pipefd[(i - 1) * 2], STDIN_FILENO);
            }
            // 管道输出
            if (i < n - 1)
            {
                dup2(pipefd[i * 2 + 1], STDOUT_FILENO);
            }

            // 关闭所有 pipe fd
            for (int j = 0; j < 2 * (n - 1); j++)
                close(pipefd[j]);

            execvp(cmds[i].argv[0], cmds[i].argv);
            perror("execvp");
            exit(1);
        }
        else
        {
            signal(SIGINT, SIG_IGN); // 父进程临时忽略 SIGINT
            pids[i] = pid;
        }
    }

    // 父进程关闭所有 pipe
    for (int i = 0; i < 2 * (n - 1); i++)
        close(pipefd[i]);

    if (!background)
    {
        // 等待所有子进程
        for (int i = 0; i < n; i++)
        {
            int status;
            waitpid(pids[i], &status, 0);
            // 正常退出
            if (WIFEXITED(status))
            {
            }
            // 被信号终止
            else if (WIFSIGNALED(status))
            {
                printf("\n");
            }
        }
    }
    else
    {
        // 后台作业
        printf("[后台作业 PID %d]\n", pids[0]);
    }
}