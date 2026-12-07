CC = gcc
CFLAGS = -std=c99 -Wall -Wextra
LIBS = -lncursesw
TARGET = pong

all: $(TARGET)

$(TARGET): main.o bibtela.o
	$(CC) $(CFLAGS) -o $(TARGET) main.o bibtela.o $(LIBS)

main.o: main.c bibtela.h
	$(CC) $(CFLAGS) -c main.c

bibtela.o: bibtela.c bibtela.h
	$(CC) $(CFLAGS) -c bibtela.c

clean:
	rm -f *.o $(TARGET) $(TARGET).exe
