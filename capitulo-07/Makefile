CC = gcc
CFLAGS = -std=c99 -Wall -Wextra
LDLIBS = -l:libraylib.a -lopengl32 -lgdi32 -lwinmm

TARGET = exemplo.exe
SOURCES = entidade.c jogador.c main.c
HEADERS = entidade.h jogador.h

.PHONY: all clean

all: $(TARGET)

$(TARGET): $(SOURCES) $(HEADERS) Makefile
	$(CC) $(CPPFLAGS) $(CFLAGS) $(SOURCES) $(LDFLAGS) -o $@ $(LDLIBS)

clean:
	rm -f $(TARGET)
