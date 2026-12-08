# Compilador C que será chamado pelas regras abaixo.
CC = gcc

# Opções de compilação: seleciona o padrão C99 e ativa avisos comuns
# para ajudar a encontrar problemas durante o desenvolvimento.
CFLAGS = -std=c99 -Wall -Wextra

# Biblioteca ncurses com suporte a caracteres largos, necessária para
# a implementação da interface de terminal em bibtela.c.
LIBS = -lncursesw

# Nome do executável final produzido pela regra principal.
TARGET = pong

# Alvo padrão: executar apenas "make" equivale a construir o executável.
all: $(TARGET)

# Liga os dois arquivos-objeto e a biblioteca ncurses em um executável.
$(TARGET): main.o bibtela.o
	$(CC) $(CFLAGS) -o $(TARGET) main.o bibtela.o $(LIBS)

# Compila o ponto de entrada. O cabeçalho é dependência porque contém
# declarações que main.c inclui e utiliza.
main.o: main.c bibtela.h
	$(CC) $(CFLAGS) -c main.c

# Compila as rotinas de tela, que também dependem de suas declarações.
bibtela.o: bibtela.c bibtela.h
	$(CC) $(CFLAGS) -c bibtela.c

# Remove arquivos gerados pela compilação, permitindo uma reconstrução limpa.
clean:
	rm -f *.o $(TARGET) $(TARGET).exe
