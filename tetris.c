#include <stdlib.h>
#include "tetris.h"


int initialize_field(const int height, const int width, int field[height][width])
{
	if(width < 5 || height < 10)
		return 0;
	for(int i = 0; i < height; i++)
	{
		for(int j = 0; j < width; j++)
		{
			field[i][j] = 0;
		}
	}
	return 1;
}

void initialize_random_part(int part[4][4])
{
	const int parts[][4] = {
		{0,0,0,0},
		{0,1,1,0},
		{0,1,1,0},
		{0,0,0,0},

		{0,1,0,0},
		{0,1,0,0},
		{0,1,0,0},
		{0,1,0,0},

		{0,1,0,0},
		{0,1,1,0},
		{0,1,0,0},
		{0,0,0,0},

		{0,0,0,0},
		{0,1,1,0},
		{0,1,0,0},
		{0,0,0,0},

		{0,0,0,0},
		{0,1,0,0},
		{0,1,1,1},
		{0,0,0,0},
		
		{0,0,0,0},
		{0,0,1,1},
		{0,1,1,0},
		{0,0,0,0},

		{0,0,0,0},
		{0,1,1,0},
		{0,0,1,1},
		{0,0,0,0}
	};
	int size = (sizeof(parts) / sizeof(parts[0])) / 4;
	int rnd = rand() % size;
	for(int i = 0; i < 4; i++)
	{
		for(int j = 0; j < 4; j++)
		{
			part[i][j] = parts[(rnd * 4) + i][j];
		}
	}
}

void get_part_bounds(const int part[4][4], int *bY, int *eY, int *bX, int *eX)
{
	*bY = 4, *bX = 4;
	*eY = 0, *eX = 0;
	for(int i = 0; i < 4; i++)
	{
		for(int j = 0; j < 4; j++)
		{
			if(part[i][j] != 0)
			{
				if(i < *bY)
					*bY = i;
				if(i > *eY)
					*eY = i;
				if(j < *bX)
					*bX = j;
				if(j > *eX)
					*eX = j;
			}
		}
	}
}

void rotate_part(int part[4][4], int direction)
{
	if(direction != 1 && direction != -1)
		return;
	int tmp[4][4];
	for(int i = 0; i < 4; i++)
	{
		for(int j = 0; j < 4; j++)
		{
			tmp[i][j] = part[i][j];
		}
	}
	if(direction == 1)
	{
		for(int i = 0; i < 4; i++)
		{
			for(int j = 0; j < 4; j++)
			{
				part[i][j] = tmp[3-j][i];
			}
		}
	}
	else if(direction == -1)
	{
		for(int i = 0; i < 4; i++)
		{
			for(int j = 0; j < 4; j++)
			{
				part[i][j] = tmp[j][3 - i];
			}
		}
	}
}

int get_landing_position(const int height, const int width, const int field[height][width], const int posY, const int posX, const int part[4][4], const int offsetY, const int offsetX)
{
	int y = posY;
	while(!check_collision(height, width, field, y + 1, posX, part, offsetY, offsetX))
		y++;
	return y;
}

void add_part(const int height, const int width, int field[height][width], const int posY, const int posX, const int color, const int part[4][4], const int offsetY, const int offsetX)
{
	for(int i = 0; i < 4; i++)
	{
		for(int j = 0; j < 4; j++)
		{
			if(part[i][j] != 0)
				field[(posY + (i - offsetY))][(posX + (j - offsetX))] = color;
		}
	}
}

int clear_lines(const int height, const int width, int field[height][width])
{
	int counter = 0;
	for(int i = height - 1; i >= 0; i--)
	{
		int filled = 1;
		for(int j = 0; j < width; j++)
		{
			if(field[i][j] == 0)
			{
				filled = 0;
				break;
			}
		}
		if(filled)
		{
			counter++;
			for(int k = i; k > 0; k--)
			{
				for(int j = 0; j < width; j++)
				{
					field[k][j] = field[k - 1][j];
				}
			}
			for(int j = 0; j < width; j++)
				field[0][j] = 0;
			i++;
		}
	}
	return counter;
}

int check_collision(const int height, const int width, const int field[height][width], const int posY, const int posX, const int part[4][4], const int offsetY, const int offsetX)
{
	for(int i = 0; i < 4; i++)
	{
		for(int j = 0; j < 4; j++)
		{
			if(part[i][j] != 0)
			{
				int y = posY + (i - offsetY);
				int x = posX + (j - offsetX);
				if(y < 0 || y >= height || x < 0 || x >= width )
					return 1;
				if(field[y][x] != 0)
					return 1;
			}
		}
	}
	return 0;
}

