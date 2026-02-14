#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include "shell.h"

int handle_builtin(char **args) {
    if (args[0] == NULL)
        return 1;

    if (strcmp(args[0], "exit") == 0) {
        exit(0);
    }

    if (strcmp(args[0], "cd") == 0) {
        if (args[1] != NULL) {
            chdir(args[1]);
        } else {
            printf("cd: missing argument\n");
        }
        return 1;
    }

    return 0;
}
