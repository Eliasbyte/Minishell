/*
** EPITECH PROJECT, 2024
** secured
** File description:
** secured
*/

#include "../include/my.h"

void print_arg(char **argv)
{
    while (*argv) {
        my_putstr(*argv);
        my_putchar('\n');
        argv++;
    }
}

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
        process_line(sh);
    }
    return sh->last_status;
}

int main(int ac, char **av, char **env)
{
    path_t sh = {0};

    sh.env = env;
    sh.ac = ac;
    sh.av = av;
    sh.last_status = shell_loop(&sh);
    free(sh.line);
    return sh.last_status;
}
