#include "ui.h"
#include <string.h>

void set_up_colors()
{
	init_pair(1, COLOR_RED, COLOR_RED);
	init_pair(2, COLOR_BLUE, COLOR_BLUE);
	init_pair(3, COLOR_YELLOW, COLOR_YELLOW);
	init_pair(4, COLOR_GREEN, COLOR_GREEN);
	init_pair(5, COLOR_MAGENTA, COLOR_MAGENTA);
	init_pair(6, COLOR_CYAN, COLOR_CYAN);
	init_pair(7, COLOR_RED, COLOR_BLACK);
	init_pair(8, COLOR_BLUE, COLOR_BLACK);
	init_pair(9, COLOR_YELLOW, COLOR_BLACK);
	init_pair(10, COLOR_GREEN, COLOR_BLACK);
	init_pair(11, COLOR_MAGENTA, COLOR_BLACK);
	init_pair(12, COLOR_CYAN, COLOR_BLACK);
	init_pair(21, COLOR_WHITE, COLOR_GREEN);
	init_pair(22, COLOR_BLACK, COLOR_WHITE);
}

void print_title(const int posY, const int posX)
{	
	const int title[5][24] =
	{
		{1,1,1,0,2,2,2,0,3,3,3,0,4,4,0,0,5,5,5,0,0,6,6,0},
		{0,1,0,0,2,0,0,0,0,3,0,0,4,0,4,0,0,5,0,0,6,0,0,0},
		{0,1,0,0,2,2,2,0,0,3,0,0,4,4,0,0,0,5,0,0,0,6,6,0},
		{0,1,0,0,2,0,0,0,0,3,0,0,4,0,4,0,0,5,0,0,0,0,0,6},
		{0,1,0,0,2,2,2,0,0,3,0,0,4,0,4,0,5,5,5,0,0,6,6,0},
	};	
	for(int i = 0; i < 5; i++)
	{
		for(int j = 0; j < 24; j++)
		{
			if(title[i][j] == 0)
			{
				mvprintw(posY + i, posX + (j * 2), "  ");
				continue;
			}
			attron(COLOR_PAIR(title[i][j]));
			mvprintw(posY + i, posX + (j * 2), "%d ", title[i][j]);
			attroff(COLOR_PAIR(title[i][j]));
		}
	}
}

void print_button(const int posY, const int posX, const char text[], const int selected)
{
	const int width = 24;
	if(selected)
		attron(COLOR_PAIR(21));
	else
		attron(A_DIM | COLOR_PAIR(22));
	move(posY, posX);
	for(int i = 0; i < width; i++)
		printw(" ");
	move(posY + 1, posX);
	for(int i = 0; i < (width - strlen(text)) / 2; i++) 
		printw(" ");
	printw("%s", text);
	for(int i = 0; i < (width - strlen(text)) / 2; i++)
		printw(" ");
	move(posY + 2, posX);
	for(int i = 0; i < width; i++)
		printw(" ");
	if(selected)
		attroff(COLOR_PAIR(21));
	else
		attroff(A_DIM | COLOR_PAIR(22));
}

void print_field(WINDOW *win, const int height, const int width, const int field[height][width])
{
	for(int i = 0; i < height; i++)
	{
		for(int j = 0; j < width; j++)
		{
			if(field[i][j] == 0)
			{
				mvwprintw(win, i + 1, j + 1, " ");
				continue;
			}
			wattron(win, COLOR_PAIR(field[i][j]));
			mvwprintw(win, i + 1, j + 1, "%d", field[i][j]);
			wattroff(win, COLOR_PAIR(field[i][j]));
		}
	}
}

void print_part(WINDOW *win, const int posY, const int posX, const int part[4][4], const int offsetY, const int offsetX)
{
	if(part == NULL)
		return;
	for(int i = 0; i < 4; i++)
	{
		for(int j = 0; j < 4; j++)
		{
			if(part[i][j] != 0)
				mvwprintw(win, (posY + (i - offsetY)) + 1, (posX + (j - offsetX)) + 1, "%d", part[i][j]);
		}
	}
}

void print_ghost_part(WINDOW *win, const int posY, const int posX, const int color, const int part[4][4], const int offsetY, const int offsetX)
{
	wattron(win, A_DIM | COLOR_PAIR((color + 6)));
	for(int i = 0; i < 4; i++)
	{
		for(int j = 0; j < 4; j++)
		{
			if(part[i][j] != 0)
				mvwprintw(win, (posY + (i - offsetY)) + 1, (posX + (j - offsetX)) + 1, "#");
		}
	}
	wattroff(win, A_DIM | COLOR_PAIR((color + 6)));
}
