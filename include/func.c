/*
** EPITECH PROJECT, 2024
** secured
** File description:
** secured
*/

#include "../include/my.h"

void print_num(int n)
{
    char c;

    if (n >= 10)
        print_num(n / 10);
    c = (n % 10) + '0';
    write(1, &c, 1);
}

int my_strlen(char const *str)
{
    int i = 0;

    while (str[i] != '\0') {
        i++;
    }
    return i;
}

void my_putstr(char *str)
{
    int i = 0;

    while (str[i])
        i++;
    write(1, str, i);
}

void my_putchar(char c)
{
    write(1, &c, 1);
}
