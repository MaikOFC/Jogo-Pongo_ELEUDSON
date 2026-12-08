#include "bibtela.h"

/* Bibliotecas da linguagem C usadas para formatar texto, gerar números
 * pseudoaleatórios, manipular strings e consultar o horário do sistema. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
/* usleep() pausa brevemente o programa entre as atualizações do jogo. */
#include <unistd.h>

/* Dimensões do terminal usadas para posicionar todos os elementos.
 * A primeira coordenada representa a linha (eixo vertical); a segunda,
 * a coluna (eixo horizontal), conforme a convenção do ncurses. */
#define X_MAX 24
#define Y_MAX 80

/* Quantidade de linhas ocupadas por cada raquete e pontuação necessária
 * para encerrar a partida com um vencedor. */
#define ALTURA_RAQUETE 4
#define PONTOS_PARA_VENCER 5

/* Estados possíveis do fluxo principal. Usar nomes em vez de números
 * facilita entender em que tela ou etapa a partida se encontra. */
typedef enum {
    MODO_MENU,     /* Aguardando a escolha do modo de jogo. */
    MODO_PARTIDA,  /* Executando uma partida e recebendo comandos. */
    MODO_VITORIA,  /* Exibindo o vencedor e aguardando uma decisão. */
    MODO_SAIR      /* Encerra o laço principal e restaura o terminal. */
} EstadoJogo;

/* Monta e desenha o placar centralizado na parte superior da tela.
 * pontos1/pontos2 são as pontuações atuais; modo_cpu escolhe o texto
 * que identifica o adversário do jogador 2. */
static void desenhar_placar(int pontos1, int pontos2, int modo_cpu)
{
    /* Buffer local que recebe o texto formatado do placar. */
    char placar[80];

    /* Ativa a cor associada ao placar antes de escrever seu conteúdo. */
    ativar_cor(COR_PLACAR);
    if (modo_cpu)
        /* snprintf limita a escrita ao tamanho do buffer, evitando
         * ultrapassar o espaço reservado para a mensagem. */
        snprintf(placar, sizeof(placar), " J1 %d  |  CPU x JOGADOR  |  J2 %d ",
                 pontos1, pontos2);
    else
        snprintf(placar, sizeof(placar), " J1 %d  |  2 JOGADORES  |  J2 %d ",
                 pontos1, pontos2);
    /* strlen mede a mensagem já formatada; a fórmula calcula a coluna
     * inicial que a deixa aproximadamente centralizada em Y_MAX colunas. */
    xyprint(0, (Y_MAX - (int)strlen(placar)) / 2, placar);
    /* Desativa somente o par de cor usado pelo placar. */
    desativar_cor(COR_PLACAR);
}

/* Redesenha toda a arena a partir do estado atual do jogo. Coordenadas
 * x indicam linhas e coordenadas y indicam colunas: isso vale para as
 * raquetes e para a bola nesta implementação. */
static void desenhar_arena(int pontos1, int pontos2, int modo_cpu,
                           int x_r1, int x_r2, int x_b, int y_b)
{
    /* Índice usado para desenhar os segmentos alternados da rede. */
    int i;

    /* Apaga o quadro anterior e desenha primeiro o placar. */
    clear_screen();
    desenhar_placar(pontos1, pontos2, modo_cpu);

    /* Desenha o contorno retangular da área de jogo com sua cor própria. */
    ativar_cor(COR_MOLDURA);
    xywindow(1, 0, 23, 79, 2);
    desativar_cor(COR_MOLDURA);

    /* A rede é representada por dois-pontos espaçados verticalmente,
     * formando uma linha tracejada no meio do campo. */
    ativar_cor(COR_REDE);
    for (i = 2; i <= 22; i += 2)
        xyprintch(i, 40, ':');
    desativar_cor(COR_REDE);

    /* Cada raquete é uma linha vertical de ALTURA_RAQUETE caracteres.
     * A primeira fica perto da borda esquerda; a segunda, da direita. */
    ativar_cor(COR_RAQUETE_1);
    xyvline(3, x_r1, x_r1 + ALTURA_RAQUETE - 1, "#");
    desativar_cor(COR_RAQUETE_1);

    ativar_cor(COR_RAQUETE_2);
    xyvline(76, x_r2, x_r2 + ALTURA_RAQUETE - 1, "#");
    desativar_cor(COR_RAQUETE_2);

    /* Desenha a bola na posição atual, após os elementos do campo. */
    ativar_cor(COR_BOLA);
    xyprintch(x_b, y_b, 'O');
    desativar_cor(COR_BOLA);

    /* Envia as alterações acumuladas para o terminal de uma só vez,
     * reduzindo cintilação e evitando atualização parcial do quadro. */
    refresh_screen();
}

/* Coloca a bola no centro e escolhe aleatoriamente a direção inicial
 * horizontal e vertical. Os parâmetros são ponteiros para que a função
 * atualize as variáveis pertencentes ao chamador. */
static void reiniciar_bola(int *x_b, int *y_b, int *vx, int *vy)
{
    /* Centro aproximado da arena (linha 12, coluna 40). */
    *x_b = 12;
    *y_b = 40;
    /* rand() % 2 produz 0 ou 1; os dois resultados escolhem sentidos
     * opostos para cada eixo. */
    *vx = (rand() % 2 == 0) ? 1 : -1;
    *vy = (rand() % 2 == 0) ? 1 : -1;
}

/* Limpa a tela e mostra as opções e os comandos disponíveis no menu. */
static void desenhar_menu(void)
{
    clear_screen();
    /* Título do jogo. */
    ativar_cor(COR_PLACAR);
    xyprint(5, 31, "==== PONG TUI ====");
    desativar_cor(COR_PLACAR);

    /* Opções de modo: um jogador contra a CPU ou dois jogadores locais. */
    ativar_cor(COR_RAQUETE_1);
    xyprint(9, 25, "[1] 1 Jogador contra a CPU");
    desativar_cor(COR_RAQUETE_1);

    ativar_cor(COR_RAQUETE_2);
    xyprint(11, 25, "[2] 2 Jogadores locais");
    desativar_cor(COR_RAQUETE_2);

    /* Instruções dos controles, posicionadas abaixo das opções. */
    xyprint(15, 25, "Jogador 1: W / S");
    xyprint(16, 25, "Jogador 2: I / K ou SETAS");
    xyprint(19, 25, "ESC: sair");
    /* Torna o menu recém-desenhado visível. */
    refresh_screen();
}

/* Mostra a mensagem do jogador vencedor e pergunta se uma nova partida
 * deve começar. O argumento vencedor vale 1 ou 2. */
static void mostrar_vitoria(int vencedor)
{
    /* Buffer para guardar a mensagem correspondente ao vencedor. */
    char mensagem[64];

    clear_screen();
    ativar_cor(COR_PLACAR);
    /* Seleciona o texto sem precisar de duas rotinas de desenho. */
    if (vencedor == 1)
        snprintf(mensagem, sizeof(mensagem), "JOGADOR 1 VENCEU!");
    else
        snprintf(mensagem, sizeof(mensagem), "JOGADOR 2 VENCEU!");
    xyprint(9, 31, mensagem);
    desativar_cor(COR_PLACAR);

    /* Opções aceitas são interpretadas no laço principal. */
    xyprint(12, 24, "Deseja iniciar uma nova partida?");
    xyprint(14, 34, "[S] Sim   [N] Nao");
    refresh_screen();
}

/* Ponto de entrada: inicializa estado e tela, executa o loop de eventos
 * e, ao sair, devolve o controle do terminal ao sistema. */
int main(void)
{
    /* O jogo começa no menu e, por padrão, oferece o modo contra CPU. */
    EstadoJogo estado = MODO_MENU;
    int modo_cpu = 1;

    /* Pontuação inicial dos dois lados. */
    int pontos1 = 0;
    int pontos2 = 0;

    /* Posições iniciais: raquetes próximas ao meio e bola no centro. */
    int x_r1 = 10;
    int x_r2 = 10;
    int x_b = 12;
    int y_b = 40;

    /* Velocidade da bola por atualização: +1 ou -1 em cada eixo. */
    int vx = 1;
    int vy = 1;

    /* Intervalo de pausa em microssegundos. Ele diminui quando a bola
     * rebate nas raquetes, acelerando gradualmente a partida. */
    int delay_us = 50000;

    /* Contador de ciclos usado para limitar a frequência do movimento
     * da CPU e da bola sem depender do tempo de execução do desenho. */
    int cpu_tick = 0;

    /* Inicializa o gerador pseudoaleatório com a hora atual para que
     * as direções após reinícios variem entre execuções. */
    srand((unsigned int)time(NULL));

    /* Configura o terminal em modo de jogo e registra os pares de cor. */
    init_screen(X_MAX, Y_MAX);
    configurar_cores();

    /* Primeiro quadro visível: o menu inicial. */
    desenhar_menu();

    /* O jogo só termina quando alguma ação muda o estado para MODO_SAIR. */
    while (estado != MODO_SAIR) {
        /* A leitura não bloqueia: quando nenhuma tecla foi pressionada,
         * ler_tecla retorna zero, permitindo que o jogo continue fluindo. */
        int tecla = ler_tecla();

        /* Estado do menu: seleciona modo ou encerra com ESC. */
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
        /* Estado de vitória: começa uma nova partida ou encerra. */
        } else if (estado == MODO_VITORIA) {
            if (tecla == 's' || tecla == 'S') {
                /* Reinicia pontuação e posições antes de retornar ao jogo. */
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
        /* Qualquer outro estado ativo é tratado como uma partida. */
        } else {
            /* Controles do jogador 1: W sobe e S desce sua raquete.
             * mover_raquete recebe o sentido e os limites permitidos. */
            if (tecla == 'w' || tecla == 'W')
                mover_raquete(&x_r1, -1, ALTURA_RAQUETE, 2, 19);
            if (tecla == 's' || tecla == 'S')
                mover_raquete(&x_r1, 1, ALTURA_RAQUETE, 2, 19);

            /* No modo local, jogador 2 usa I/K ou as setas verticais.
             * Em modo CPU, os comandos manuais para a segunda raquete
             * são ignorados. */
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

            /* ESC pode abandonar uma partida a qualquer momento. */
            if (tecla == 27)
                estado = MODO_SAIR;

            /* A CPU só ajusta a raquete a cada três ciclos. A condição
             * x_b >= 12 limita o acompanhamento à metade direita do campo.
             * As comparações com x_r2 + 1/+2 movem a raquete em direção
             * à linha da bola, e mover_raquete mantém a posição nos limites. */
            if (cpu_tick % 3 == 0 && modo_cpu) {
                if (x_b >= 12 && x_b > x_r2 + 1)
                    mover_raquete(&x_r2, 1, ALTURA_RAQUETE, 2, 19);
                else if (x_b >= 12 && x_b < x_r2 + 2)
                    mover_raquete(&x_r2, -1, ALTURA_RAQUETE, 2, 19);
            }
            /* Avança a contagem mesmo quando não há tecla pressionada. */
            cpu_tick++;

            /* A bola move-se em ciclos alternados: isto reduz sua
             * velocidade relativa ao loop de entrada/desenho. */
            if (cpu_tick % 2 == 0) {
                /* Atualiza a posição somando a direção de movimento. */
                x_b += vx;
                y_b += vy;

                /* Rebote nas bordas superior e inferior da arena.
                 * Inverter vx faz a bola voltar para dentro do campo. */
                if (x_b <= 2 || x_b >= 22)
                    vx = -vx;

                /* Rebote na raquete esquerda: a bola deve estar na coluna
                 * de contato e sua linha deve coincidir com a extensão
                 * vertical da raquete. O acerto acelera o jogo. */
                if (y_b == 4 && x_b >= x_r1 && x_b <= x_r1 + 3) {
                    vy = -vy;
                    if (delay_us > 20000)
                        delay_us -= 1000;
                }
                /* Mesma regra de colisão para a raquete direita. */
                if (y_b == 75 && x_b >= x_r2 && x_b <= x_r2 + 3) {
                    vy = -vy;
                    if (delay_us > 20000)
                        delay_us -= 1000;
                }

                /* Se a bola ultrapassa uma das extremidades horizontais,
                 * o lado oposto recebe um ponto e a bola é recolocada
                 * no centro para iniciar o próximo saque. */
                if (y_b < 2) {
                    pontos2++;
                    reiniciar_bola(&x_b, &y_b, &vx, &vy);
                    delay_us = 50000;
                } else if (y_b > 77) {
                    pontos1++;
                    reiniciar_bola(&x_b, &y_b, &vx, &vy);
                    delay_us = 50000;
                }

                /* Verifica se algum jogador alcançou a pontuação máxima.
                 * Desenha o placar final, mostra a tela de vitória e muda
                 * de estado para que o loop passe a esperar uma resposta. */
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

            /* Durante a partida, desenha novo quadro. Se a partida acabou
             * de mudar para MODO_VITORIA, a tela de vitória não é apagada. */
            if (estado == MODO_PARTIDA)
                desenhar_arena(pontos1, pontos2, modo_cpu,
                               x_r1, x_r2, x_b, y_b);
        }

        /* Mantém a frequência aproximada do loop e controla a velocidade
         * da bola. O valor está em microssegundos (50.000 = 50 ms). */
        usleep(delay_us);
    }

    /* Restaura as configurações normais do terminal antes de finalizar. */
    end_screen();
    return 0;
}
