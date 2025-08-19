#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "history.h"
#include "utils.h"
#include <readline/history.h>

// 打印历史命令
void show_history()
{
    HIST_ENTRY **hist = history_list();
    if (hist)
    {
        for (int i = 0; hist[i]; i++)
        {
            printf("%d: %s\n", i + 1, hist[i]->line);
        }
    }
}
