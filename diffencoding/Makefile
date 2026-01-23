
TARGET = prog
LIBS = -lm
CC = gcc
CFLAGS = -g -Wall

.PHONY: default all clean run

default: $(TARGET)

run: default
	./$(TARGET) test.bmp out.bmp
	okular out.bmp

all: default

OBJECTS = $(patsubst %.c, %.o, $(wildcard *.c))
OBJECTS += cbmp/cbmp.o
HEADERS = $(wildcard *.h)
HEADERS += cbmp/cbmp.h

%.o: %.c $(HEADERS)
	$(CC) $(CFLAGS) -c $< -o $@

.PRECIOUS: $(TARGET) $(OBJECTS)

$(TARGET): $(OBJECTS)
	$(CC) $(OBJECTS) -Wall $(LIBS) -o $@

clean:
	-rm -f *.o
	-rm -f $(TARGET)
	-rm out.bmp
