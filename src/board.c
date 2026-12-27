#include <stdlib.h>
#include "chess.h"

void board_init(struct BoardState *board)
{
	board->player_turn = WHITE;
	board->turn_count = 0;
	for (int i = 0; i < BOARD_SIZE; i++) {
		for (int j = 0; j < BOARD_SIZE; j++) {
			if (i > 1 && i < 6) continue;
			struct Piece *piece = (struct Piece *) malloc(sizeof(struct Piece));
			piece->color = WHITE;
			piece->type = PAWN;
			piece->row = i;
			piece->column = j;
			board->board_matrix[i][j] = piece;
		}
	}
}

void board_terminate(struct BoardState *board)
{
	for (int i = 0; i < BOARD_SIZE; i++) {
		for (int j = 0; j < BOARD_SIZE; j++) {
			struct Piece **piece = &board->board_matrix[i][j];
			if (*piece != NULL) {
				free(*piece);
				*piece = NULL;
			}
		}
	}
}

