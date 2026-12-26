#include <locale.h>
#include <ncurses.h>
#include "chess.h"

void init(struct BoardState board)
{
	setlocale(LC_ALL, "");
	initscr();
	curs_set(0);
	color_init();
	return;
}

void terminate()
{
	endwin();
}

void draw(struct BoardState board)
{
	erase();
	draw_board(board);
	refresh();
	return;
}

int main()
{
	struct BoardState board = { 0 };

	init(board);

	while (1) {
		draw(board);
		int ch = getch();
		if (ch == 'q') break;
	}

	terminate();
	return 0;
}

