#ifndef CUB3D_H
#define CUB3D_H

#include <stddef.h>

// Adelanto de tipos de MiniLibX para evitar dependencia directa aquí
typedef struct s_app
{
	void *mlx;
	void *win;
	int   width;
	int   height;
	const char *title;
}   t_app;

// Entrada principal del programa
int cub3d_run(int argc, char **argv);

// Hooks
int on_key_press(int keycode, t_app *app);
int on_destroy(t_app *app);

#endif
