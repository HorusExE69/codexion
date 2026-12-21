SRC_DIR = src
S_FILES = parse.c codexion.c parse_utils.c init.c time_log.c coder.c monitor.c dongle_utils.c event.c heap.c heap_utils.c
SRCS = $(addprefix $(SRC_DIR)/, $(S_FILES))
# SRCS_BONUS = 

OBJ_DIR = obj
OBJS = $(addprefix $(OBJ_DIR)/, $(S_FILES:.c=.o))
# OBJS_BONUS = $(addprefix $(OBJ_DIR)/, $(SRCS_BONUS:.c=.o))

HEADER_DIR = inc
H_FILES = coder.h dongle.h heap.h request.h include.h sim.h data.h codexion.h
HEADERS = $(addprefix $(HEADER_DIR)/, $(H_FILES))

NAME = codexion
CFLAGS = -Wall -Werror -Wextra -pthread -I inc


all: $(NAME)

$(NAME): $(OBJS)
		$(CC) $(CFLAGS) -o $(NAME) $(OBJS)

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c $(HEADERS)  | $(OBJ_DIR)
	cc -c $(CFLAGS) $< -o $@

$(OBJ_DIR):
	mkdir -p $(OBJ_DIR)

debug: CFLAGS += -g3 -O0
debug: re
	valgrind --leak-check=full ./$(NAME) $(ARGS)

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