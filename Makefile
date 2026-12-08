NAME		= codexion
CC			= cc
CFLAGS		= -Wall -Wextra -Werror -pthread -I$(INC_DIR)
LDFLAGS		= -pthread
SRC_DIR		= src
INC_DIR		= include
OBJ_DIR		= obj

SRCS		= $(SRC_DIR)/main.c \
			  $(SRC_DIR)/parse.c \
			  $(SRC_DIR)/init.c \
			  $(SRC_DIR)/cleanup.c \
			  $(SRC_DIR)/time.c \
			  $(SRC_DIR)/log.c \
			  $(SRC_DIR)/heap.c \
			  $(SRC_DIR)/heap_ops.c \
			  $(SRC_DIR)/dongle.c \
			  $(SRC_DIR)/dongle_pair.c \
			  $(SRC_DIR)/coder.c \
			  $(SRC_DIR)/monitor.c

OBJS		= $(SRCS:$(SRC_DIR)/%.c=$(OBJ_DIR)/%.o)
HEADERS		= $(INC_DIR)/codexion.h

all: $(NAME)

$(NAME): $(OBJS)
	$(CC) $(OBJS) $(LDFLAGS) -o $(NAME)

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c $(HEADERS) | $(OBJ_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(OBJ_DIR):
	mkdir -p $(OBJ_DIR)

clean:
	rm -rf $(OBJ_DIR)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re
