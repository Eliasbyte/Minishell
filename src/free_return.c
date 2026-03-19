/*
** EPITECH PROJECT, 2026
** amzed
** File description:
** free_return
*/

#include "../include/my.h"


int free_return(int last_status, char *line)
{
    free(line);
    return last_status;
}

int return_free(void)
{
    int ret;
    path_t sh = {0};
    char **s1 = NULL;
    char **s2 = NULL;

    ret = my_pipe(s1, s2);
    free_args(s1);
    free_args(s2);
    exit(ret);
    sh.last_status = shell_loop(&sh);
    free(sh.line);
    return sh.last_status;
}

int wait_and_free(int pid1, int pid2, char **s1, char **s2)
{
    int status;

    waitpid(pid1, &status, 0);
    waitpid(pid2, &status, 0);
    free_args(s1);
    free_args(s2);
    return 0;
}
