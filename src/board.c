#include <stdlib.h>
#include "chess.h"

void piece_init(struct BoardState *board, enum Color color, enum PieceType type, int row, int column)
{
	struct Piece *piece = (struct Piece *) malloc(sizeof(struct Piece));
	piece->color = color;
	piece->type = type;
	piece->row = row;
	piece->column = column;
	board->board_matrix[row][column] = piece;
}

void board_init(struct BoardState **board)
{
	*board = (struct BoardState *) malloc(sizeof(struct BoardState));

	(*board)->player_turn = WHITE;
	(*board)->turn_count = 0;

	piece_init(*board, BLACK, ROOK,   0, 0);
	piece_init(*board, BLACK, KNIGHT, 0, 1);
	piece_init(*board, BLACK, BISHOP, 0, 2);
	piece_init(*board, BLACK, QUEEN,  0, 3);
	piece_init(*board, BLACK, KING,   0, 4);
	piece_init(*board, BLACK, BISHOP, 0, 5);
	piece_init(*board, BLACK, KNIGHT, 0, 6);
	piece_init(*board, BLACK, ROOK,   0, 7);

	piece_init(*board, WHITE, ROOK,   7, 0);
	piece_init(*board, WHITE, KNIGHT, 7, 1);
	piece_init(*board, WHITE, BISHOP, 7, 2);
	piece_init(*board, WHITE, QUEEN,  7, 3);
	piece_init(*board, WHITE, KING,   7, 4);
	piece_init(*board, WHITE, BISHOP, 7, 5);
	piece_init(*board, WHITE, KNIGHT, 7, 6);
	piece_init(*board, WHITE, ROOK,   7, 7);

	for (int j = 0; j < BOARD_SIZE; j++) {
		piece_init(*board, BLACK, PAWN, 1, j);
		piece_init(*board, WHITE, PAWN, 6, j);
	}
}

void board_terminate(struct BoardState **board)
{
	for (int i = 0; i < BOARD_SIZE; i++) {
		for (int j = 0; j < BOARD_SIZE; j++) {
			struct Piece **piece = &(*board)->board_matrix[i][j];
			if (*piece != NULL) {
				free(*piece);
				*piece = NULL;
			}
		}
	}
	free(*board);
	*board = NULL;
}

char row_to_rank_label(int row)
{
	char rank_label = '0' + BOARD_SIZE - row;
	return rank_label;
}

char col_to_file_label(int col)
{
	char file_label = 'a' + col;
	return file_label;
}

