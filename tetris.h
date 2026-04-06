#ifndef _TETRIS_H
#define _TETRIS_H

int initialize_field(const int height, const int width, int field[height][width]);
void initialize_random_part(int part[4][4]);
void get_part_bounds(const int part[4][4], int *bY, int *eY, int *bX, int *eX);
void rotate_part(int part[4][4], int direction);
int get_landing_position(const int height, const int width, const int field[height][width], const int posY, const int posX, const int part[4][4], const int offsetY, const int offsetX);
void add_part(const int height, const int width, int field[height][width], const int posY, const int posX, const int color, const int part[4][4], const int offsetY, const int offsetX);
int clear_lines(const int height, const int width, int field[height][width]);
int check_collision(const int height, const int width, const int field[height][width], const int posY, const int posX, const int part[4][4], const int offsetY, const int offsetX);

#endif
