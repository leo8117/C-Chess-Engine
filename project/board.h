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

char squares[8][8];                  // the board: [row][column], 0..7

bool castleWhiteKingside;            // can white still castle king-side
bool castleWhiteQueenside;           // can white still castle queen-side
bool castleBlackKingside;            // can black still castle king-side
bool castleBlackQueenside;           // can black still castle queen-side

int enPassantColumn;                 // file index (0..7) where en passant is possible, -1 if none
};

struct chess_move
{
    enum chess_piece piece_type;         // which type of piece is moving

    int initialColumn;                   // FIXED: initial (not inital)
    int initialRow;                      // FIXED: initial (not inital)

    int newColumn;                       // destination column (0..7)
    int newRow;                          // destination row (0..7)

    bool capturePiece;                   // true if this move is a capture
    bool promotion;                      // true if this is a promotion move
    bool castle;                         // true if this is a castling move
    bool enPassant;                      // true if this capture is en passant

    enum chess_piece promotion_piece;    // what piece we promote to (queen, rook, bishop, knight)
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

// Print the board (for debugging and for the assignment output)
void board_print(const struct chess_board *board);

#endif
