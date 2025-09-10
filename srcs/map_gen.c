/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_gen.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: beroy <marvin@42.fr>                       +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/01/09 14:17:59 by beroy             #+#    #+#             */
/*   Updated: 2024/02/12 12:29:49 by beroy            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/so_long.h"

int	px_color(t_data *img, int y, int x)
{
	if (x >= 0 && x < img->width && y >= 0 && y < img->height)
		return (*(int *)(img->addr + (img->line_length * y) + (x * img->bits_per_pixel / 8)));
	return (0x0);
}

void	img_pix_put(t_data *img, int x, int y, int color)
{
	char	*pixel;

	pixel = img->addr + (y * img->line_length + x * (img->bits_per_pixel / 8));
	*(int *)pixel = color;
}

void	draw_player(t_mlx *mlx, t_data *img, int x, int y)
{
	int	i;
	int	j;
	int px;

	i = 0;
	while (i <= img->img_width)
	{
		j = 0;
		while (j <= img->img_height)
		{
			px = px_color(mlx->player, i, j);
			if (px != 0x0)
				img_pix_put(img, x * 32 + i, y * 32 + j, px);
			j++;
		}
		i++;
	}
}

void	asset_put(t_mlx *mlx, char c, t_data *img)
{
	if (c == '1')
		img->img = mlx_xpm_file_to_image(mlx->mlx,
				"assets/wall.xpm", &img->img_width, &img->img_height);
	if (c == '0' )
		img->img = mlx_xpm_file_to_image(mlx->mlx,
				"assets/background.xpm", &img->img_width, &img->img_height);
	if (c == 'C')
		img->img = mlx_xpm_file_to_image(mlx->mlx,
				"assets/loot.xpm", &img->img_width, &img->img_height);
	if (c == 'P')
		img->img = mlx_xpm_file_to_image(mlx->mlx,
				"assets/player.xpm", &img->img_width, &img->img_height);
	if (c == 'E' && mlx->map_info->ccount != 0)
		img->img = mlx_xpm_file_to_image(mlx->mlx,
				"assets/exit.xpm", &img->img_width, &img->img_height);
	if (c == 'E' && mlx->map_info->ccount == 0)
		img->img = mlx_xpm_file_to_image(mlx->mlx,
				"assets/exit_o.xpm", &img->img_width, &img->img_height);
}

void	step_display(t_mlx *mlx, t_data *img)
{
	char	*tmp;

	img->img = mlx_xpm_file_to_image(mlx->mlx,
			"assets/move_frame.xpm", &img->img_width, &img->img_height);
	mlx_put_image_to_window(mlx->mlx, mlx->win, img->img, 0, 0);
	mlx_destroy_image(mlx->mlx, img->img);
	mlx_string_put(mlx->mlx, mlx->win, 4, 11, 0xFFFFFFFF, "moves :");
	tmp = ft_itoa(mlx->map_info->moves);
	if (tmp == NULL)
	{
		mlx_destroyer(mlx);
		exit(0);
	}
	mlx_string_put(mlx->mlx, mlx->win,
		50, 12, 0xFFFFFFFF, tmp);
	free(tmp);
}

int	map_gen(t_mlx *mlx)
{
	size_t	w;
	size_t	h;

	h = 0;
	w = 2;
	while (h < mlx->map_info->maph)
	{
		while (w < mlx->map_info->mapw)
		{
			asset_put(mlx, mlx->map_info->map[h][w], mlx->img);
			mlx_put_image_to_window(mlx->mlx, mlx->win,
				mlx->img->img, w * 32, h * 32);
			mlx_destroy_image(mlx->mlx, mlx->img->img);
			w++;
		}
		h++;
		w = 0;
	}
	step_display(mlx, mlx->img);
	return (0);
}
