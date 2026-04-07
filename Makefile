NAME = mysh

CC = epiclang

CFLAGS = -I include -Wall -g

SRC = src/main.c src/exec.c src/pipe.c include/func.c include/str_to_word_array.c src/ls.c include/strcpy.c src/process.c lib/my_strdup.c lib/my_strcmp.c src/free_return.c src/args.c lib/my_strncmp.c lib/my_strcat.c src/shell.c src/line.c src/assign_line.c src/redirection.c src/builtin.c src/env.c

all: $(NAME)

$(NAME): $(SRC)
	$(CC) $(CFLAGS) $(SRC) -o $(NAME)

sanitize: CFLAGS += -g -fsanitize=address -static-libasan
sanitize: fclean $(NAME)

clean:

fclean: clean
	rm -f $(NAME)

re : fclean all

.PHONY: all sanitize clean fclean
