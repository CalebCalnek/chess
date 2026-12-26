#include <locale.h>
#include <ncurses.h>
#include "chess.h"

void init(struct BoardState board)
{
	setlocale(LC_ALL, "");
	initscr();
	return;
}

void terminate()
{
	endwin();
}

void draw()
{
	erase();

	for (int i = 0; i < BOARD_SIZE; i++) {
		for (int j = 0; j < BOARD_SIZE; j++) {
			mvaddstr(i, j, "♟");
		}
	}

	refresh();
	return;
}

int main()
{
	struct BoardState board = { 0 };

	init(board);

	while (1) {
		draw();
		int ch = getch();
		if (ch == 'q') break;
	}

	terminate();
	return 0;
}

