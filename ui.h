#ifndef UI_TETRIS_H
#define UI_TETRIS_H

#include <curses.h>

void set_up_colors();
void print_title(const int posY, const int posX);
void print_button(const int posY, const int posX, const char text[], const int selected);
void print_field(WINDOW *win, const int height, const int width, const int field[height][width]);
void print_part(WINDOW *win, const int posY, const int posX, const int part[4][4], const int offsetY, const int offsetX);
void print_ghost_part(WINDOW *win, const int posY, const int posX, const int color, const int part[4][4], const int offsetY, const int offsetX);

#endif
