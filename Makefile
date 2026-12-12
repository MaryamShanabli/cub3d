NAME = cub3D
CC = cc
CFLAGS = -Wall -Wextra -Werror -I. -Iminilibx -Isrc/libft
LDFLAGS = -lXext -lX11 -lm

MLX = minilibx/libmlx.a

PARSING_SRC = src/main.c \
              src/parsing/Arg_and_Validation.c \
              src/parsing/cleancub.c \
              src/parsing/pars_direction.c \
              src/parsing/pars_colors.c \
              src/parsing/read_map.c \
              src/parsing/validate_map.c

ENGINE_SRC = $(wildcard src/engine/*.c)
LIBFT = src/libft/libft.a
LIBFT_SRC = $(wildcard src/libft/*.c src/libft/*.h) src/libft/Makefile

SRC = $(PARSING_SRC) $(ENGINE_SRC)
OBJ = $(SRC:.c=.o)

all: $(NAME)

$(NAME): $(MLX) $(LIBFT) $(OBJ)
	$(CC) $(CFLAGS) $(OBJ) $(LIBFT) $(MLX) $(LDFLAGS) -o $(NAME)

%.o: %.c cub3d.h
	$(CC) $(CFLAGS) -c $< -o $@

$(MLX):
	$(MAKE) -C minilibx CFLAGS="-O3 -I/usr/include -I.. -std=gnu89"

$(LIBFT): $(LIBFT_SRC)
	$(MAKE) -C src/libft

clean:
	rm -f $(OBJ)
	$(MAKE) -C src/libft clean
	$(MAKE) -C minilibx clean

fclean: clean
	rm -f $(NAME)
	$(MAKE) -C src/libft fclean

re: fclean all

.PHONY: all clean fclean re