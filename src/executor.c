#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/wait.h>
#include "shell.h"

void execute_command(char **args) {

    int i;
    int redirect_out = -1;
    int redirect_in = -1;
    int pipe_index = -1;
    int background = 0;

  
    for (i = 0; args[i] != NULL; i++) {
        if (strcmp(args[i], ">") == 0)
            redirect_out = i;
        else if (strcmp(args[i], "<") == 0)
            redirect_in = i;
        else if (strcmp(args[i], "|") == 0)
            pipe_index = i;
        else if (strcmp(args[i], "&") == 0) {
            background = 1;
            args[i] = NULL;
        }
    }

   
    if (pipe_index != -1) {

        args[pipe_index] = NULL;
        char **cmd1 = args;
        char **cmd2 = &args[pipe_index + 1];

        int fd[2];
        pipe(fd);

        pid_t pid1 = fork();

        if (pid1 == 0) {
            dup2(fd[1], STDOUT_FILENO);
            close(fd[0]);
            close(fd[1]);
            execvp(cmd1[0], cmd1);
            perror("Command failed");
            exit(EXIT_FAILURE);
        }

        pid_t pid2 = fork();

        if (pid2 == 0) {
            dup2(fd[0], STDIN_FILENO);
            close(fd[1]);
            close(fd[0]);
            execvp(cmd2[0], cmd2);
            perror("Command failed");
            exit(EXIT_FAILURE);
        }

        close(fd[0]);
        close(fd[1]);

        wait(NULL);
        wait(NULL);
        return;
    }

  
    pid_t pid = fork();

    if (pid == 0) {


        if (redirect_out != -1) {
            args[redirect_out] = NULL;
            char *filename = args[redirect_out + 1];

            int fd = open(filename, O_CREAT | O_WRONLY | O_TRUNC, 0644);
            if (fd < 0) {
                perror("File open failed");
                exit(EXIT_FAILURE);
            }

            dup2(fd, STDOUT_FILENO);
            close(fd);
        }

        
        if (redirect_in != -1) {
            args[redirect_in] = NULL;
            char *filename = args[redirect_in + 1];

            int fd = open(filename, O_RDONLY);
            if (fd < 0) {
                perror("File open failed");
                exit(EXIT_FAILURE);
            }

            dup2(fd, STDIN_FILENO);
            close(fd);
        }

        execvp(args[0], args);
        perror("Command failed");
        exit(EXIT_FAILURE);
    }
    else {
        if (!background) {
            wait(NULL);
        } else {
            printf("Process running in background (PID: %d)\n", pid);
        }
    }
}
