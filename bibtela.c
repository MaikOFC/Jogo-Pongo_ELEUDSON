#include "bibtela.h"

#include <locale.h>
#if defined(__MINGW32__) || defined(__MINGW64__)
#include <ncursesw/ncurses.h>
#else
#include <ncurses.h>
#endif
#include <stdlib.h>

void init_screen(int x, int y)
{
    (void)x;
    (void)y;
    setlocale(LC_ALL, "");
    initscr();
    cbreak();
    noecho();
    curs_set(0);
    nodelay(stdscr, TRUE);
    keypad(stdscr, TRUE);
}

void end_screen(void)
{
    curs_set(1);
    endwin();
}

void clear_screen(void)
{
    clear();
}

void xygoto(int x, int y)
{
    move(x, y);
}

void xyprintch(int x, int y, const char ch)
{
    mvaddch(x, y, (chtype)ch);
}

int xyprint(int x, int y, const char *str)
{
    return mvprintw(x, y, "%s", str);
}

void xyhline(int x, int y1, int y2, const char *ch)
{
    int i;
    chtype symbol = (ch != NULL && ch[0] != '\0') ? (chtype)ch[0] : (chtype)'-';

    if (y1 > y2) {
        int temp = y1;
        y1 = y2;
        y2 = temp;
    }
    for (i = y1; i <= y2; ++i)
        mvaddch(x, i, symbol);
}

void xyvline(int y, int x1, int x2, const char *ch)
{
    int i;
    chtype symbol = (ch != NULL && ch[0] != '\0') ? (chtype)ch[0] : (chtype)'|';

    if (x1 > x2) {
        int temp = x1;
        x1 = x2;
        x2 = temp;
    }
    for (i = x1; i <= x2; ++i)
        mvaddch(i, y, symbol);
}

void xywindow(int x1, int y1, int x2, int y2, int border)
{
    char horizontal;
    char vertical;
    char corner;
    int x;
    int y;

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

    for (y = y1 + 1; y < y2; ++y) {
        mvaddch(x1, y, (chtype)horizontal);
        mvaddch(x2, y, (chtype)horizontal);
    }
    for (x = x1 + 1; x < x2; ++x) {
        mvaddch(x, y1, (chtype)vertical);
        mvaddch(x, y2, (chtype)vertical);
    }
    mvaddch(x1, y1, (chtype)corner);
    mvaddch(x1, y2, (chtype)corner);
    mvaddch(x2, y1, (chtype)corner);
    mvaddch(x2, y2, (chtype)corner);
}

void refresh_screen(void)
{
    refresh();
}

int ler_tecla(void)
{
    int tecla = getch();
    return tecla == ERR ? 0 : tecla;
}

void configurar_cores(void)
{
    if (!has_colors())
        return;

    start_color();
    use_default_colors();
    init_pair(COR_MOLDURA, COLOR_CYAN, -1);
    init_pair(COR_BOLA, COLOR_YELLOW, -1);
    init_pair(COR_RAQUETE_1, COLOR_RED, -1);
    init_pair(COR_RAQUETE_2, COLOR_BLUE, -1);
    init_pair(COR_PLACAR, COLOR_GREEN, -1);
    init_pair(COR_REDE, COLOR_MAGENTA, -1);
}

void ativar_cor(int par)
{
    if (has_colors())
        attron(COLOR_PAIR(par));
}

void desativar_cor(int par)
{
    if (has_colors())
        attroff(COLOR_PAIR(par));
}

void mover_raquete(int *x_raquete, int delta_x, int altura_raquete,
                   int limite_sup, int limite_inf)
{
    int nova_posicao = *x_raquete + delta_x;

    (void)altura_raquete;
    if (nova_posicao < limite_sup)
        nova_posicao = limite_sup;
    if (nova_posicao > limite_inf)
        nova_posicao = limite_inf;
    *x_raquete = nova_posicao;
}
