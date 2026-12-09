CC = gcc
CFLAGS = -std=c99 -Wall -Wextra
LDLIBS = -l:libraylib.a -lopengl32 -lgdi32 -lwinmm

TARGET = exemplo.exe
SOURCES = posprocessamento.c recordes.c jogo.c telas.c interface.c inimigo.c nivel.c audio.c animacoes.c sprites.c colisoes.c entidade.c jogador.c main.c bibliotecas/yyjson.c
HEADERS = posprocessamento.h recordes.h jogo.h telas.h interface.h inimigo.h nivel.h bibliotecas/raytmx.h bibliotecas/hoxml.h audio.h animacoes.h sprites.h colisoes.h entidade.h jogador.h bibliotecas/yyjson.h

.PHONY: all clean
all: $(TARGET)

$(TARGET): $(SOURCES) $(HEADERS) $(wildcard assets/shaders/*.fs) Makefile
	$(CC) $(CPPFLAGS) $(CFLAGS) $(SOURCES) $(LDFLAGS) -o $@ $(LDLIBS)

clean:
	rm -f $(TARGET)
