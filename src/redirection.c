/*
** EPITECH PROJECT, 2026
** amzed
** File description:
** redirection
*/

#include "../include/my.h"

int redirect_output(char *filename)
{
    int fd = open(filename, O_CREAT | O_WRONLY | O_TRUNC, 0644);

    if (fd < 0) {
        perror("open");
        return 84;
    }
    if (dup2(fd, STDOUT_FILENO) < 0) {
        close(fd);
        return 84;
    }
    close(fd);
    return 0;
}

int redirect_append(char *filename)
{
    int fd = open(filename, O_CREAT | O_WRONLY | O_APPEND, 0644);

    if (fd < 0)
        return 84;
    if (dup2(fd, STDOUT_FILENO) < 0) {
        close(fd);
        return 84;
    }
    close(fd);
    return 0;
}

int redirect_input(char *filename)
{
    int fd = open(filename, O_RDONLY);

    if (fd < 0)
        return 84;
    if (dup2(fd, STDIN_FILENO) < 0) {
        close(fd);
        return 84;
    }
    close(fd);
    return 0;
}

static int heredoc_read_loop(int write_fd, char *delimiter)
{
    char buffer[1024];
    int n;

    while (1) {
        write(1, "> ", 2);
        n = read(0, buffer, 1023);
        if (n <= 0)
            break;
        buffer[n] = '\0';
        if (my_strncmp(buffer, delimiter, strlen(delimiter)) == 0)
            break;
        write(write_fd, buffer, n);
    }
    return 0;
}

int redirect_heredoc(char *delimiter)
{
    int pipefd[2];

    if (pipe(pipefd) < 0)
        return 84;
    heredoc_read_loop(pipefd[1], delimiter);
    close(pipefd[1]);
    if (dup2(pipefd[0], STDIN_FILENO) < 0) {
        close(pipefd[0]);
        return 84;
    }
    close(pipefd[0]);
    return 0;
}

static int handle_redirect_output(char **args, int i)
{
    redirect_output(args[i + 1]);
    remove_args(args, i);
    return i - 1;
}

static int handle_redirect_append(char **args, int i)
{
    redirect_append(args[i + 1]);
    remove_args(args, i);
    return i - 1;
}

static int handle_redirect_input(char **args, int i)
{
    redirect_input(args[i + 1]);
    remove_args(args, i);
    return i - 1;
}

static int handle_redirect_heredoc(char **args, int i)
{
    redirect_heredoc(args[i + 1]);
    remove_args(args, i);
    return i - 1;
}

int handle_redirection(char **args)
{
    int i = 0;

    while (args[i]) {
        if (my_strcmp(args[i], ">") == 0)
            i = handle_redirect_output(args, i);
        if (my_strcmp(args[i], ">>") == 0)
            i = handle_redirect_append(args, i);
        if (my_strcmp(args[i], "<") == 0)
            i = handle_redirect_input(args, i);
        if (my_strcmp(args[i], "<<") == 0)
            i = handle_redirect_heredoc(args, i);
        i++;
    }
    return 0;
}
