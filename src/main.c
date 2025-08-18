#define _GNU_SOURCE
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/wait.h>

#define MAX_TOKENS 128
#define MAX_ARGS 128
#define MAX_CMDS 16

// 命令结构体
typedef struct
{
    char *argv[MAX_ARGS]; // 命令及参数
    char *infile;         // 输入重定向文件
    char *outfile;        // 输出重定向文件
    int append;           // 是否以追加模式输出
} Command;

// Ctrl+C handler
void sigint_handler(int sig)
{
    if (sig == SIGINT)
    {
        printf("\nmini-shell> ");
        fflush(stdout);
    }
}

// 简单按空白切分命令行，返回 argv 风格数组（以 NULL 结尾）。
// 注意：本实现不支持引号与转义，后续步骤再增强。
// 解析字符串为命令链（含管道）
static int parse_command(char *line, Command cmds[])
{
    int cmd_count = 0;
    char *saveptr1, *saveptr2;
    char *token, *arg;

    // 按 | 拆分管道
    token = strtok_r(line, "|", &saveptr1);
    while (token && cmd_count < MAX_CMDS)
    {
        Command *cmd = &cmds[cmd_count];
        memset(cmd, 0, sizeof(Command));

        int argc = 0;
        arg = strtok_r(token, " \t\n", &saveptr2);
        while (arg && argc < MAX_ARGS - 1)
        {
            if (strcmp(arg, "<") == 0)
            {
                arg = strtok_r(NULL, " \t\n", &saveptr2);
                cmd->infile = arg;
            }
            else if (strcmp(arg, ">") == 0)
            {
                arg = strtok_r(NULL, " \t\n", &saveptr2);
                cmd->outfile = arg;
                cmd->append = 0;
            }
            else if (strcmp(arg, ">>") == 0)
            {
                arg = strtok_r(NULL, " \t\n", &saveptr2);
                cmd->outfile = arg;
                cmd->append = 1;
            }
            else
            {
                cmd->argv[argc++] = arg;
            }
            arg = strtok_r(NULL, " \t\n", &saveptr2);
        }
        cmd->argv[argc] = NULL;

        cmd_count++;
        token = strtok_r(NULL, "|", &saveptr1);
    }
    return cmd_count;
}

// 执行命令链（含重定向 + 管道）
void execute_commands(Command cmds[], int n)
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

int main(void)
{
    char line[1024];
    Command cmds[MAX_CMDS];

    while (1)
    {
        // 安装信号处理函数
        signal(SIGINT, sigint_handler);
        printf("mini-shell> ");
        if (!fgets(line, sizeof(line), stdin))
            break;
        if (strcmp(line, "exit\n") == 0)
            break;

        int n = parse_command(line, cmds);
        if (n > 0)
        {
            execute_commands(cmds, n);
        }
    }
    return 0;
}
