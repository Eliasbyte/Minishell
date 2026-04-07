/*
** EPITECH PROJECT, 2026
** amzed
** File description:
** env
*/

#include "../include/my.h"

char **copy_env(char **env, int size)
{
    int j = 0;
    char **new_env = malloc(sizeof(char *) * (size + 2));

    while (j < size) {
        new_env[j] = env[j];
        j++;
    }
    return new_env;
}

void update_env(path_t *sh, char **new_env, char *new_var, int i)
{
    new_env[i] = new_var;
    new_env[i + 1] = NULL;
    if (sh->env_allocated)
        free(sh->env);
    sh->env_allocated = 1;
    sh->env = new_env;
}

int print_env(char **env)
{
    for (int i = 0; env[i]; i++) {
        my_putstr(env[i]);
        my_putchar('\n');
    }
    return 0;
}

char *create_env_var(char *name, char *value)
{
    char *tmp = my_strcat(name, "=");
    char *new_var = my_strcat(tmp, value);

    free(tmp);
    return new_var;
}

int find_env_index(char **env, char *name)
{
    int i = 0;
    int len = my_strlen(name);

    while (env[i]) {
        if (my_strncmp(env[i], name, len) == 0 && env[i][len] == '=')
            return i;
        i++;
    }
    return -1;
}
