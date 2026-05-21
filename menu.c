#include "menu.h"
#include "render.h"
#include "GBT/gbt.h"


void dibujarBoton(
    int x,
    int y,
    int ancho,
    int alto,
    uint8_t color)
{
    for (int i = 0; i < ancho; i++)
    {
        for (int j = 0; j < alto; j++)
        {
            gbt_dibujar_pixel(
                x + i,
                y + j,
                color
            );
        }
    }
}

int mostrarMenu()
{
    int opcion = 0;

    while (opcion == 0)
    {
        gbt_procesar_entrada();

        gbt_borrar_backbuffer(0);

        // BOTON PLAY
dibujarBoton(
    80,
    100,
    180,
    40,
    10
);

dibujarTexto(
    95,
    110,
    "1 EMPEZAR",
    15
);


// BOTON LOAD
dibujarBoton(
    80,
    180,
    180,
    40,
    12
);

dibujarTexto(
    95,
    190,
    "2 CARGAR",
    15
);

        gbt_volcar_backbuffer();

        // tecla 1 = nueva partida
        if (gbt_tecla_presionada(GBTK_1))
        {
            opcion = 1;
        }

        // tecla 2 = cargar
        if (gbt_tecla_presionada(GBTK_2))
        {
            opcion = 2;
        }

        gbt_esperar(16);
    }

    return opcion;
}
