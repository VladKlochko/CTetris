# variables
CC=gcc
CFLAGS=-std=c11 -Wall -Werror
TARGET=game
CPPCHECK=cppcheck --enable=performance --error-exitcode=1

# targets
all: $(TARGET)

$(TARGET): main.o tetris.o ui.o
	$(CC) $(CFLAGS) -o $(TARGET) main.o tetris.o ui.o -lcurses

main.o: main.c tetris.h ui.h
	$(CC) $(CFLAGS) -c main.c

tetris.o: tetris.c tetris.h
	$(CC) $(CFLAGS) -c tetris.c

ui.o: ui.c ui.h
	$(CC) $(CFLAGS) -c ui.c

clean: 
	rm -f *.o game

%.o: %.c
	@$(CPPCHECK) $<
	$(CC) $(CFLAGS) -c $< -o $@
