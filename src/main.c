#define _GNU_SOURCE
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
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
        pid_t pid = fork();
        if (pid < 0)
        {
            perror("fork");
            continue;
        }
        if (pid == 0)
        {
            // 子进程：用 execvp 替换镜像
            execvp(argv[0], argv);
            // 如果返回，说明出错
            perror("execvp");
            _exit(127); // 按约定 127 表示命令未找到
        }
        else
        {
            // 父进程：等待子进程结束
            int status = 0;
            if (waitpid(pid, &status, 0) < 0)
            {
                perror("waitpid");
            }
        }
    }
}
