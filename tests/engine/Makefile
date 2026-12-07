NAME = dev_scene
TEST_NAME = test_pixels
PLAYER_TEST_NAME = test_player
RAY_TEST_NAME = test_raycast
TEXTURE_TEST_NAME = test_texture
MOVE_TEST_NAME = test_movement
EVENT_TEST_NAME = test_events
ROOT = ../..
CC = cc
CFLAGS = -Wall -Wextra -Werror -I$(ROOT) -I$(ROOT)/src/libft \
	-I$(ROOT)/src/engine -I$(ROOT)/minilibx
LDFLAGS = -lXext -lX11 -lm
SRC = dev_main.c dev_scene.c dev_stubs.c dev_failures.c \
	$(ROOT)/src/engine/init.c $(ROOT)/src/engine/cleanup.c \
	$(ROOT)/src/engine/pixel.c $(ROOT)/src/engine/render.c \
	$(ROOT)/src/engine/player.c $(ROOT)/src/engine/raycast.c \
	$(ROOT)/src/engine/projection.c $(ROOT)/src/engine/textures.c \
	$(ROOT)/src/engine/texture_render.c $(ROOT)/src/engine/movement.c \
	$(ROOT)/src/engine/rotation.c $(ROOT)/src/engine/events.c \
	$(ROOT)/src/engine/window_events.c
OBJ = $(SRC:.c=.o)
TEST_SRC = test_pixels.c $(ROOT)/src/engine/pixel.c
TEST_OBJ = $(TEST_SRC:.c=.o)
PLAYER_TEST_SRC = test_player.c $(ROOT)/src/engine/player.c \
	$(ROOT)/src/engine/movement.c $(ROOT)/src/engine/rotation.c
PLAYER_TEST_OBJ = $(PLAYER_TEST_SRC:.c=.o)
RAY_TEST_SRC = test_raycast.c $(ROOT)/src/engine/player.c \
	$(ROOT)/src/engine/raycast.c $(ROOT)/src/engine/projection.c
RAY_TEST_OBJ = $(RAY_TEST_SRC:.c=.o)
TEXTURE_TEST_SRC = test_texture.c $(ROOT)/src/engine/pixel.c \
	$(ROOT)/src/engine/texture_render.c $(ROOT)/src/engine/projection.c
TEXTURE_TEST_OBJ = $(TEXTURE_TEST_SRC:.c=.o)
MOVE_TEST_SRC = test_movement.c $(ROOT)/src/engine/player.c \
	$(ROOT)/src/engine/movement.c $(ROOT)/src/engine/rotation.c
MOVE_TEST_OBJ = $(MOVE_TEST_SRC:.c=.o)
EVENT_TEST_SRC = test_events.c $(ROOT)/src/engine/events.c
EVENT_TEST_OBJ = $(EVENT_TEST_SRC:.c=.o)
LIBFT = $(ROOT)/src/libft/libft.a
MLX = $(ROOT)/minilibx/libmlx.a

all: $(NAME)

$(NAME): $(LIBFT) $(MLX) $(OBJ)
	$(CC) $(CFLAGS) $(OBJ) $(LIBFT) $(MLX) $(LDFLAGS) -o $(NAME)

$(TEST_NAME): $(LIBFT) $(TEST_OBJ)
	$(CC) $(CFLAGS) $(TEST_OBJ) $(LIBFT) -o $(TEST_NAME)

$(PLAYER_TEST_NAME): $(LIBFT) $(PLAYER_TEST_OBJ)
	$(CC) $(CFLAGS) $(PLAYER_TEST_OBJ) $(LIBFT) -lm -o $(PLAYER_TEST_NAME)

$(RAY_TEST_NAME): $(LIBFT) $(RAY_TEST_OBJ)
	$(CC) $(CFLAGS) $(RAY_TEST_OBJ) $(LIBFT) -lm -o $(RAY_TEST_NAME)

$(TEXTURE_TEST_NAME): $(LIBFT) $(TEXTURE_TEST_OBJ)
	$(CC) $(CFLAGS) $(TEXTURE_TEST_OBJ) $(LIBFT) -lm -o $(TEXTURE_TEST_NAME)

$(MOVE_TEST_NAME): $(LIBFT) $(MOVE_TEST_OBJ)
	$(CC) $(CFLAGS) $(MOVE_TEST_OBJ) $(LIBFT) -lm -o $(MOVE_TEST_NAME)

$(EVENT_TEST_NAME): $(LIBFT) $(EVENT_TEST_OBJ)
	$(CC) $(CFLAGS) $(EVENT_TEST_OBJ) $(LIBFT) -o $(EVENT_TEST_NAME)

%.o: %.c dev.h $(ROOT)/cub3d.h $(ROOT)/src/engine/engine.h \
	$(ROOT)/src/libft/libft.h
	$(CC) $(CFLAGS) -c $< -o $@

$(LIBFT):
	$(MAKE) -C $(ROOT)/src/libft

$(MLX):
	$(MAKE) -C $(ROOT)/minilibx

test: $(TEST_NAME) $(PLAYER_TEST_NAME) $(RAY_TEST_NAME) $(TEXTURE_TEST_NAME) \
	$(MOVE_TEST_NAME) $(EVENT_TEST_NAME)
	./$(TEST_NAME)
	./$(PLAYER_TEST_NAME)
	./$(RAY_TEST_NAME)
	./$(TEXTURE_TEST_NAME)
	./$(MOVE_TEST_NAME)
	./$(EVENT_TEST_NAME)

clean:
	rm -f $(OBJ) $(TEST_OBJ) $(PLAYER_TEST_OBJ) $(RAY_TEST_OBJ)
	rm -f $(TEXTURE_TEST_OBJ) $(MOVE_TEST_OBJ) $(EVENT_TEST_OBJ)

fclean: clean
	rm -f $(NAME) $(TEST_NAME) $(PLAYER_TEST_NAME) $(RAY_TEST_NAME)
	rm -f $(TEXTURE_TEST_NAME) $(MOVE_TEST_NAME) $(EVENT_TEST_NAME)

re: fclean all

.PHONY: all test clean fclean re
