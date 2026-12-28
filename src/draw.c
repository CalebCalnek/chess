#include <ncurses.h>
#include "chess.h"

#define SQUARE_SIZE 3
#define SUBSQUARE_SIZE 2

#define BOARD_X (SQUARE_SIZE * SUBSQUARE_SIZE)
#define BOARD_Y SQUARE_SIZE

void color_init()
{
	start_color();
	init_pair(BLACK+1, COLOR_WHITE, COLOR_BLACK);
	init_pair(WHITE+1, COLOR_BLACK, COLOR_WHITE);
}

void drawing_init()
{
	initscr();
	curs_set(0);
	color_init();
}

int square_to_color_pair(int i, int j)
{
	if (i % 2 == 1) {
		return (j % 2 == 0 ? BLACK : WHITE) + 1;
	} else {
		return (j % 2 == 1 ? BLACK : WHITE) + 1;
	}
}

void piece_type_to_string(struct Piece piece, char *buffer)
{
	int color_pair = square_to_color_pair(piece.row, piece.column);
	size_t size = sizeof("♟");
	bool solid_flag =
		(color_pair == BLACK+1 && piece.color == WHITE) ||
		(color_pair == WHITE+1 && piece.color == BLACK);
	char *piece_string;
	switch (piece.type) {
	case PAWN:
		piece_string = solid_flag ? "♟" : "♙";
		snprintf(buffer, size, "%s", piece_string);
		break;
	case ROOK:
		piece_string = solid_flag ? "♜" : "♖";
		snprintf(buffer, size, "%s", piece_string);
		break;
	case KNIGHT:
		piece_string = solid_flag ? "♞" : "♘";
		snprintf(buffer, size, "%s", piece_string);
		break;
	case BISHOP:
		piece_string = solid_flag ? "♝" : "♗";
		snprintf(buffer, size, "%s", piece_string);
		break;
	case QUEEN:
		piece_string = solid_flag ? "♛" : "♕";
		snprintf(buffer, size, "%s", piece_string);
		break;
	case KING:
		piece_string = solid_flag ? "♚" : "♔";
		snprintf(buffer, size, "%s", piece_string);
		break;
	default:
		break;
	}
	return;
}

void draw_square(struct BoardState *board, int i, int j)
{
	int color = square_to_color_pair(i, j);
	attron(COLOR_PAIR(color));
	for (int y = 0; y < SQUARE_SIZE; y++) {
		for (int x = 0; x < SQUARE_SIZE; x++) {
			mvaddstr(
				BOARD_Y + i * SQUARE_SIZE + y,
				BOARD_X + (j * SQUARE_SIZE + x) * SUBSQUARE_SIZE,
				"  "
			);
		}
	}
	attroff(COLOR_PAIR(color));
}

void draw_piece(struct BoardState *board, int i, int j)
{
	struct Piece *piece = board->board_matrix[i][j];
	if (piece == NULL) return;
	char piece_string[sizeof("♟")];
	piece_type_to_string(*piece, piece_string);
	int mid_y = SQUARE_SIZE / 2;
	int mid_x = SQUARE_SIZE * SUBSQUARE_SIZE / 2 - 1;
	int color = square_to_color_pair(i, j);
	attron(COLOR_PAIR(color));
	mvaddstr(
		BOARD_Y + i * SQUARE_SIZE + mid_y,
		BOARD_X + (j * SQUARE_SIZE) * SUBSQUARE_SIZE + mid_x,
		piece_string
	);
	attroff(COLOR_PAIR(color));
}

void draw_labels()
{
	for (int i = 0; i < BOARD_SIZE; i++) {
		char rank_label[] = { row_to_rank_label(i), '\0' };
		mvaddstr(
			BOARD_Y + i * SQUARE_SIZE + SQUARE_SIZE / 2,
			SQUARE_SIZE * SUBSQUARE_SIZE / 2 - 1,
			rank_label
		);
	}
	for (int j = 0; j < BOARD_SIZE; j++) {
		char file_label[] = { col_to_file_label(j), '\0' };
		int mid_x = SQUARE_SIZE * SUBSQUARE_SIZE / 2 - 1;
		mvaddstr(
			SQUARE_SIZE / 2,
			BOARD_X + (j * SQUARE_SIZE) * SUBSQUARE_SIZE + mid_x,
			file_label
		);
	}
}

void draw_board(struct BoardState *board)
{
	draw_labels();
	for (int i = 0; i < BOARD_SIZE; i++) {
		for (int j = 0; j < BOARD_SIZE; j++) {
			draw_square(board, i, j);
			draw_piece(board, i, j);
		}
	}
}

