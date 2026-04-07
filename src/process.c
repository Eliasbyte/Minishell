/*
** EPITECH PROJECT, 2026
** amzed
** File description:
** process
*/

#include "../include/my.h"

int handle_semicolon(path_t *sh)
{
    char *saveptr;
    char *line = my_strdup(sh->line);
    char *cmd = strtok_r(line, ";", &saveptr);

    while (cmd) {
        while (*cmd == ' ' || *cmd == '\t')
            cmd++;
        assign_line(sh, cmd);
        handle_pipe(sh, cmd);
        cmd = strtok_r(NULL, ";", &saveptr);
    }
    free(line);
    return 0;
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
