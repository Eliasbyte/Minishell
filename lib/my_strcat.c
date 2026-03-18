/*
** EPITECH PROJECT, 2026
** amzed
** File description:
** my_strcat
*/

#include "../include/my.h"

char *my_strcat(char *s1, char *s2)
{
    int i = 0;
    int j = 0;
    int len = my_strlen(s1) + my_strlen(s2);
    char *res = malloc(sizeof(char) * (len + 1));

    while (s1[i]) {
        res[i] = s1[i];
        i++;
    }
    while (s2[j]) {
        res[i] = s2[j];
        i++;
        j++;
    }
    res[i] = '\0';
    return (res);
}
