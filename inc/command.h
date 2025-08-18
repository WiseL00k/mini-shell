#ifndef __COMMAND_H__
#define __COMMAND_H__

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

#endif // __COMMAND_H__