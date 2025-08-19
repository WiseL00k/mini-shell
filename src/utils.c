#include <ctype.h>
#include "utils.h"

// 判断字符串是否全为空白字符（空格、制表符等）
int is_blank(const char *str)
{
    while (*str)
    {
        if (!isspace((unsigned char)*str))
        {
            return 0; // 找到非空白字符
        }
        str++;
    }
    return 1; // 全是空白
}
