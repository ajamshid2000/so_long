/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   so_long.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ajamshid <ajamshid@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/04/07 19:00:35 by ajamshid          #+#    #+#             */
/*   Updated: 2024/05/28 17:14:53 by ajamshid         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef SO_LONG_H
# define SO_LONG_H

# include "ft_printf.h"
# include <X11/X.h>
# include <X11/keysym.h>
# include <fcntl.h>
# include <limits.h>
# include <mlx.h>
# include <stdio.h>
# include <stdlib.h>
# include <unistd.h>

typedef struct s_point
{
	int		x;
	int		y;
}			t_point;

typedef struct s_contents
{
	void	*player;
	void	*collectable;
	void	*ground;
	void	*exit;
	void	*wall;
	void	*enemy;
	int		width;
	int		height;
	void	*put_img;

	void	*mlx_ptr;
	void	*win_ptr;

	char	*map_adress;
	char	**map;
	int		map_type;
	int		fd;
	void	*map_file_read;
	int		pos_x;
	int		pos_y;

	int		p_count;
	int		c_count;
	int		e_count;
	int		extra_count;

	size_t	map_width;
	size_t	map_height;
	int		i;
	int		j;
	int		moves;

	t_point	size;
	t_point	begin;
	int		c_found;
	int		e_found;
	char	**map_temp_to_ckeck;
}			t_contents;

int			move_right(t_contents *data);
int			move_up(t_contents *data);
int			move_left(t_contents *data);
int			move_down(t_contents *data);
int			read_map(t_contents *data);
int			check_if_map_exists(int argc, char **argv, t_contents *data);
int			check_map(t_contents *data);
int			map_not_closed_or_rectangular_err(t_contents *data, int i);
int			check_map_contents(t_contents *data);
int			set_i_j(t_contents *data);
int			set_values(t_contents *data);
int			map_not_closed_err(t_contents *data);
int			manage_errors(t_contents *data);
int			clean_exit(t_contents *data);
int			destroy_img_and_clean_exit(t_contents *data);
char		*ft_itoa(int n);
char		**ft_split(char const *s, char c);
char		*ft_strdup(const char *s);
char		*ft_strjoin(char const *s1, char const *s2);
size_t		ft_strlen(const char *s);
char		*ft_substr(char const *s, unsigned int start, size_t len);
int			ft_strncmp(const char *s1, const char *s2, size_t n);
int			content_counter(t_contents *data);
int			content_counter_bonus(t_contents *data);
void		find(char **tab, t_point size, t_point cur, t_contents *data);

#endif
