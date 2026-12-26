#include <ncurses.h>
#include "chess.h"

#define SQUARE_SIZE 3
#define SUBSQUARE_SIZE 2

void color_init()
{
	start_color();
	init_pair(BLACK+1, COLOR_WHITE, COLOR_BLACK);
	init_pair(WHITE+1, COLOR_BLACK, COLOR_WHITE);
}

void draw_square(struct BoardState board, int i, int j, int color)
{
	attron(COLOR_PAIR(color));
	for (int y = 0; y < SQUARE_SIZE; y++) {
		for (int x = 0; x < SQUARE_SIZE; x++) {
			mvaddstr(
				i * SQUARE_SIZE + y,
				(j * SQUARE_SIZE + x) * SUBSQUARE_SIZE,
				"  "
			);
		}
	}
	attroff(COLOR_PAIR(color));
}

void draw_board(struct BoardState board)
{
	for (int i = 0; i < BOARD_SIZE; i++) {
		for (int j = 0; j < BOARD_SIZE; j++) {
			int color;
			if (i % 2 == 1) {
				color = (j % 2 == 0 ? BLACK : WHITE) + 1;
			} else {
				color = (j % 2 == 1 ? BLACK : WHITE) + 1;
			}
			draw_square(board, i, j, color);
		}
	}
}

