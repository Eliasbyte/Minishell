/*
** EPITECH PROJECT, 2024
** secured
** File description:
** secured
*/

#ifndef MINISHELL_H
    #define MINISHELL_H

    #include <stdio.h>
    #include <stdlib.h>
    #include <string.h>
    #include <unistd.h>
    #include <sys/types.h>
    #include <sys/wait.h>
    #include <signal.h>
    #include <fcntl.h>

typedef struct path_s {
    int last_status;
    char *path;
    char **args;
    char *line;
    size_t len;
    char **env;
    int ac;
    char **av;
    int env_allocated;
    int env_original_size;
} path_t;

char **my_str_to_word_array(const char *str, char delim);
char *resolve_command(char *cmd, char **env);
int fork_exec(char *path, char **args, char **env);
int handle_builtin(path_t *sh);
int my_strlen(char const *str);
void my_putstr(char *str);
void my_putchar(char c);
int process_line(path_t *sh);
void error_path(int ac, char **av, char **env);
int exec_line(path_t *sh);
int read_line(path_t *sh);
int shell_loop(path_t *sh);
char **parse_args(char *line);
int boot_strap(int ac, char **av);
int my_strcmp(char *s1, char *s2);
char *my_strdup(char const *src);
void free_args(char **args);
int my_pipe(char **s1, char **s2);
char **parse_args(char *command);
int return_free(void);
int free_return(int last_status, char *line);
char *my_getenv(char *name, char **env);
int my_strncmp(char *s1, char *s2, unsigned int n);
char *my_strcat(char *s1, char *s2);
int wait_and_free(int pid1, int pid2, char **s1, char **s2);
void print_arg(char **argv);
int handle_semicolon(path_t *sh);
int handle_pipe(path_t *sh, char *line);
void assign_line(path_t *sh, char const *line);
int handle_redirection(char **args);
int redirect_append(char *filename);
int redirect_output(char *file);
int redirect_input(char *filename);
int redirect_heredoc(char *delimiter);
void remove_args(char **args, int index);
int builtin_setenv(path_t *sh, char **args);
int print_env(char **env);
void update_env(path_t *sh, char **new_env, char *new_var, int i);
char **copy_env(char **env, int size);
char *create_env_var(char *name, char *value);
int find_env_index(char **env, char *name);
int builtin_unsetenv(path_t *sh, char **args);

#endif
