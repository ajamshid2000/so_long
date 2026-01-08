/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   set_errors.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ajamshid <ajamshid@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/04/07 18:53:25 by ajamshid          #+#    #+#             */
/*   Updated: 2024/06/01 16:01:04 by ajamshid         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

int	manage_errors(t_contents *data)
{
	int	x;

	x = 0;
	if (data->extra_count == 1)
		x = ft_printf("Error\nthere are unknown pawns on the map\n");
	if (data->p_count > 1 || data->e_count > 1)
		x = ft_printf("Error\nthere are more than one player or exit on map!!\n");
	if (data->p_count == 0)
		x = ft_printf("Error\nthere is no player on map!!\n");
	if (data->c_count == 0)
		x = ft_printf("Error\nthere are no collectables in the map!!\n");
	if (data->e_count == 0)
		x = ft_printf("Error\nthere is no exit on the map!!\n");
	if (x != 0)
		clean_exit(data);
	return (0);
}

int	map_not_closed_or_rectangular_err(t_contents *data, int i)
{
	if (i == 1)
		ft_printf("Error\nthe map is not closed!!\n");
	if (i == 2)
		ft_printf("Error\nthe map is not rectangular\n");
	clean_exit(data);
	return (0);
}

int	set_values(t_contents *data)
{
	data->p_count = 0;
	data->c_count = 0;
	data->e_count = 0;
	data->enemy = 0;
	data->player = 0;
	data->collectable = 0;
	data->exit = 0;
	data->wall = 0;
	data->ground = 0;
	data->moves = 0;
	data->extra_count = 0;
	data->i = 0;
	data->c_found = 0;
	data->e_found = 0;
	return (0);
}

int	set_i_j(t_contents *data)
{
	data->i = -1;
	data->j = 0;
	return (0);
}
