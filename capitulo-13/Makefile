CC = gcc
CFLAGS = -std=c99 -Wall -Wextra
LDLIBS = -l:libraylib.a -lopengl32 -lgdi32 -lwinmm

TARGET = exemplo.exe
SOURCES = audio.c animacoes.c sprites.c colisoes.c entidade.c jogador.c main.c
HEADERS = audio.h animacoes.h sprites.h colisoes.h entidade.h jogador.h

.PHONY: all clean

all: $(TARGET)

$(TARGET): $(SOURCES) $(HEADERS) Makefile
	$(CC) $(CPPFLAGS) $(CFLAGS) $(SOURCES) $(LDFLAGS) -o $@ $(LDLIBS)

clean:
	rm -f $(TARGET)
