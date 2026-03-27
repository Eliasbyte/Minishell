/*
** EPITECH PROJECT, 2026
** amzed
** File description:
** args
*/

#include "../include/my.h"

char **parse_args(char *command)
{
    char **args;

    if (command[0] == '\0')
        return NULL;
    args = my_str_to_word_array(command, ' ');
    if (!args || !args[0]) {
        free(args);
        return NULL;
    }
    return args;
}

void print_arg(char **argv)
{
    while (*argv) {
        my_putstr(*argv);
        my_putchar('\n');
        argv++;
    }
}

void remove_args(char **args, int index)
{
    int j = index;

    while (args[j + 2]) {
        args[j] = args[j + 2];
        j++;
    }
    args[j] = NULL;
    args[j + 1] = NULL;
}

void free_args(char **args)
{
    if (!args)
        return;
    for (int i = 0; args[i]; i++)
        free(args[i]);
    free(args);
}
