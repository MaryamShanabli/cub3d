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

ENGINE_SRC = src/engine/cleanup.c \
             src/engine/events.c \
             src/engine/init.c \
             src/engine/movement.c \
             src/engine/pixel.c \
             src/engine/player.c \
             src/engine/projection.c \
             src/engine/raycast.c \
             src/engine/render.c \
             src/engine/rotation.c \
             src/engine/texture_render.c \
             src/engine/textures.c \
             src/engine/window_events.c

LIBFT = src/libft/libft.a
LIBFT_SRC = src/libft/count_n_h.c \
            src/libft/ft_atoi.c \
            src/libft/ft_bzero.c \
            src/libft/ft_calloc.c \
            src/libft/ft_isalnum.c \
            src/libft/ft_isalpha.c \
            src/libft/ft_isascii.c \
            src/libft/ft_isdigit.c \
            src/libft/ft_isprint.c \
            src/libft/ft_itoa.c \
            src/libft/ft_memchr.c \
            src/libft/ft_memcmp.c \
            src/libft/ft_memcpy.c \
            src/libft/ft_memmove.c \
            src/libft/ft_memset.c \
            src/libft/ft_printf.c \
            src/libft/ft_putchar.c \
            src/libft/ft_putchar_fd.c \
            src/libft/ft_putendl_fd.c \
            src/libft/ft_putnbr.c \
            src/libft/ft_putnbr_fd.c \
            src/libft/ft_putnbr_hc.c \
            src/libft/ft_putnbr_hp.c \
            src/libft/ft_putnbr_hs.c \
            src/libft/ft_putnbr_u.c \
            src/libft/ft_putstr.c \
            src/libft/ft_putstr_fd.c \
            src/libft/ft_split.c \
            src/libft/ft_strchr.c \
            src/libft/ft_strcmp.c \
            src/libft/ft_strdup.c \
            src/libft/ft_striteri.c \
            src/libft/ft_strjoin.c \
            src/libft/ft_strlcat.c \
            src/libft/ft_strlcpy.c \
            src/libft/ft_strlen.c \
            src/libft/ft_strmapi.c \
            src/libft/ft_strncmp.c \
            src/libft/ft_strnstr.c \
            src/libft/ft_strrchr.c \
            src/libft/ft_strtrim.c \
            src/libft/ft_substr.c \
            src/libft/ft_tolower.c \
            src/libft/ft_toupper.c \
            src/libft/get_next_line.c \
            src/libft/get_next_line_utils.c \
            src/libft/n_count.c \
            src/libft/putp.c \
            src/libft/u_count_n.c \
            src/libft/ft_printf.h \
            src/libft/get_next_line.h \
            src/libft/libft.h \
            src/libft/Makefile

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