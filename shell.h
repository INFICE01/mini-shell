#ifndef SHELL_H
#define SHELL_H

#define MAX_INPUT 1024
#define MAX_ARGS 64

void parse_input(char *input, char **args);
void execute_command(char **args);
int handle_builtin(char **args);

#endif
