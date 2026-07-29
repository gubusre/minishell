# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: ncarrera <ncarrera@student.42madrid.com    +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2026/03/14 13:41:25 by ncarrera          #+#    #+#              #
#    Updated: 2026/03/23 20:30:37 by ncarrera         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

# Program requirements and settings as per the spec
NAME = minishell
CC = cc
CFLAGS = -Wall -Wextra -Werror -I./headers

# Linker flags eg. for readline
LDFLAGS = -lreadline -L./libft -lft

# Libft and project declarations
LIBFT = ./libft/libft.a
SRCS =	./src/main.c ./src/token_handler.c \
		./src/shell/shell_loop.c \
		./src/commands/cmd_parsing.c ./src/commands/cmd_execution.c \
		./src/commands/cmd_parent_child.c ./src/commands/cmd_error_handling.c \
		./src/commands/cmd_memory.c \
		./src/builtin/builtin_functions.c ./src/builtin/builtin_redirections.c\
		./src/builtin/builtin_env.c ./src/builtin/builtin_execution.c \
		./src/builtin/builtin_export.c \
		./src/program_helpers/path_utils.c ./src/program_helpers/line_utils.c \
		./src/program_helpers/redir_utils.c ./src/program_helpers/builtin_utils.c \
		./src/parsing/variable_expansion.c ./src/parsing/quote_removal.c


OBJS = $(SRCS:.c=.o)

# Colours
NC=\033[0m
Purple=\033[0;35m
Cyan=\033[1;36m
Red=\033[0;31m
LC=\033[2K

# Make rules and PHONY declarations
all: $(NAME)

$(NAME): $(LIBFT) $(OBJS)
	@$(CC) $(CFLAGS) $(OBJS) $(LDFLAGS) -o $(NAME)

$(LIBFT):
	@make -C libft -s

%.o: %.c
	@printf "$(Cyan)Compiling: $(Purple)$<$(NC)\n"
	@$(CC) $(CFLAGS) -c $< -o $@
clean:
	@printf "$(Red)Deleting: $(Purple)$(OBJS)$(NC)\n"
	@rm -f $(OBJS)
	@make clean -C libft -s

fclean: clean
	@printf "$(Red)Deleting: $(Purple)$(NAME)$(NC)\n"
	@rm -f $(NAME)
	@make fclean -C libft -s
re: fclean all
reclean:
	@$(MAKE) re -s
	@$(MAKE) clean -s

.PHONY: all clean fclean re reclean
