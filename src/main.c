#define _GNU_SOURCE
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/wait.h>

#define MAX_TOKENS 128

// 简单按空白切分命令行，返回 argv 风格数组（以 NULL 结尾）。
// 注意：本实现不支持引号与转义，后续步骤再增强。
static int parse_line(char *line, char *argv[], int max_tokens)
{
    int argc = 0;
    char *saveptr = NULL;
    for (char *tok = strtok_r(line, " \t\r\n", &saveptr);
         tok != NULL && argc < max_tokens - 1;
         tok = strtok_r(NULL, " \t\r\n", &saveptr))
    {
        argv[argc++] = tok;
    }
    argv[argc] = NULL;
    return argc;
}

int handle_redirection(char **argv)
{
    int i = 0;
    while (argv[i] != NULL)
    {
        if (strcmp(argv[i], "<") == 0)
        { // 输入重定向
            if (argv[i + 1] == NULL)
            {
                fprintf(stderr, "syntax error: expected file after '<'\n");
                return -1;
            }
            int fd = open(argv[i + 1], O_RDONLY);
            if (fd < 0)
            {
                perror("open input file");
                return -1;
            }
            dup2(fd, STDIN_FILENO);
            close(fd);

            // 删除 `<` 和 文件名
            while (argv[i + 2] != NULL)
            {
                argv[i] = argv[i + 2];
                i++;
            }
            argv[i] = NULL;
            continue;
        }
        else if (strcmp(argv[i], ">") == 0)
        { // 输出重定向（覆盖）
            if (argv[i + 1] == NULL)
            {
                fprintf(stderr, "syntax error: expected file after '>'\n");
                return -1;
            }
            int fd = open(argv[i + 1], O_WRONLY | O_CREAT | O_TRUNC, 0644);
            if (fd < 0)
            {
                perror("open output file");
                return -1;
            }
            dup2(fd, STDOUT_FILENO);
            close(fd);

            while (argv[i + 2] != NULL)
            {
                argv[i] = argv[i + 2];
                i++;
            }
            argv[i] = NULL;
            continue;
        }
        else if (strcmp(argv[i], ">>") == 0)
        { // 输出重定向（追加）
            if (argv[i + 1] == NULL)
            {
                fprintf(stderr, "syntax error: expected file after '>>'\n");
                return -1;
            }
            int fd = open(argv[i + 1], O_WRONLY | O_CREAT | O_APPEND, 0644);
            if (fd < 0)
            {
                perror("open output file");
                return -1;
            }
            dup2(fd, STDOUT_FILENO);
            close(fd);

            while (argv[i + 2] != NULL)
            {
                argv[i] = argv[i + 2];
                i++;
            }
            argv[i] = NULL;
            continue;
        }
        i++;
    }
    return 0;
}

void run_command(char *argv[])
{
    pid_t pid = fork();
    if (pid < 0)
    {
        perror("fork failed");
        return;
    }
    // 子进程
    if (pid == 0)
    {
        // 处理重定向
        if (handle_redirection(argv) == 0)
        {
            // 子进程执行命令
            if (execvp(argv[0], argv) == -1)
            {
                perror("exec failed");
                exit(EXIT_FAILURE);
            }
        }
        exit(1); // 子进程退出
    }
    else
    {
        // 父进程等待子进程
        int status;
        waitpid(pid, &status, 0);
    }
}

int main(void)
{
    char *line = NULL; // getline 会分配/扩容
    size_t cap = 0;    // 缓冲区容量（由 getline 管理）

    while (1)
    {
        // 打印提示符
        printf("mini-shell> ");
        fflush(stdout);

        // 读取一行；Ctrl+D(EOF) 返回 -1
        ssize_t nread = getline(&line, &cap, stdin);
        if (nread < 0)
        {
            // EOF 或错误：直接退出
            putchar('\n');
            break;
        }

        // 解析参数
        char *argv[MAX_TOKENS];
        int argc = parse_line(line, argv, MAX_TOKENS);
        if (argc == 0)
        {
            continue; // 空行
        }

        // 内建：exit（简化处理）
        if (strcmp(argv[0], "exit") == 0)
        {
            break;
        }

        // 创建子进程执行外部命令
        run_command(argv);
    }
}
