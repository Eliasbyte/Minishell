/*
** EPITECH PROJECT, 2026
** amzed
** File description:
** builtin
*/

#include "../include/my.h"

int handle_builtin(path_t *sh)
{
    if (my_strcmp(sh->args[0], "unsetenv") == 0) {
        builtin_unsetenv(sh, sh->args);
        return 1;
    }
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

int builtin_setenv(path_t *sh, char **args)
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

static char **copy_env_without(char **env, int size, int idx)
{
    int j = 0;
    int k = 0;
    char **new_env = malloc(sizeof(char *) * size);

    while (j < size) {
        if (j != idx) {
            new_env[k] = env[j];
            k++;
        }
        j++;
    }
    new_env[k] = NULL;
    return new_env;
}

int builtin_unsetenv(path_t *sh, char **args)
{
    int idx;
    int i = 0;
    char **new_env;

    if (!args[1]) {
        write(2, "unsetenv: wrong number of arguments\n", 36);
        return 1;
    }
    idx = find_env_index(sh->env, args[1]);
    if (idx == -1)
        return 1;
    while (sh->env[i])
        i++;
    new_env = copy_env_without(sh->env, i, idx);
    if (sh->env_allocated)
        free(sh->env);
    sh->env_allocated = 1;
    sh->env = new_env;
    return 1;
}
