#ifndef APSC143__BOARD_H
#define APSC143__BOARD_H

#include <stdbool.h>

enum chess_player { PLAYER_WHITE, PLAYER_BLACK };
enum chess_piece { PIECE_PAWN, PIECE_KNIGHT, PIECE_BISHOP, PIECE_ROOK, PIECE_QUEEN, PIECE_KING };

const char *player_string(enum chess_player player);
const char *piece_string(enum chess_piece piece);

struct chess_board {
    enum chess_player next_move_player;
    char squares[8][8];
    bool castleWhiteKingside;
    bool castleWhiteQueenside;
    bool castleBlackKingside;
    bool castleBlackQueenside;
    int enPassant;
};

struct chess_move {
    enum chess_piece piece_type;
    int initialColumn;
    int initialRow;
    int newColumn;
    int newRow;
    bool capturePiece;
    bool promotion;
    enum chess_piece promotion_piece;
    bool castle;
    bool enPassant;
};

void board_initialize(struct chess_board *board);
void board_complete_move(const struct chess_board *board, struct chess_move *move);
void board_apply_move(struct chess_board *board, const struct chess_move *move);
void board_summarize(const struct chess_board *board);
void board_print(const struct chess_board *board);

#endif
