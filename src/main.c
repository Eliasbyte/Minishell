/*
** EPITECH PROJECT, 2024
** secured
** File description:
** secured
*/

#include "../include/my.h"

int main(int ac, char **av, char **env)
{
    path_t sh = {0};
    int i = 0;

    while (env[i])
        i++;
    sh.env_original_size = i;
    sh.env_allocated = 0;
    sh.env = env;
    sh.ac = ac;
    sh.av = av;
    sh.last_status = shell_loop(&sh);
    if (sh.env_allocated) {
        for (i = sh.env_original_size; sh.env[i]; i++)
            free(sh.env[i]);
        free(sh.env);
    }
    free(sh.line);
    return sh.last_status;
}
