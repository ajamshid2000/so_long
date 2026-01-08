NAME = so_long
BONUS_NAME = so_long_bonus
CFLAGS = -Wall -Wextra -Werror
MLXFLAGS = -L ./minilibx-linux -lmlx -lXext -lX11
INCLUDES = -I ./minilibx-linux -I ./libftprintf -I includes
LIB = ./libftprintf/libftprintf.a
SRCS = srcs/so_long.c srcs/movements.c srcs/set_errors.c srcs/map_render.c srcs/ft_itoa.c srcs/ft_split.c srcs/ft_strjoin.c srcs/clean_exit_etc.c
OBJS = $(SRCS:.c=.o)
BSRCS = srcs/bonus.c srcs/movements.c srcs/set_errors.c srcs/map_render.c srcs/ft_itoa.c srcs/ft_split.c srcs/ft_strjoin.c srcs/clean_exit_etc.c
BOBJS = $(BSRCS:.c=.o)

all: minilibx-linux $(NAME)

bonus: minilibx-linux $(BONUS_NAME)

minilibx-linux:
	git clone https://github.com/42paris/minilibx-linux.git
	@make -s -C ./minilibx-linux

$(NAME): $(OBJS)
	@make -s -C ./libftprintf
	cc $(CFLAGS) $(OBJS) $(LIB) $(MLXFLAGS) -o $(NAME)

$(BONUS_NAME): $(BOBJS)
	@make -s -C ./libftprintf
	cc $(CFLAGS) $(BOBJS) $(LIB) $(MLXFLAGS) -o $(BONUS_NAME)

%.o: %.c
	cc $(CFLAGS) $(INCLUDES) -c $< -o $@

clean:
	rm -f $(OBJS)
	rm -f $(BOBJS)
	@make -s -C ./libftprintf clean

fclean: clean
	rm -f $(NAME)
	rm -f $(BONUS_NAME)
	rm -rf minilibx-linux
	@make -s -C ./libftprintf fclean

re: fclean all

.PHONY: all bonus clean fclean re
