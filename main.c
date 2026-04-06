#include <stdio.h>
#include <time.h>
#include <stdlib.h>
#include <curses.h>
#include "tetris.h"
#include "ui.h"

#define MENU_OPTIONS 2
#define KEY_SPACE 32
#define DELAY 50
#define ADD_DELAY 500

void start();

int main()
{
	initscr();	
	cbreak();
	noecho();
	start_color();
	set_up_colors();
	curs_set(0);
	keypad(stdscr, true);
	srand(time(NULL));
	start_color();
	const char options[][20] =
	{
		"Play",
		"Exit"
	};
	int selected = 0;
	int ch;
	while(1)
	{
		print_title(10, (getmaxx(stdscr) - 48) / 2);
		for(int i = 0; i < MENU_OPTIONS; i++)
			print_button(18 + (i * 4), (getmaxx(stdscr) - 24) / 2, options[i], i == selected);
		refresh();
		ch = getch();
		switch(ch)
		{
			case KEY_UP:
				selected--;
				if(selected < 0)
					selected++;
				break;
			case KEY_DOWN:
				selected++;
				if(selected >= MENU_OPTIONS)
					selected = MENU_OPTIONS - 1;
				break;
			case 10:
				if(selected == 0)
				{
					start();
				}
				else if(selected == 1)
				{
					endwin();
					return 0;
				}
				break;
		}	
	}
	endwin();
	return 0;
}

void start()
{
	int height = 14;
	int width = 10;
	int field[height][width];
	int part[4][4];
	int input;
	int score = 0;
	int isOver = 0;
	int complexity = 1;
	int dropDelay = 1000;
	initialize_field(height, width, field);
	WINDOW *w = newwin(height + 2, width + 2, (getmaxy(stdscr) - (height + 2)) / 2, (getmaxx(stdscr) - (width + 2)) / 2);	
	int xMax = 0, yMax = 0;
	getmaxyx(w, yMax, xMax);
	yMax++;
	keypad(w, true);
	nodelay(w, true);
	while(!isOver)
	{
		clear();
		input = 0;
		initialize_random_part(part);
		int color = rand() % 6 + 1;
		int bY, eY, bX, eX;
		get_part_bounds(part, &bY, &eY, &bX, &eX);
		int y = 0;
		int x = xMax / 2 - 1;
		if(check_collision(height, width, field, y, x, part, bY, bX))
		{
			isOver = 1;
			nodelay(w, false);
			keypad(w, false);
			break;
		}
		int counter = 0;
		int isTouched = 0;
		int toAddCounter = 0;
		if(score >= (complexity * 1000))
		{
			if(dropDelay > 200)
			{
				score = 0;
				move(getmaxy(stdscr) / 2 - ((height + 2) / 2) - 1, getmaxx(stdscr) / 2 - ((width + 2) / 2) + 2);
				deleteln();
				complexity++;
				dropDelay -= 200;
			}
		}

		while(1)
		{
			wborder(w, 124, 124, 32, 45, 32, 32, 43, 43);
			print_field(w, height, width, field);
			int predicted = get_landing_position(height, width, field, y, x, part, bY, bX);
			if(predicted != y && complexity < 3)
				print_ghost_part(w, predicted, x, color, part, bY, bX);
			wattron(w, COLOR_PAIR(color));
			print_part(w, y, x, part, bY, bX);
			wattroff(w, COLOR_PAIR(color));
			mvprintw(getmaxy(stdscr) / 2 + ((height + 2) / 2) + 1, getmaxx(stdscr) / 2 - ((width + 2) / 2), "Complexity: %d", complexity);
			mvprintw(getmaxy(stdscr) / 2 - ((height + 2) / 2) - 1, getmaxx(stdscr) / 2 - ((width + 2) / 2) + 2, "Score: %d", score);
			refresh();
			input = wgetch(w);
			switch(input)
			{
				case KEY_UP:
				case 90:
				case 122:
					int previous[4][4];
					for(int i = 0; i < 4; i++)
					{
						for(int j = 0; j < 4; j++)
						{
							previous[i][j] = part[i][j];
						}
					}
					if(isTouched)
						break;
					int direction = 1;
					if(input == 90 || input == 122)
						direction = -1;
					rotate_part(part, direction);
					get_part_bounds(part, &bY, &eY, &bX, &eX);
					if(check_collision(height, width, field, y, x, part, bY, bX))
					{
						for(int i = 1; i < 3; i++)
						{
							if(!check_collision(height, width, field, y, x - i, part, bY, bX))
								x -= i;
							else if(!check_collision(height, width, field, y, x + i, part, bY, bX))
								x += i;
						}
					}
					if(check_collision(height, width, field, y, x, part, bY, bX))
					{
						for(int i = 0; i < 4; i++)
						{
							for(int j = 0; j < 4; j++)
							{
								part[i][j] = previous[i][j];
							}
						}
						get_part_bounds(part, &bY, &eY, &bX, &eX);
					}
					break;
				case KEY_DOWN:
					y++;
					if(check_collision(height, width, field, y, x, part, bY, bX))
					{
						y--;
						if(!isTouched)
						{
							isTouched = 1;
							counter = 0;
						}
					}
					else
					{
						score++;
						isTouched = 0;
						counter = 0;
					}
					break;
				case KEY_LEFT:
					x--;
					if(check_collision(height, width, field, y, x, part, bY, bX))
						x++;
					break;
				case KEY_RIGHT:
					x++;
					if(check_collision(height, width, field, y, x, part, bY, bX))
						x--;
					break;
				case KEY_SPACE:
					while(!check_collision(height, width, field, y + 1, x, part, bY, bX))
					{
						y++;
						score++;
					}
					isTouched = 1;
					toAddCounter = ADD_DELAY;
					break;
			}
			counter += DELAY;
			if(counter >= dropDelay)
			{
				counter = 0;
				y++;
				if(check_collision(height, width, field, y, x, part, bY, bX))
				{
					y--;
					if(!isTouched)
					{
						isTouched = 1;
						toAddCounter = 0;
					}
				}
				else
					isTouched = 0;
			}
			if(isTouched)
			{
				toAddCounter += DELAY;
				if(toAddCounter >= ADD_DELAY)
					break;
			}
			napms(DELAY);
		}
		if(isOver)
			break;
		if(check_collision(height, width, field, y + 1, x, part, bY, bX))
		{
			add_part(height, width, field, y, x, color, part, bY, bX);
			score += ((eY - bY) + (eX - bX) + 1);
		}
		int lines = clear_lines(height, width, field);
		if(lines > 0)
		{
			score += (lines * 100);
			napms(300);
		}
	}
}
