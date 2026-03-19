/*
** EPITECH PROJECT, 2026
** amzed
** File description:
** pipe
*/

#include "../include/my.h"

static void first_run(int fd, char **args)
{
    dup2(fd, STDOUT_FILENO);
    close(fd);
    execve(args[0], args, NULL);
    perror(args[0]);
    exit(84);
}

static void sec_run(int fd, char **args)
{
    dup2(fd, STDIN_FILENO);
    close(fd);
    execve(args[0], args, NULL);
    perror(args[0]);
    exit(84);
}

int fork_first(int *pipefd, char **s1)
{
    pid_t pid1 = fork();

    if (pid1 == -1)
        return -1;
    if (pid1 == 0) {
        close(pipefd[0]);
        first_run(pipefd[1], s1);
    }
    return pid1;
}

int fork_second(int *pipefd, char **s2)
{
    pid_t pid2 = fork();

    if (pid2 == -1)
        return -1;
    if (pid2 == 0) {
        close(pipefd[1]);
        sec_run(pipefd[0], s2);
    }
    return pid2;
}

int my_pipe(char **s1, char **s2)
{
    int pipefd[2];
    pid_t pid1;
    pid_t pid2;

    if (!s1 || !s2 || pipe(pipefd) == -1)
        return 84;
    pid1 = fork_first(pipefd, s1);
    if (pid1 == -1)
        return 84;
    pid2 = fork_second(pipefd, s2);
    if (pid2 == -1) {
        waitpid(pid1, NULL, 0);
        return 84;
    }
    close(pipefd[0]);
    close(pipefd[1]);
    return wait_and_free(pid1, pid2, s1, s2);
}
