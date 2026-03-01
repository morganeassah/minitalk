CC = cc
CFLAGS = -Werror -Wextra -Wall -g3
LIBFTDIR = libft

#serveur
SRCS_S = serveur.c
OBJS_S = $(SRCS_S:.c=.o)
NAME_S = serveur

#client
SRCS_C = client.c
OBJS_C = $(SRCS_C:.c=.o)
NAME_C = client

all: $(NAME_S) $(NAME_C)

#serveur
$(NAME_S): $(OBJS_S)
	@make -C $(LIBFTDIR)
	$(CC) $(CFLAGS) $(OBJS_S) -L$(LIBFTDIR) -lft -o $(NAME_S)

#client
$(NAME_C): $(OBJS_C)
	@make -C $(LIBFTDIR)
	$(CC) $(CFLAGS) $(OBJS_C) -L$(LIBFTDIR) -lft -o $(NAME_C)

#règle .o
%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

#nettoyage
clean:
	rm -f $(OBJS_S) $(OBJS_C)
	@make -C $(LIBFTDIR) clean

fclean: clean
	rm -f $(NAME_S) $(NAME_C)
	@make -C $(LIBFTDIR) fclean

re: fclean all

.PHONY: all clean fclean re