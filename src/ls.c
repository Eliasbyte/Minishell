/*
** EPITECH PROJECT, 2024
** secured
** File description:
** secured
*/

#include "../include/my.h"
#include <stdlib.h>

int fork_exec(char *path, char **args, char **env)
{
    pid_t pid;
    int status;

    pid = fork();
    if (pid == -1)
        return 84;
    if (pid == 0) {
        execve(path, args, env);
        perror(path);
        exit(84);
    }
    waitpid(pid, &status, 0);
    if (WIFSIGNALED(status)) {
        write(2, "Segmentation fault", 18);
        if (WCOREDUMP(status))
            write(2, " (core dumped)", 14);
        write(2, "\n", 1);
        return 84;
    }
    return WEXITSTATUS(status);
}
