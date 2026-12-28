#include <locale.h>
#include <stdlib.h>
#include "chess.h"

void init(struct BoardState *board)
{
	setlocale(LC_ALL, "");
	board_init(board);
	drawing_init();
	input_init();
	return;
}

void terminate(struct BoardState *board)
{
	board_terminate(&board);
	drawing_terminate();
	return;
}

void draw(struct BoardState *board)
{
	draw_begin();
	draw_board(board);
	draw_end();
	return;
}

int main()
{
	struct BoardState *board =
		(struct BoardState *) malloc(sizeof(struct BoardState));

	init(board);

	while (1) {
		draw(board);
		int continue_flag = input_await();
		if (!continue_flag) {
			break;
		}
	}

	terminate(board);
	return 0;
}

