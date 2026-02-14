#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include "shell.h"

int main() {
    char input[MAX_INPUT];
    char *args[MAX_ARGS];

    while (1) {
        printf("mini-shell> ");
        fgets(input, MAX_INPUT, stdin);

        // Remove newline
        input[strcspn(input, "\n")] = 0;

        if (strlen(input) == 0)
            continue;

        parse_input(input, args);

        if (!handle_builtin(args)) {
            execute_command(args);
        }
    }

    return 0;
}
