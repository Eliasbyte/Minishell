/*
** EPITECH PROJECT, 2026
** amzed
** File description:
** line
*/

#include "../include/my.h"
#include <unistd.h>

int read_line(path_t *sh)
{
    if (isatty(0))
        my_putstr("$> ");
    if (getline(&sh->line, &sh->len, stdin) == -1)
        return 0;
    if (sh->line[0] == '\n')
        return 1;
    sh->line[my_strlen(sh->line) - 1] = '\0';
    return 1;
}

int process_line(path_t *sh)
{
    sh->args = my_str_to_word_array(sh->line, ' ');
    if (!sh->args || !sh->args[0])
        return 0;
    if (handle_builtin(sh)) {
        free_args(sh->args);
        return 0;
    }
    sh->path = resolve_command(sh->args[0], sh->env);
    if (!sh->path) {
        write(2, sh->args[0], my_strlen(sh->args[0]));
        write(2, ": Command not found.\n", 21);
        sh->last_status = 1;
        free_args(sh->args);
        return 1;
    }
    sh->last_status = fork_exec(sh->path, sh->args, sh->env);
    free(sh->path);
    free_args(sh->args);
    return sh->last_status;
}
