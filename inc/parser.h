#ifndef __PARSER_H__
#define __PARSER_H__

#include "command.h"

int parse_command(char *line, Command cmds[], int *background);

#endif // __PARSER_H__