CC = gcc
CFLAGS = -Wall -Wextra -O2 -std=c11
LDLIBS = -lm
SRC = mandel.c ppm.c
OBJ = $(SRC:.c=.o)

all: mandel

mandel: $(OBJ)
	$(CC) -o $@ $^ $(LDLIBS)

clean:
	rm -f $(OBJ) mandel m.ppm

.PHONY: all clean

