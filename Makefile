SRC_DIR = src
S_FILES = parse.c codexion.c parse_utils.c init.c cleanup.c time_log.c coder.c monitor.c dongle_utils.c queue.c event.c heap.c heap_utils.c
SRCS = $(addprefix $(SRC_DIR)/, $(S_FILES))

OBJ_DIR = obj
OBJS = $(addprefix $(OBJ_DIR)/, $(S_FILES:.c=.o))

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

clean:
		rm -rf $(OBJ_DIR)

fclean: clean
		rm -f $(NAME)

re: fclean all

.PHONY: all debug clean fclean re
