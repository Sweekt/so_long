/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: beroy <beroy@student.42lyon.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/12/11 15:23:59 by beroy             #+#    #+#             */
/*   Updated: 2024/01/17 15:08:37 by beroy            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/so_long.h"

void	mlx_destroyer(t_mlx *mlx)
{
	mlx_destroy_window(mlx->mlx, mlx->win);
	mlx_destroy_display(mlx->mlx);
	free(mlx->mlx);
	ft_splitdestroy(mlx->map_info->map);
}

int	close_win(t_mlx *mlx)
{
	mlx_loop_end(mlx->mlx);
	return (0);
}

int	key_input(int keycode, t_mlx *mlx)
{
	if (keycode == 65307)
		close_win(mlx);
	else if (keycode == 119)
		move_up(mlx->map_info);
	else if (keycode == 97)
		move_left(mlx->map_info);
	else if (keycode == 115)
		move_down(mlx->map_info);
	else if (keycode == 100)
		move_right(mlx->map_info);
	if (!mlx->map_info->ecount)
		close_win(mlx);
	return (0);
}

t_data	*load_tex(void *mlx)
{
	t_data	*img;
	img->img = mlx_xpm_file_to_image(mlx, "assets/player.xpm",
										 &img->img_width, &img->img_height);
	if (img->img == NULL)
		return (NULL);
	img->addr = mlx_get_data_addr(img->img, &img->bits_per_pixel, &img->line_length,
								  &img->endian);
	if (img->addr == NULL)
		return (NULL);

	return (img);
}

int	main(int argc, char **argv)
{
	t_map	map_info;
	t_mlx	mlx;
	t_data	img;

	if (argc != 2)
		return (write(1, "Map Input Error\n", 16), 0);
	map_info.map = map_parser(argv[1]);
	if (map_info.map == NULL)
		return (0);
	map_state_init(&map_info);
	if (map_checker(&map_info) == 1)
		return (write(1, "Invalid Map\n", 12),
			ft_splitdestroy(map_info.map), 0);
	mlx.mlx = mlx_init();
	mlx.win = mlx_new_window(mlx.mlx,
			map_info.mapw * 32, map_info.maph * 32, "So loooooong");
	mlx.map_info = &map_info;
	mlx.img = &img;
	mlx.player = load_tex(mlx.mlx);
	mlx_hook(mlx.win, 17, 1L << 0, close_win, &mlx);
	mlx_hook(mlx.win, 2, 1L << 0, key_input, &mlx);
	mlx_loop_hook(mlx.mlx, map_gen, &mlx);
	mlx_loop(mlx.mlx);
	mlx_destroyer(&mlx);
	return (0);
}
