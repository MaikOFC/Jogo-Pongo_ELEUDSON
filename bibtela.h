#ifndef BIBTELA_H
#define BIBTELA_H

/* Proteção contra inclusão múltipla: impede que as declarações deste
 * cabeçalho sejam processadas mais de uma vez na mesma unidade de tradução. */

/* Identificadores dos pares de cores inicializados por configurar_cores.
 * Cada número referencia um par definido pela biblioteca ncurses. */
#define COR_MOLDURA 1
#define COR_BOLA 2
#define COR_RAQUETE_1 3
#define COR_RAQUETE_2 4
#define COR_PLACAR 5
#define COR_REDE 6

/* Códigos numéricos de tecla usados por ncurses para as setas verticais.
 * São comparados com o valor retornado pela função ler_tecla. */
#define TECLA_SETAR_CIMA 259
#define TECLA_SETAR_BAIXO 258

/* Inicia ncurses e configura entrada/saída interativas. Os parâmetros x/y
 * são mantidos pela interface, embora a implementação atual use o tamanho
 * existente do terminal. */
void init_screen(int x, int y);
/* Restaura o terminal ao modo em que estava antes da inicialização. */
void end_screen(void);
/* Apaga o quadro atual da tela. */
void clear_screen(void);
/* Move o cursor sem desenhar. x é linha e y é coluna. */
void xygoto(int x, int y);
/* Desenha um caractere individual na linha x e coluna y. */
void xyprintch(int x, int y, const char ch);
/* Desenha uma string e devolve o código de resultado de ncurses. */
int xyprint(int x, int y, const char *str);
/* Desenha uma linha horizontal entre as colunas y1 e y2. */
void xyhline(int x, int y1, int y2, const char *ch);
/* Desenha uma linha vertical entre as linhas x1 e x2 na coluna y. */
void xyvline(int y, int x1, int x2, const char *ch);
/* Desenha uma moldura retangular usando o estilo indicado por border. */
void xywindow(int x1, int y1, int x2, int y2, int border);

/* Envia para o terminal as operações de desenho pendentes. */
void refresh_screen(void);
/* Lê uma tecla sem bloquear; zero significa que nenhuma tecla está pronta. */
int ler_tecla(void);
/* Inicializa os pares de cores usados pela interface. */
void configurar_cores(void);
/* Liga ou desliga um par de cores em operações subsequentes. */
void ativar_cor(int par);
void desativar_cor(int par);
/* Move a raquete por delta_x e limita seu início ao intervalo especificado. */
void mover_raquete(int *x_raquete, int delta_x, int altura_raquete,
                   int limite_sup, int limite_inf);

/* Fim da proteção contra inclusões repetidas. */
#endif
