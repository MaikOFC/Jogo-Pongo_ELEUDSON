#include "bibtela.h"

/* setlocale permite que a biblioteca C respeite a configuração regional
 * do terminal, inclusive para caracteres da localidade do usuário. */
#include <locale.h>
/* ncurses fornece as funções de desenho, posicionamento, cores e leitura
 * de teclas usadas para criar a interface no terminal. Em MinGW usa-se
 * explicitamente a variante com suporte a caracteres largos. */
#if defined(__MINGW32__) || defined(__MINGW64__)
#include <ncursesw/ncurses.h>
#else
#include <ncurses.h>
#endif
/* Incluída para as definições auxiliares da biblioteca padrão. */
#include <stdlib.h>

/* Prepara a tela para uma interface interativa. x e y existem na
 * interface pública por compatibilidade, mas ncurses usa as dimensões
 * atuais do terminal; por isso esses argumentos não são aplicados aqui. */
void init_screen(int x, int y)
{
    /* Evita avisos de compilação por parâmetros intencionalmente não usados. */
    (void)x;
    (void)y;

    /* Usa a localidade configurada no ambiente e inicializa ncurses. */
    setlocale(LC_ALL, "");
    initscr();

    /* cbreak entrega caracteres sem esperar Enter; noecho evita que teclas
     * pressionadas sejam impressas automaticamente na tela. */
    cbreak();
    noecho();

    /* Esconde o cursor durante o jogo. */
    curs_set(0);

    /* nodelay faz getch retornar imediatamente quando não há tecla,
     * enquanto keypad habilita a interpretação de teclas especiais
     * (como as setas) para a janela padrão. */
    nodelay(stdscr, TRUE);
    keypad(stdscr, TRUE);
}

/* Finaliza ncurses e devolve ao terminal suas configurações anteriores. */
void end_screen(void)
{
    /* Reexibe o cursor antes de sair do modo ncurses. */
    curs_set(1);
    endwin();
}

/* Limpa o conteúdo da janela ncurses atual; a atualização física acontece
 * quando refresh_screen é chamado. */
void clear_screen(void)
{
    clear();
}

/* Move o cursor para a posição indicada sem escrever caracteres.
 * Em ncurses, x é linha e y é coluna. */
void xygoto(int x, int y)
{
    move(x, y);
}

/* Escreve um único caractere em uma linha e coluna específicas. */
void xyprintch(int x, int y, const char ch)
{
    /* chtype é o tipo de caractere esperado por ncurses. */
    mvaddch(x, y, (chtype)ch);
}

/* Escreve uma string em uma posição. O formato constante "%s" faz com
 * que o conteúdo recebido seja tratado como texto, não como formato. */
int xyprint(int x, int y, const char *str)
{
    return mvprintw(x, y, "%s", str);
}

/* Desenha uma linha horizontal na linha x, entre as colunas y1 e y2,
 * incluindo as duas pontas. Se os extremos vierem invertidos, troca-os. */
void xyhline(int x, int y1, int y2, const char *ch)
{
    /* i percorre as colunas cobertas pela linha. */
    int i;
    /* Usa o primeiro caractere informado; se não houver string válida,
     * utiliza '-' como símbolo padrão. */
    chtype symbol = (ch != NULL && ch[0] != '\0') ? (chtype)ch[0] : (chtype)'-';

    /* Normaliza a ordem para que o laço sempre conte do menor ao maior. */
    if (y1 > y2) {
        int temp = y1;
        y1 = y2;
        y2 = temp;
    }
    /* Escreve o mesmo símbolo em todas as colunas do intervalo inclusivo. */
    for (i = y1; i <= y2; ++i)
        mvaddch(x, i, symbol);
}

/* Desenha uma linha vertical na coluna y, entre as linhas x1 e x2,
 * também incluindo ambos os extremos. */
void xyvline(int y, int x1, int x2, const char *ch)
{
    /* i percorre as linhas ocupadas pela linha vertical. */
    int i;
    /* Usa o primeiro caractere fornecido ou '|' se o texto for nulo/vazio. */
    chtype symbol = (ch != NULL && ch[0] != '\0') ? (chtype)ch[0] : (chtype)'|';

    /* Garante ordem crescente para o percurso das linhas. */
    if (x1 > x2) {
        int temp = x1;
        x1 = x2;
        x2 = temp;
    }
    /* Desenha cada posição vertical no intervalo, incluindo as pontas. */
    for (i = x1; i <= x2; ++i)
        mvaddch(i, y, symbol);
}

/* Desenha um retângulo contornado entre os cantos (x1,y1) e (x2,y2).
 * O argumento border seleciona um estilo simples de caracteres. */
void xywindow(int x1, int y1, int x2, int y2, int border)
{
    /* Caracteres usados nas bordas horizontais, verticais e nos cantos. */
    char horizontal;
    char vertical;
    char corner;
    /* Índices de percurso para as duas dimensões do retângulo. */
    int x;
    int y;

    /* Normaliza os limites: x1/y1 passam a ser os menores valores e
     * x2/y2 os maiores, mesmo se o chamador informar ordem invertida. */
    if (x1 > x2) {
        int temp = x1;
        x1 = x2;
        x2 = temp;
    }
    if (y1 > y2) {
        int temp = y1;
        y1 = y2;
        y2 = temp;
    }

    /* Escolhe os caracteres do contorno conforme o estilo solicitado.
     * Valores não reconhecidos usam o estilo padrão. */
    if (border == 1) {
        horizontal = '-';
        vertical = '|';
        corner = '+';
    } else if (border == 3) {
        horizontal = '#';
        vertical = '#';
        corner = '#';
    } else {
        horizontal = '=';
        vertical = 'I';
        corner = '+';
    }

    /* Desenha as bordas superior e inferior, sem sobrescrever os cantos. */
    for (y = y1 + 1; y < y2; ++y) {
        mvaddch(x1, y, (chtype)horizontal);
        mvaddch(x2, y, (chtype)horizontal);
    }
    /* Desenha as bordas esquerda e direita, também sem os cantos. */
    for (x = x1 + 1; x < x2; ++x) {
        mvaddch(x, y1, (chtype)vertical);
        mvaddch(x, y2, (chtype)vertical);
    }
    /* Escreve os quatro cantos por último para formar o contorno completo. */
    mvaddch(x1, y1, (chtype)corner);
    mvaddch(x1, y2, (chtype)corner);
    mvaddch(x2, y1, (chtype)corner);
    mvaddch(x2, y2, (chtype)corner);
}

/* Solicita que ncurses atualize o terminal com as alterações desenhadas
 * desde o último refresh. */
void refresh_screen(void)
{
    refresh();
}

/* Lê uma tecla sem bloquear o loop do jogo. ncurses usa ERR quando não há
 * tecla disponível; a função converte esse caso em zero, que não coincide
 * com os comandos tratados pelo jogo. */
int ler_tecla(void)
{
    int tecla = getch();
    return tecla == ERR ? 0 : tecla;
}

/* Define os pares de cores usados pela interface. Se o terminal não
 * oferecer cores, não tenta inicializar recursos de cor. */
void configurar_cores(void)
{
    /* has_colors consulta o suporte de cores do terminal atual. */
    if (!has_colors())
        return;

    /* Inicializa cores e permite que o fundo use a cor padrão do terminal
     * (representada por -1). */
    start_color();
    use_default_colors();

    /* Cada par associa um identificador a uma cor de texto e fundo. */
    init_pair(COR_MOLDURA, COLOR_CYAN, -1);
    init_pair(COR_BOLA, COLOR_YELLOW, -1);
    init_pair(COR_RAQUETE_1, COLOR_RED, -1);
    init_pair(COR_RAQUETE_2, COLOR_BLUE, -1);
    init_pair(COR_PLACAR, COLOR_GREEN, -1);
    init_pair(COR_REDE, COLOR_MAGENTA, -1);
}

/* Ativa um par de cores para as próximas operações de desenho. */
void ativar_cor(int par)
{
    /* Em terminais sem cor, mantém a saída legível sem aplicar atributos. */
    if (has_colors())
        attron(COLOR_PAIR(par));
}

/* Desativa o par de cores indicado após o desenho correspondente. */
void desativar_cor(int par)
{
    if (has_colors())
        attroff(COLOR_PAIR(par));
}

/* Atualiza a posição vertical da raquete por delta_x, respeitando os
 * limites superior e inferior. A posição é passada por ponteiro para ser
 * alterada diretamente pelo chamador. */
void mover_raquete(int *x_raquete, int delta_x, int altura_raquete,
                   int limite_sup, int limite_inf)
{
    /* Calcula primeiro a posição candidata; ela só é gravada após limitar
     * o valor ao intervalo permitido. */
    int nova_posicao = *x_raquete + delta_x;

    /* O parâmetro é parte da interface da função, mas a posição representa
     * o início da raquete. Os limites recebidos já são calculados pelo jogo
     * para essa posição inicial. */
    (void)altura_raquete;

    /* Impede que o início da raquete ultrapasse qualquer limite. */
    if (nova_posicao < limite_sup)
        nova_posicao = limite_sup;
    if (nova_posicao > limite_inf)
        nova_posicao = limite_inf;

    /* Confirma a nova posição no estado do jogo. */
    *x_raquete = nova_posicao;
}
