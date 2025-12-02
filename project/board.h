#ifndef APSC143__BOARD_H
#define APSC143__BOARD_H

#include <stdbool.h>

enum chess_player
{
    PLAYER_WHITE,
    PLAYER_BLACK,
};

// Gets a lowercase string denoting the player.
const char *player_string(enum chess_player player);

enum chess_piece
{
    PIECE_PAWN,
    PIECE_KNIGHT,
    PIECE_BISHOP,
    PIECE_ROOK,
    PIECE_QUEEN,
    PIECE_KING,
};

// Gets a lowercase string denoting the piece type.
const char *piece_string(enum chess_piece piece);

struct chess_board
{
    enum chess_player next_move_player;   // whose turn it is

    // 8x8 board, [row][column], row 0 = rank 1, col 0 = file a
    char squares[8][8];

    // castling rights
    bool castleWhiteKingside;
    bool castleWhiteQueenside;
    bool castleBlackKingside;
    bool castleBlackQueenside;

    // en passant file (0–7) or -1 if none
    int enPassant;

    // TODO: what other fields are needed?
};

struct chess_move
{
    enum chess_piece piece_type;

    // starting square (-1 means "unknown" before completion)
    int initialColumn;
    int initialRow;

    // destination square
    int newColumn;
    int newRow;

    bool capturePiece;                 // true if this move is a capture
    bool promotion;                    // true if this move promotes a pawn
    enum chess_piece promotion_piece;  // what the pawn becomes if promoting

    bool castle;                       // true if this is a castling move
    bool enPassant;                    // true if capture is en passant (not fully used yet)

    // TODO: what other fields are needed?
};

// Initializes the state of the board for a new chess game.
void board_initialize(struct chess_board *board);

// Determine which piece is moving, and complete the move data accordingly.
// Panics if there is no piece which can make the specified move, or if there
// are multiple possible pieces.
void board_complete_move(const struct chess_board *board, struct chess_move *move);

// Apply move to the board. The move must already be complete, i.e., the initial
// square must be known. Panics if the move is not legal in the current board
// position.
void board_apply_move(struct chess_board *board, const struct chess_move *move);

// Classify the state of the board, printing one of the following:
// - game incomplete
// - white wins by checkmate
// - black wins by checkmate
// - draw by stalemate
void board_summarize(const struct chess_board *board);

// Prints the board (for debugging / seeing moves update)
void board_print(const struct chess_board *board);

#endif
