NAME = dev_scene
ROOT = ../..
CC = cc
CFLAGS = -Wall -Wextra -Werror -I$(ROOT) -I$(ROOT)/src/libft \
	-I$(ROOT)/src/engine -I$(ROOT)/minilibx
LDFLAGS = -lXext -lX11 -lm
SRC = dev_main.c dev_scene.c dev_stubs.c \
	$(ROOT)/src/engine/init.c $(ROOT)/src/engine/cleanup.c
OBJ = $(SRC:.c=.o)
LIBFT = $(ROOT)/src/libft/libft.a
MLX = $(ROOT)/minilibx/libmlx.a

all: $(NAME)

$(NAME): $(LIBFT) $(MLX) $(OBJ)
	$(CC) $(CFLAGS) $(OBJ) $(LIBFT) $(MLX) $(LDFLAGS) -o $(NAME)

%.o: %.c dev.h $(ROOT)/cub3d.h $(ROOT)/src/engine/engine.h \
	$(ROOT)/src/libft/libft.h
	$(CC) $(CFLAGS) -c $< -o $@

$(LIBFT):
	$(MAKE) -C $(ROOT)/src/libft

$(MLX):
	$(MAKE) -C $(ROOT)/minilibx

clean:
	rm -f $(OBJ)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re
