CC = gcc
CFLAGS = -std=c99 -Wall -Wextra
LDLIBS = -l:libraylib.a -lopengl32 -lgdi32 -lwinmm

TARGET = exemplo.exe
SOURCES = jogo.c telas.c interface.c inimigo.c nivel.c audio.c animacoes.c sprites.c colisoes.c entidade.c jogador.c main.c
HEADERS = jogo.h telas.h interface.h inimigo.h nivel.h bibliotecas/raytmx.h bibliotecas/hoxml.h audio.h animacoes.h sprites.h colisoes.h entidade.h jogador.h

.PHONY: all clean

all: $(TARGET)

$(TARGET): $(SOURCES) $(HEADERS) Makefile
	$(CC) $(CPPFLAGS) $(CFLAGS) $(SOURCES) $(LDFLAGS) -o $@ $(LDLIBS)

clean:
	rm -f $(TARGET)
