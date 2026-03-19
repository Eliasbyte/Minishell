/*
** EPITECH PROJECT, 2026
** amzed
** File description:
** process
*/

#include "../include/my.h"

int process_line(path_t *sh)
{
    sh->args = my_str_to_word_array(sh->line, ' ');
    if (!sh->args || !sh->env || !sh->args[0])
        return 0;
    if (handle_builtin(sh)) {
        free_args(sh->args);
        return 0;
    }
    sh->path = resolve_command(sh->args[0], sh->env);
    if (!sh->path) {
        my_putstr(sh->args[0]);
        my_putstr(": Command not found.\n");
        sh->last_status = 1;
        free_args(sh->args);
        return 0;
    }
    sh->last_status = fork_exec(sh->path, sh->args, sh->env);
    free(sh->path);
    free_args(sh->args);
    return 0;
}

int read_line(path_t *sh)
{
    my_putstr("$> ");
    if (getline(&sh->line, &sh->len, stdin) == -1)
        return 0;
    if (sh->line[0] == '\n')
        return 1;
    sh->line[my_strlen(sh->line) - 1] = '\0';
    return 1;
}

int handle_builtin(path_t *sh)
{
    if (my_strcmp(sh->args[0], "cd") == 0) {
        if (chdir(sh->args[1] ? sh->args[1] : my_getenv("HOME", sh->env)) == -1)
            perror("cd");
        return 1;
    }
    if (my_strcmp(sh->args[0], "exit") == 0) {
        free(sh->line);
        exit(sh->last_status);
    }
    return 0;
}

char *my_getenv(char *name, char **env)
{
    int i = 0;

    while (env[i]) {
        if (my_strncmp(env[i], name, my_strlen(name)) == 0)
            return env[i] + my_strlen(name) + 1;
        i++;
    }
    return NULL;
}

static char *find_in_path(char *copy, char *cmd)
{
    char *dir = strtok(copy, ":");
    char *full_path;
    char *tmp;

    while (dir) {
        tmp = my_strcat(dir, "/");
        full_path = my_strcat(tmp, cmd);
        free(tmp);
        if (access(full_path, X_OK) == 0) {
            free(copy);
            return full_path;
        }
        free(full_path);
        dir = strtok(NULL, ":");
    }
    free(copy);
    return NULL;
}

char *resolve_command(char *cmd, char **env)
{
    char *path_env = my_getenv("PATH", env);
    char *copy;

    if (cmd[0] == '/' || (cmd[0] == '.' && cmd[1] == '/')) {
        if (access(cmd, X_OK) == 0)
            return my_strdup(cmd);
        return NULL;
    }
    if (!path_env)
        return NULL;
    copy = my_strdup(path_env);
    return find_in_path(copy, cmd);
}
