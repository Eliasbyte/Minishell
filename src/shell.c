/*
** EPITECH PROJECT, 2026
** amzed
** File description:
** shell
*/

#include "../include/my.h"


void init_shell(path_t *sh, char **env, int ac, char **av)
{
    sh->env = env;
    sh->ac = ac;
    sh->av = av;
    sh->line = NULL;
    sh->len = 0;
    sh->last_status = 0;
}

int shell_loop(path_t *sh)
{
    while (1) {
        if (!read_line(sh))
            break;
        if (sh->line[0] == '\n')
            continue;
        handle_semicolon(sh, sh->line);
    }
    return sh->last_status;
}
