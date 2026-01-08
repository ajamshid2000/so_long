/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   so_long.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ajamshid <ajamshid@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/03/25 12:48:12 by ajamshid          #+#    #+#             */
/*   Updated: 2024/05/28 11:19:02 by ajamshid         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

int	key_event(int keysym, t_contents *data)
{
	if (keysym == 65307)
		destroy_img_and_clean_exit(data);
	else if (keysym == 100)
		move_right(data);
	else if (keysym == 119)
		move_up(data);
	else if (keysym == 97)
		move_left(data);
	else if (keysym == 115)
		move_down(data);
	return (0);
}

int	refresh_output(t_contents *data)
{
	set_i_j(data);
	while (data->map[++data->i])
	{
		data->j = 0;
		while (data->map[data->i][data->j])
		{
			if (data->map[data->i][data->j] == 'P')
				data->put_img = data->player;
			if (data->map[data->i][data->j] == '1')
				data->put_img = data->wall;
			if (data->map[data->i][data->j] == '0')
				data->put_img = data->ground;
			if (data->map[data->i][data->j] == 'C')
				data->put_img = data->collectable;
			if (data->map[data->i][data->j] == 'E')
				data->put_img = data->exit;
			mlx_put_image_to_window(data->mlx_ptr, data->win_ptr, data->put_img,
				data->j * data->width, data->i * data->height);
			data->j++;
		}
	}
	return (0);
}

int	convert_xpm_to_mlx_image(t_contents *data)
{
	data->player = mlx_xpm_file_to_image(data->mlx_ptr,
			"./textures/2.rabbit.front.xpm", &data->width, &data->height);
	data->exit = mlx_xpm_file_to_image(data->mlx_ptr, "./textures/2.hole.xpm",
			&data->width, &data->height);
	data->collectable = mlx_xpm_file_to_image(data->mlx_ptr,
			"./textures/2.carrot.xpm", &data->width, &data->height);
	data->wall = mlx_xpm_file_to_image(data->mlx_ptr, "./textures/2.wall.xpm",
			&data->width, &data->height);
	data->ground = mlx_xpm_file_to_image(data->mlx_ptr,
			"./textures/2.grass.xpm", &data->width, &data->height);
	return (0);
}

int	main(int argc, char *argv[])
{
	t_contents	data;

	if (check_if_map_exists(argc, argv, &data) == 0)
		return (0);
	check_map(&data);
	data.mlx_ptr = mlx_init();
	data.win_ptr = mlx_new_window(data.mlx_ptr, data.map_width * data.width,
			data.map_height * data.height, "so_long");
	mlx_hook(data.win_ptr, KeyPress, KeyPressMask, key_event, &data);
	mlx_hook(data.win_ptr, 17, 0, destroy_img_and_clean_exit, &data);
	convert_xpm_to_mlx_image(&data);
	mlx_loop_hook(data.mlx_ptr, refresh_output, &data);
	mlx_loop(data.mlx_ptr);
	return (0);
}
