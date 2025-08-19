#ifndef __HISTORY_H__
#define __HISTORY_H__

#include <readline/history.h>

#define MAX_HISTORY 100 // 最大历史条数

// 打印历史命令
extern void show_history();

#endif