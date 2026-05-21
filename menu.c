#include "menu.h"
#include "GBT/gbt.h"

void mostrarMenu()
{
    gbt_borrar_backbuffer(0);

    // después dibujar texto

    gbt_volcar_backbuffer();
}
