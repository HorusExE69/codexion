SRCS = parse.c codexion.c parse_utils.c
# SRCS_BONUS = 

OBJ_DIR = obj
OBJS = $(addprefix $(OBJ_DIR)/, $(SRCS:.c=.o))
OBJS_BONUS = $(addprefix $(OBJ_DIR)/, $(SRCS_BONUS:.c=.o))
NAME = codexion
CFLAGS = -Wall -Werror -Wextra


all: $(NAME)

$(NAME): $(OBJS)
		$(CC) $(CFLAGS) -o $(NAME) $(OBJS)

$(OBJ_DIR)/%.o: %.c  | $(OBJ_DIR)
	cc -c $(CFLAGS) $< -o $@

$(OBJ_DIR):
	mkdir -p $(OBJ_DIR)

debug: CFLAGS += -g3 -O0
debug: fclean $(NAME)
	valgrind $(VALGRIND_FLAGS) ./$(NAME) $(ARGS)

bonus : .bonus

.bonus : $(OBJS_BONUS)
		rm -f $(NAME)
		touch .bonus

clean:
		rm -rf $(OBJ_DIR)
		rm -f .bonus

fclean: clean
		rm -f $(NAME)

re: fclean all

.PHONY: all debug bonus clean fclean re