/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_render.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ajamshid <ajamshid@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/04/07 18:52:51 by ajamshid          #+#    #+#             */
/*   Updated: 2024/06/01 16:01:30 by ajamshid         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

int	check_map_contents(t_contents *data)
{
	while (data->map[data->i])
	{
		data->j = 0;
		while (data->map[data->i][data->j])
		{
			if (data->map_type == 1)
				content_counter(data);
			else
				content_counter_bonus(data);
			data->j++;
		}
		data->i++;
	}
	manage_errors(data);
	return (0);
}

int	check_if_map_is_closed(t_contents *data)
{
	set_i_j(data);
	while (data->map[++data->i])
	{
		if (data->map[data->i][0] != '1' || data->map[data->i][data->map_width
			- 1] != '1')
			map_not_closed_or_rectangular_err(data, 1);
	}
	data->map_height = data->i;
	data->size.y = data->i - 1;
	while (data->map[data->i - 1][data->j])
	{
		if (data->map[data->i - 1][data->j] != '1')
			map_not_closed_or_rectangular_err(data, 1);
		data->j++;
		if (!data->map[data->i - 1][data->j] && data->i != 1)
		{
			data->i = 1;
			data->j = 0;
		}
	}
	return (0);
}

int	check_map(t_contents *data)
{
	int	i;

	i = 0;
	data->map_width = ft_strlen(data->map[0]);
	data->size.x = data->map_width - 1;
	while (data->map[i] && ft_strlen(data->map[i]) != 0)
	{
		if (data->map_width != ft_strlen(data->map[i]))
			map_not_closed_or_rectangular_err(data, 2);
		i++;
	}
	check_if_map_is_closed(data);
	check_map_contents(data);
	find(data->map_temp_to_ckeck, data->size, data->begin, data);
	if (data->e_found != data->e_count || data->c_found != data->c_count)
	{
		ft_printf("Error\nthere is no possible way to win the game\n");
		clean_exit(data);
	}
	return (0);
}

int	check_if_map_exists(int argc, char **argv, t_contents *data)
{
	int		i;
	char	*map_address_temp;

	if (argc != 2)
	{
		ft_printf("Error\nwrong numer of arguments\n");
		return (0);
	}
	if (ft_strncmp(argv[0], "./so_long_bonus", 14))
		data->map_type = 1;
	else
		data->map_type = 0;
	if (!ft_strncmp(argv[1], "./maps/", 5))
		map_address_temp = ft_strdup("\0\0");
	else
		map_address_temp = ft_strdup("./maps/");
	data->map_adress = ft_strjoin(map_address_temp, argv[1]);
	free(map_address_temp);
	i = read_map(data);
	free(data->map_adress);
	if (i)
		set_values(data);
	return (i);
}

int	read_map(t_contents *data)
{
	char	map_file_read[1024];
	int		i;

	data->height = 50;
	data->width = 50;
	data->fd = open(data->map_adress, O_RDONLY);
	if (data->fd == -1)
	{
		ft_printf("Error\ncould not open the map file!!\n");
		return (0);
	}
	i = read(data->fd, map_file_read, 1023);
	if (i == -1 || i == 0)
	{
		ft_printf("Error\nthe map is empty or there was an error reading it!\n");
		return (0);
	}
	map_file_read[i] = '\0';
	data->map = ft_split(map_file_read, '\n');
	data->map_temp_to_ckeck = ft_split(map_file_read, '\n');
	close(data->fd);
	return (1);
}
