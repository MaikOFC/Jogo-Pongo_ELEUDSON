#ifndef BIBTELA_H
#define BIBTELA_H

#define COR_MOLDURA 1
#define COR_BOLA 2
#define COR_RAQUETE_1 3
#define COR_RAQUETE_2 4
#define COR_PLACAR 5
#define COR_REDE 6
#define TECLA_SETAR_CIMA 259
#define TECLA_SETAR_BAIXO 258

void init_screen(int x, int y);
void end_screen(void);
void clear_screen(void);
void xygoto(int x, int y);
void xyprintch(int x, int y, const char ch);
int xyprint(int x, int y, const char *str);
void xyhline(int x, int y1, int y2, const char *ch);
void xyvline(int y, int x1, int x2, const char *ch);
void xywindow(int x1, int y1, int x2, int y2, int border);

void refresh_screen(void);
int ler_tecla(void);
void configurar_cores(void);
void ativar_cor(int par);
void desativar_cor(int par);
void mover_raquete(int *x_raquete, int delta_x, int altura_raquete,
                   int limite_sup, int limite_inf);

#endif
