#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "parser.h"

// 简单按空白切分命令行，返回 argv 风格数组（以 NULL 结尾）。
// 注意：本实现不支持引号与转义，后续步骤再增强。
// 解析字符串为命令链（含管道）
int parse_command(char *line, Command cmds[], int *background)
{
    int cmd_count = 0;
    char *saveptr1, *saveptr2;
    char *token, *arg;

    *background = 0;
    // 检查是否以 & 结尾
    char *amp = strrchr(line, '&');
    if (amp && *(amp + 1) == '\0')
    {
        *background = 1;
        *amp = '\0'; // 删除 &
    }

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