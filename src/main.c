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

    sh.env = env;
    sh.ac = ac;
    sh.av = av;
    sh.last_status = shell_loop(&sh);
    free(sh.line);
    return sh.last_status;
}
