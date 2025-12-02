// Implementación mínima que abre una ventana usando MiniLibX
#include "CUB3D.h"
#include <stdio.h>
#include <stdlib.h>
#include <mlx.h>

#define KEY_ESC 65307

static void app_init_defaults(t_app *app)
{
    app->mlx = NULL;
    app->win = NULL;
    app->width = 800;
    app->height = 600;
    app->title = "cub3d";
}

int on_destroy(t_app *app)
{
    if (app && app->mlx && app->win)
        mlx_destroy_window(app->mlx, app->win);
    exit(0);
    return 0;
}

int on_key_press(int keycode, t_app *app)
{
    (void)app;
    if (keycode == KEY_ESC)
        on_destroy(app);
    return 0;
}

int cub3d_run(int argc, char **argv)
{
    (void)argc;
    (void)argv;

    t_app app;
    app_init_defaults(&app);

    app.mlx = mlx_init();
    if (!app.mlx)
    {
        fprintf(stderr, "Error: mlx_init falló\n");
        return 1;
    }

    app.win = mlx_new_window(app.mlx, app.width, app.height, (char *)app.title);
    if (!app.win)
    {
        fprintf(stderr, "Error: mlx_new_window falló\n");
        return 1;
    }

    // Texto de bienvenida
    mlx_string_put(app.mlx, app.win, 20, 20, 0xFFFFFF, "Hola desde cub3d (ESC para salir)");

    // Hooks: cerrar ventana y pulsación de teclas
    mlx_hook(app.win, 17, 0, (int (*)(void *))on_destroy, &app); // DestroyNotify
    mlx_hook(app.win, 2, 1L << 0, (int (*)(int, void *))on_key_press, &app); // KeyPress

    mlx_loop(app.mlx);
    return 0;
}

int main(int argc, char **argv)
{
    return cub3d_run(argc, argv);
}
