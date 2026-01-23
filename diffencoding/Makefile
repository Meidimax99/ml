
TARGET = prog
LIBS = -lm
CC = gcc
CFLAGS = -g -Wall
DATA = data

.PHONY: default all clean run plot

default: $(TARGET)

	
NUMBERS = 1 2 3 4 5 6 7 8
TIMESTAMP = $(shell date +%F_%H%M)
run: default
	mkdir $(DATA)/$(TIMESTAMP)
	$(foreach var,$(NUMBERS),./$(TARGET) test.bmp $(DATA)/$(TIMESTAMP)/out$(var).bmp $(var) > $(DATA)/$(TIMESTAMP)/data$(var).dat ;)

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

# use make plot ARGS="data.file"
plot: 
	python3 plot.py $(ARGS)

clean:
	-rm -f *.o
	-rm -f $(TARGET)
	-rm out.bmp
