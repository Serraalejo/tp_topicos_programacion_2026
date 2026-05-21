#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "GBT/gbt.h"

#include "tablero.h"
#include "tetromino.h"
#include "render.h"
#include "juego.h"
#include "menu.h"
#include "save.h"

int main()
{
    srand(time(NULL));

    // iniciar biblioteca
    if (gbt_iniciar() != 0) {
        printf("Error iniciando GBT\n");
        return 1;
    }

    // crear ventana

    if (gbt_crear_ventana("Tetris", 400, 400, 2) != 0)
        {

        printf("Error creando ventana\n");

        return 1;
        }

    // aplicar paleta VGA
    gbt_aplicar_paleta(NULL, 0, GBT_FORMATO_888);

    int opcion = mostrarMenu();

    int** tablero = crearTablero(FILAS, COLUMNAS);

    if (!tablero) return 1;

    Tetromino actual = crearTetrominoAleatorio();

    Tetromino siguiente = crearTetrominoAleatorio();


    int jugando = 1;
    int pausa = 0;
    int score = 0;
    int nivel = 1;

    if (opcion == 2)
    {
    EstadoPartida estado;

    if (cargarPartida(tablero, &estado))
        {
        score = estado.score;
        nivel = estado.nivel;
        actual = estado.actual;
        siguiente = estado.siguiente;
        }
    }

    double velocidad = 0.5;



    tGBT_Temporizador* gravedad = gbt_temporizador_crear(velocidad);

    while (jugando)
        {


    // actualizar teclado/eventos
    gbt_procesar_entrada();


// =========================
// INPUT
// =========================

// pausa

if (gbt_tecla_presionada(GBTK_p))
{
    pausa = !pausa;
}

if (gbt_tecla_presionada(GBTK_r))
{
    reiniciarJuego(tablero, &actual, &siguiente, &score, &nivel);
    velocidad = 0.5;
    gbt_temporizador_destruir(gravedad);

    gravedad = gbt_temporizador_crear(velocidad);
}

// izquierda
if (gbt_tecla_presionada(GBTK_a) ||
    gbt_tecla_presionada(GBTK_IZQUIERDA)) {

    if (esMovimientoValido(
            tablero,
            actual,
            actual.x,
            actual.y - 1,
            FILAS,
            COLUMNAS)) {

        actual.y--;
    }
}


// derecha
if (gbt_tecla_presionada(GBTK_d) ||
    gbt_tecla_presionada(GBTK_DERECHA)) {

    if (esMovimientoValido(
            tablero,
            actual,
            actual.x,
            actual.y + 1,
            FILAS,
            COLUMNAS)) {

        actual.y++;
    }
}


// bajar rápido
if (gbt_tecla_sostenida(GBTK_s) ||
    gbt_tecla_sostenida(GBTK_ABAJO)) {

    if (esMovimientoValido(
            tablero,
            actual,
            actual.x + 1,
            actual.y,
            FILAS,
            COLUMNAS)) {

        actual.x++;
    }
}


// rotar
if (gbt_tecla_presionada(GBTK_w) ||
    gbt_tecla_presionada(GBTK_ARRIBA)) {

    Tetromino copia = actual;

    rotarDerecha(&copia);

    if (esMovimientoValido(
            tablero,
            copia,
            copia.x,
            copia.y,
            FILAS,
            COLUMNAS)) {

        actual = copia;
    }
}


// HARD DROP
if (gbt_tecla_presionada(GBTK_ESPACIO))
{
    while (esMovimientoValido(tablero, actual, actual.x + 1, actual.y, FILAS, COLUMNAS))
    {
        actual.x++;
    }
}


// salir
if (gbt_tecla_presionada(GBTK_ESCAPE) || gbt_tecla_presionada(GBTK_q))
    {
    jugando = 0;
    }

// guardar partida
if (gbt_tecla_presionada(GBTK_k))
{
    EstadoPartida estado;

    estado.score = score;
    estado.nivel = nivel;
    estado.actual = actual;
    estado.siguiente = siguiente;

    guardarPartida(tablero, estado);
}

// cargar partida
if (gbt_tecla_presionada(GBTK_l))
{
    EstadoPartida estado;

    cargarPartida(
        tablero,
        &estado
    );

    score = estado.score;
    nivel = estado.nivel;

    actual = estado.actual;
    siguiente = estado.siguiente;
}



        if (!pausa && gbt_temporizador_consumir(gravedad)) {

    // intentar bajar
    if (esMovimientoValido(
            tablero,
            actual,
            actual.x + 1,
            actual.y,
            FILAS,
            COLUMNAS)) {

        actual.x++;

    } else {

        // fijar pieza
        fijarTetromino(tablero, actual);

        // eliminar líneas
        int lineas = verificarYEliminarFilas(
    tablero,
    FILAS,
    COLUMNAS
);


// score
switch(lineas) {

    case 1:
        score += 100;
        break;

    case 2:
        score += 300;
        break;

    case 3:
        score += 500;
        break;

    case 4:
        score += 800;
        break;
}

// =========================
// NIVEL
// =========================

int nuevoNivel = (score / 500) + 1;


// cambió el nivel
if (nuevoNivel != nivel) {

    nivel = nuevoNivel;

    // aumentar velocidad
    velocidad -= 0.05;

    // límite mínimo
    if (velocidad < 0.1) {
        velocidad = 0.1;
    }

    // recrear temporizador
    gbt_temporizador_destruir(gravedad);

    gravedad =
        gbt_temporizador_crear(velocidad);
}


        // nueva pieza
        actual = siguiente;
        siguiente = crearTetrominoAleatorio();


        // game over
        if (!esMovimientoValido(
                tablero,
                actual,
                actual.x,
                actual.y,
                FILAS,
                COLUMNAS)) {

            jugando = 0;
        }
    }
}



        dibujarTablero(tablero, actual, siguiente, pausa, score, nivel);

        // FPS estable
        gbt_esperar(16);
    }

    gbt_borrar_backbuffer(0);

    dibujarTexto(120, 180, "GAME OVER", 12);

    gbt_volcar_backbuffer();

    gbt_esperar(3000);

    liberarTablero(tablero, FILAS);

    gbt_temporizador_destruir(gravedad);

    gbt_destruir_ventana();
    gbt_cerrar();

    return 0;
}
