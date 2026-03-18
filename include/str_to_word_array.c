/*
** EPITECH PROJECT, 2025
** organized
** File description:
** bootstrap
*/

#include "../include/my.h"

static int count_words(const char *str, char delim)
{
    int nb_words = 0;
    int i = 0;

    while (str[i] == delim)
        i++;
    while (str[i] != '\0') {
        while (str[i] != delim && str[i] != '\0')
            i++;
        nb_words++;
        while (str[i] == delim)
            i++;
    }
    return nb_words;
}

static char *sub_string(const char *str, int start, int end)
{
    int length = end - start + 1;
    char *word = malloc(sizeof(char) * (length + 1));

    if (!word)
        return NULL;
    strncpy(word, str + start, length);
    word[length] = '\0';
    return word;
}

static void set_words(const char *str, char delim, char **words)
{
    int i = 0;
    int start;
    int end;
    int list_pos = 0;

    while (str[i] == delim)
        i++;
    while (str[i] != '\0') {
        start = i;
        while (str[i] != delim && str[i] != '\0')
            i++;
        end = i - 1;
        words[list_pos] = sub_string(str, start, end);
        list_pos++;
        while (str[i] == delim)
            i++;
    }
}

char **my_str_to_word_array(const char *str, char delim)
{
    char **words;
    int nb_words;

    if (!str)
        return NULL;
    nb_words = count_words(str, delim);
    words = malloc(sizeof(char *) * (nb_words + 1));
    if (!words)
        return NULL;
    words[nb_words] = NULL;
    set_words(str, delim, words);
    return words;
}
