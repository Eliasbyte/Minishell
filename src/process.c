/*
** EPITECH PROJECT, 2026
** amzed
** File description:
** process
*/

#include "../include/my.h"

static char **copy_env(char **env, int size)
{
    int j = 0;
    char **new_env = malloc(sizeof(char *) * (size + 2));

    while (j < size) {
        new_env[j] = env[j];
        j++;
    }
    return new_env;
}

static void update_env(path_t *sh, char **new_env, char *new_var, int i)
{
    new_env[i] = new_var;
    new_env[i + 1] = NULL;
    if (sh->env_allocated)
        free(sh->env);
    sh->env_allocated = 1;
    sh->env = new_env;
}

static int print_env(char **env)
{
    for (int i = 0; env[i]; i++) {
        my_putstr(env[i]);
        my_putchar('\n');
    }
    return 0;
}

static char *create_env_var(char *name, char *value)
{
    char *tmp = my_strcat(name, "=");
    char *new_var = my_strcat(tmp, value);

    free(tmp);
    return new_var;
}

static int builtin_setenv(path_t *sh, char **args)
{
    int i = 0;
    char *new_var;
    char **new_env;

    if (!args[1]) {
        return print_env(sh->env);
    }
    if (!args[2]) {
        write(2, "setenv: wrong number of arguments\n", 34);
        return 1;
    }
    new_var = create_env_var(args[1], args[2]);
    while (sh->env[i])
        i++;
    new_env = copy_env(sh->env, i);
    update_env(sh, new_env, new_var, i);
    return 1;
}

int handle_builtin(path_t *sh)
{
    if (my_strcmp(sh->args[0], "cd") == 0) {
        if (chdir(sh->args[1] ? sh->args[1] : my_getenv("HOME", sh->env)) == -1)
            perror("cd");
        return 1;
    }
    if (my_strcmp(sh->args[0], "setenv") == 0) {
        builtin_setenv(sh, sh->args);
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
