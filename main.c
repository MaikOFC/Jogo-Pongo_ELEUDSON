#include "bibtela.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#define X_MAX 24
#define Y_MAX 80
#define ALTURA_RAQUETE 4
#define PONTOS_PARA_VENCER 5

typedef enum {
    MODO_MENU,
    MODO_PARTIDA,
    MODO_VITORIA,
    MODO_SAIR
} EstadoJogo;

static void desenhar_placar(int pontos1, int pontos2, int modo_cpu)
{
    char placar[80];

    ativar_cor(COR_PLACAR);
    if (modo_cpu)
        snprintf(placar, sizeof(placar), " J1 %d  |  CPU x JOGADOR  |  J2 %d ",
                 pontos1, pontos2);
    else
        snprintf(placar, sizeof(placar), " J1 %d  |  2 JOGADORES  |  J2 %d ",
                 pontos1, pontos2);
    xyprint(0, (Y_MAX - (int)strlen(placar)) / 2, placar);
    desativar_cor(COR_PLACAR);
}

static void desenhar_arena(int pontos1, int pontos2, int modo_cpu,
                           int x_r1, int x_r2, int x_b, int y_b)
{
    int i;

    clear_screen();
    desenhar_placar(pontos1, pontos2, modo_cpu);

    ativar_cor(COR_MOLDURA);
    xywindow(1, 0, 23, 79, 2);
    desativar_cor(COR_MOLDURA);

    ativar_cor(COR_REDE);
    for (i = 2; i <= 22; i += 2)
        xyprintch(i, 40, ':');
    desativar_cor(COR_REDE);

    ativar_cor(COR_RAQUETE_1);
    xyvline(3, x_r1, x_r1 + ALTURA_RAQUETE - 1, "#");
    desativar_cor(COR_RAQUETE_1);

    ativar_cor(COR_RAQUETE_2);
    xyvline(76, x_r2, x_r2 + ALTURA_RAQUETE - 1, "#");
    desativar_cor(COR_RAQUETE_2);

    ativar_cor(COR_BOLA);
    xyprintch(x_b, y_b, 'O');
    desativar_cor(COR_BOLA);

    refresh_screen();
}

static void reiniciar_bola(int *x_b, int *y_b, int *vx, int *vy)
{
    *x_b = 12;
    *y_b = 40;
    *vx = (rand() % 2 == 0) ? 1 : -1;
    *vy = (rand() % 2 == 0) ? 1 : -1;
}

static void desenhar_menu(void)
{
    clear_screen();
    ativar_cor(COR_PLACAR);
    xyprint(5, 31, "==== PONG TUI ====");
    desativar_cor(COR_PLACAR);

    ativar_cor(COR_RAQUETE_1);
    xyprint(9, 25, "[1] 1 Jogador contra a CPU");
    desativar_cor(COR_RAQUETE_1);

    ativar_cor(COR_RAQUETE_2);
    xyprint(11, 25, "[2] 2 Jogadores locais");
    desativar_cor(COR_RAQUETE_2);

    xyprint(15, 25, "Jogador 1: W / S");
    xyprint(16, 25, "Jogador 2: I / K ou SETAS");
    xyprint(19, 25, "ESC: sair");
    refresh_screen();
}

static void mostrar_vitoria(int vencedor)
{
    char mensagem[64];

    clear_screen();
    ativar_cor(COR_PLACAR);
    if (vencedor == 1)
        snprintf(mensagem, sizeof(mensagem), "JOGADOR 1 VENCEU!");
    else
        snprintf(mensagem, sizeof(mensagem), "JOGADOR 2 VENCEU!");
    xyprint(9, 31, mensagem);
    desativar_cor(COR_PLACAR);

    xyprint(12, 24, "Deseja iniciar uma nova partida?");
    xyprint(14, 34, "[S] Sim   [N] Nao");
    refresh_screen();
}

int main(void)
{
    EstadoJogo estado = MODO_MENU;
    int modo_cpu = 1;
    int pontos1 = 0;
    int pontos2 = 0;
    int x_r1 = 10;
    int x_r2 = 10;
    int x_b = 12;
    int y_b = 40;
    int vx = 1;
    int vy = 1;
    int delay_us = 50000;
    int cpu_tick = 0;

    srand((unsigned int)time(NULL));
    init_screen(X_MAX, Y_MAX);
    configurar_cores();

    desenhar_menu();

    while (estado != MODO_SAIR) {
        int tecla = ler_tecla();

        if (estado == MODO_MENU) {
            if (tecla == '1') {
                modo_cpu = 1;
                estado = MODO_PARTIDA;
            } else if (tecla == '2') {
                modo_cpu = 0;
                estado = MODO_PARTIDA;
            } else if (tecla == 27) {
                estado = MODO_SAIR;
            }
        } else if (estado == MODO_VITORIA) {
            if (tecla == 's' || tecla == 'S') {
                pontos1 = 0;
                pontos2 = 0;
                x_r1 = 10;
                x_r2 = 10;
                x_r2 = 10;
                delay_us = 50000;
                reiniciar_bola(&x_b, &y_b, &vx, &vy);
                estado = MODO_PARTIDA;
            } else if (tecla == 'n' || tecla == 'N' || tecla == 27) {
                estado = MODO_SAIR;
            }
        } else {
            if (tecla == 'w' || tecla == 'W')
                mover_raquete(&x_r1, -1, ALTURA_RAQUETE, 2, 19);
            if (tecla == 's' || tecla == 'S')
                mover_raquete(&x_r1, 1, ALTURA_RAQUETE, 2, 19);

            if (!modo_cpu) {
                if (tecla == 'i' || tecla == 'I')
                    mover_raquete(&x_r2, -1, ALTURA_RAQUETE, 2, 19);
                if (tecla == 'k' || tecla == 'K')
                    mover_raquete(&x_r2, 1, ALTURA_RAQUETE, 2, 19);
                if (tecla == TECLA_SETAR_CIMA)
                    mover_raquete(&x_r2, -1, ALTURA_RAQUETE, 2, 19);
                if (tecla == TECLA_SETAR_BAIXO)
                    mover_raquete(&x_r2, 1, ALTURA_RAQUETE, 2, 19);
            }

            if (tecla == 27)
                estado = MODO_SAIR;

            if (cpu_tick % 3 == 0 && modo_cpu) {
                if (x_b >= 12 && x_b > x_r2 + 1)
                    mover_raquete(&x_r2, 1, ALTURA_RAQUETE, 2, 19);
                else if (x_b >= 12 && x_b < x_r2 + 2)
                    mover_raquete(&x_r2, -1, ALTURA_RAQUETE, 2, 19);
            }
            cpu_tick++;

            if (cpu_tick % 2 == 0) {
                x_b += vx;
                y_b += vy;

                if (x_b <= 2 || x_b >= 22)
                    vx = -vx;

                if (y_b == 4 && x_b >= x_r1 && x_b <= x_r1 + 3) {
                    vy = -vy;
                    if (delay_us > 20000)
                        delay_us -= 1000;
                }
                if (y_b == 75 && x_b >= x_r2 && x_b <= x_r2 + 3) {
                    vy = -vy;
                    if (delay_us > 20000)
                        delay_us -= 1000;
                }

                if (y_b < 2) {
                    pontos2++;
                    reiniciar_bola(&x_b, &y_b, &vx, &vy);
                    delay_us = 50000;
                } else if (y_b > 77) {
                    pontos1++;
                    reiniciar_bola(&x_b, &y_b, &vx, &vy);
                    delay_us = 50000;
                }

                if (pontos1 >= PONTOS_PARA_VENCER) {
                    desenhar_arena(pontos1, pontos2, modo_cpu,
                                   x_r1, x_r2, x_b, y_b);
                    mostrar_vitoria(1);
                    estado = MODO_VITORIA;
                } else if (pontos2 >= PONTOS_PARA_VENCER) {
                    desenhar_arena(pontos1, pontos2, modo_cpu,
                                   x_r1, x_r2, x_b, y_b);
                    mostrar_vitoria(2);
                    estado = MODO_VITORIA;
                }
            }

            if (estado == MODO_PARTIDA)
                desenhar_arena(pontos1, pontos2, modo_cpu,
                               x_r1, x_r2, x_b, y_b);
        }

        usleep(delay_us);
    }

    end_screen();
    return 0;
}
