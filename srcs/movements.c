/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   movements.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ajamshid <ajamshid@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/03/28 14:21:40 by ajamshid          #+#    #+#             */
/*   Updated: 2024/06/01 16:02:16 by ajamshid         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

int	move_right(t_contents *data)
{
	if (data->map[data->pos_y][data->pos_x + 1] == '1')
		return (0);
	if (data->c_count != 0 && data->map[data->pos_y][data->pos_x + 1] == 'E')
		return (0);
	if (data->c_count == 0 && data->map[data->pos_y][data->pos_x + 1] == 'E')
	{
		ft_printf("CONGRATS, you won the game in %i moves!!!\n", data->moves);
		destroy_img_and_clean_exit(data);
	}
	if (data->map[data->pos_y][data->pos_x + 1] == 'X')
	{
		ft_printf("YOU LOSE: you touched an enemy!!\n");
		destroy_img_and_clean_exit(data);
	}
	if (data->map[data->pos_y][data->pos_x + 1] == 'C')
		data->c_count -= 1;
	data->moves++;
	if (data->map_type == 1)
		ft_printf("%i\n", data->moves);
	data->map[data->pos_y][data->pos_x] = '0';
	data->pos_x += 1;
	data->map[data->pos_y][data->pos_x] = 'P';
	return (0);
}

int	move_up(t_contents *data)
{
	if (data->map[data->pos_y - 1][data->pos_x] == '1')
		return (0);
	if (data->c_count != 0 && data->map[data->pos_y - 1][data->pos_x] == 'E')
		return (0);
	if (data->c_count == 0 && data->map[data->pos_y - 1][data->pos_x] == 'E')
	{
		ft_printf("CONGRATS, you won the game in %i moves!!!\n", data->moves);
		destroy_img_and_clean_exit(data);
	}
	if (data->map[data->pos_y - 1][data->pos_x] == 'X')
	{
		ft_printf("YOU LOSE THE GAME: you touched an enemy!!\n");
		destroy_img_and_clean_exit(data);
	}
	if (data->map[data->pos_y - 1][data->pos_x] == 'C')
		data->c_count -= 1;
	data->moves++;
	if (data->map_type == 1)
		ft_printf("%i\n", data->moves);
	data->map[data->pos_y][data->pos_x] = '0';
	data->pos_y -= 1;
	data->map[data->pos_y][data->pos_x] = 'P';
	return (0);
}

int	move_left(t_contents *data)
{
	if (data->map[data->pos_y][data->pos_x - 1] == '1')
		return (0);
	if (data->c_count != 0 && data->map[data->pos_y][data->pos_x - 1] == 'E')
		return (0);
	if (data->c_count == 0 && data->map[data->pos_y][data->pos_x - 1] == 'E')
	{
		ft_printf("CONGRATS, you won the game in %i moves!!!\n", data->moves);
		destroy_img_and_clean_exit(data);
	}
	if (data->map[data->pos_y][data->pos_x - 1] == 'X')
	{
		ft_printf("YOU LOSE THE GAME: you touched an enemy!!\n");
		destroy_img_and_clean_exit(data);
	}
	if (data->map[data->pos_y][data->pos_x - 1] == 'C')
		data->c_count -= 1;
	data->moves++;
	if (data->map_type == 1)
		ft_printf("%i\n", data->moves);
	data->map[data->pos_y][data->pos_x] = '0';
	data->pos_x -= 1;
	data->map[data->pos_y][data->pos_x] = 'P';
	return (0);
}

int	move_down(t_contents *data)
{
	if (data->map[data->pos_y + 1][data->pos_x] == '1')
		return (0);
	if (data->c_count != 0 && data->map[data->pos_y + 1][data->pos_x] == 'E')
		return (0);
	if (data->c_count == 0 && data->map[data->pos_y + 1][data->pos_x] == 'E')
	{
		ft_printf("CONGRATS, you won the game in %i moves!!!\n", data->moves);
		destroy_img_and_clean_exit(data);
	}
	if (data->map[data->pos_y + 1][data->pos_x] == 'X')
	{
		ft_printf("YOU LOSE THE GAME: you touched an enemy!!\n");
		destroy_img_and_clean_exit(data);
	}
	if (data->map[data->pos_y + 1][data->pos_x] == 'C')
		data->c_count -= 1;
	data->moves++;
	if (data->map_type == 1)
		ft_printf("%i\n", data->moves);
	data->map[data->pos_y][data->pos_x] = '0';
	data->pos_y += 1;
	data->map[data->pos_y][data->pos_x] = 'P';
	return (0);
}

void	find(char **tab, t_point size, t_point cur, t_contents *data)
{
	if (cur.y < 0 || cur.y >= size.y || cur.x < 0 || cur.x >= size.x
		|| tab[cur.y][cur.x] == '1')
		return ;
	if (tab[cur.y][cur.x] == 'E')
	{
		data->e_found = 1;
		return ;
	}
	if (tab[cur.y][cur.x] == 'C')
		data->c_found++;
	tab[cur.y][cur.x] = '1';
	find(tab, size, (t_point){cur.x - 1, cur.y}, data);
	find(tab, size, (t_point){cur.x + 1, cur.y}, data);
	find(tab, size, (t_point){cur.x, cur.y - 1}, data);
	find(tab, size, (t_point){cur.x, cur.y + 1}, data);
}
