/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   clean_exit_etc.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ajamshid <ajamshid@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/04/11 13:55:39 by ajamshid          #+#    #+#             */
/*   Updated: 2024/06/01 15:53:59 by ajamshid         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

int	clean_exit(t_contents *data)
{
	int	j;

	j = 0;
	while (data->map[j] != NULL)
	{
		free(data->map[j]);
		j++;
	}
	j = 0;
	while (data->map_temp_to_ckeck && data->map_temp_to_ckeck[j] != NULL)
	{
		free(data->map_temp_to_ckeck[j]);
		j++;
	}
	if (data->map_temp_to_ckeck)
		free(data->map_temp_to_ckeck);
	free(data->map);
	exit(0);
	return (0);
}

int	destroy_img_and_clean_exit(t_contents *data)
{
	mlx_destroy_image(data->mlx_ptr, data->player);
	mlx_destroy_image(data->mlx_ptr, data->collectable);
	mlx_destroy_image(data->mlx_ptr, data->exit);
	mlx_destroy_image(data->mlx_ptr, data->ground);
	mlx_destroy_image(data->mlx_ptr, data->wall);
	if (data->map_type != 1 && data->enemy)
		mlx_destroy_image(data->mlx_ptr, data->enemy);
	mlx_destroy_window(data->mlx_ptr, data->win_ptr);
	mlx_destroy_display(data->mlx_ptr);
	free(data->mlx_ptr);
	clean_exit(data);
	return (0);
}

int	ft_strncmp(const char *s1, const char *s2, size_t n)
{
	unsigned int	i;

	i = 0;
	if (n == 0)
		return (0);
	while (i < n - 1 && (s1[i] == s2[i] && s1[i] != '\0'))
		i++;
	return (s1[i] - s2[i]);
}

int	content_counter(t_contents *data)
{
	if (data->map[data->i][data->j] == 'P')
	{
		data->begin.x = data->i;
		data->begin.y = data->j;
		data->pos_x = data->j;
		data->pos_y = data->i;
		data->p_count += 1;
	}
	if (data->map[data->i][data->j] == 'C')
		data->c_count += 1;
	if (data->map[data->i][data->j] == 'E')
		data->e_count += 1;
	if ((data->map[data->i][data->j] != '0')
		&& (data->map[data->i][data->j] != '1')
		&& (data->map[data->i][data->j] != '\n')
		&& (data->map[data->i][data->j] != 'P')
		&& (data->map[data->i][data->j] != 'E')
		&& (data->map[data->i][data->j] != 'C'))
		data->extra_count = 1;
	return (0);
}

int	content_counter_bonus(t_contents *data)
{
	if (data->map[data->i][data->j] == 'P')
	{
		data->begin.x = data->j;
		data->begin.y = data->i;
		data->pos_x = data->j;
		data->pos_y = data->i;
		data->p_count += 1;
	}
	if (data->map[data->i][data->j] == 'C')
		data->c_count += 1;
	if (data->map[data->i][data->j] == 'E')
	{
		data->e_count += 1;
	}
	if ((data->map[data->i][data->j] != '0')
		&& (data->map[data->i][data->j] != '1')
		&& (data->map[data->i][data->j] != '\n')
		&& (data->map[data->i][data->j] != 'P')
		&& (data->map[data->i][data->j] != 'E')
		&& (data->map[data->i][data->j] != 'C')
		&& (data->map[data->i][data->j] != 'X'))
		data->extra_count += 1;
	return (0);
}
