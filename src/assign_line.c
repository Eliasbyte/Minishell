/*
** EPITECH PROJECT, 2026
** amzed
** File description:
** assign_line
*/

#include "../include/my.h"

void assign_line(path_t *sh, char const *line)
{
    free(sh->line);
    sh->line = my_strdup(line);
    sh->len = my_strlen(sh->line);
}
