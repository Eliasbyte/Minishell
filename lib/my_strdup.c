/*
** EPITECH PROJECT, 2024
** secured
** File description:
** secured
*/

#include "../include/my.h"

char *my_strdup(char const *src)
{
    int len = 0;
    char *dest;

    if (!src)
        return (NULL);
    while (src[len])
        len++;
    dest = malloc(len + 1);
    if (!dest)
        return (NULL);
    for (int i = 0; i <= len; i++)
        dest[i] = src[i];
    return (dest);
}
