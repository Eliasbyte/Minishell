/*
** EPITECH PROJECT, 2026
** amzed
** File description:
** mys_strncmp
*/

#include "../include/my.h"

int my_strncmp(char *s1, char *s2, unsigned int n)
{
    unsigned int i = 0;

    while (i < n && s1[i] && s2[i] && s1[i] == s2[i]) {
        i++;
    }
    if (i == n)
        return 0;
    return (s1[i] - s2[i]);
}
