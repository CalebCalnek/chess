#ifndef CHESS_H
#define CHESS_H

#define BOARD_SIZE 8
#define MAX_PIECES 32

enum Color {
	WHITE,
	BLACK
};

enum PieceType {
	PAWN,
	ROOK,
	KNIGHT,
	BISHOP,
	QUEEN,
	KING
};

struct Piece {
	enum Color color;
	enum PieceType type;
	int row, column;
};

struct BoardState {
	enum Color player_turn;
	int turn_count;
	struct Piece *board_matrix[BOARD_SIZE][BOARD_SIZE];
	struct Piece *piece_list[MAX_PIECES];
};

// board
void board_init(struct BoardState **board);
void board_terminate(struct BoardState **board);
char row_to_rank_label(int row);
char col_to_file_label(int col);

// draw
void drawing_init();
void drawing_terminate();
void draw_board(struct BoardState *board);
void draw_begin();
void draw_end();

// input
void input_init();
int input_await();

#endif

