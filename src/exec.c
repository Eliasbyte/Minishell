/*
** EPITECH PROJECT, 2024
** secured
** File description:
** secured
*/

#include "../include/my.h"

int exec_line(path_t *sh)
{
    sh->args = parse_args(sh->line);
    if (!sh->args || !sh->args[0]) {
        free_args(sh->args);
        return 1;
    }
    sh->path = resolve_command(sh->args[0], sh->env);
    if (!sh->path) {
        my_putstr(sh->args[0]);
        my_putstr(": Command not found.\n");
        free_args(sh->args);
        return 1;
    }
    sh->last_status = fork_exec(sh->path, sh->args, sh->env);
    free(sh->path);
    free_args(sh->args);
    return sh->last_status;
}

// char **parse_args(char *line)
// {
//     return str_to_word_array(line, ' ');
// }
