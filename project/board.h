#ifndef APSC143__BOARD_H
#define APSC143__BOARD_H
#include <stdbool.h>  
#include <stdint.h>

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

#include <stdbool.h>  // For bool

#define SQUARE_EMPTY     0
#define WHITE_PAWN       1
#define WHITE_KNIGHT     2
#define WHITE_BISHOP     3
#define WHITE_ROOK       4
#define WHITE_QUEEN      5
#define WHITE_KING       6
#define BLACK_PAWN      -1
#define BLACK_KNIGHT    -2
#define BLACK_BISHOP    -3
#define BLACK_ROOK      -4
#define BLACK_QUEEN     -5
#define BLACK_KING      -6

struct chess_board
{
    enum chess_player next_move_player;
    int8_t squares[64];                    // 0=empty, 1..6=white, -1..-6=black
                                           // Index: a1=0, b1=1, ..., h8=63

    bool castling_white_kingside;
    bool castling_white_queenside;
    bool castling_black_kingside;
    bool castling_black_queenside;

    int8_t en_passant_square;              // -1=none, else 0-63
    uint16_t halfmove_clock;               // For 50-move rule
    uint16_t fullmove_number;              // Starts at 1

    // TODO: what other fields are needed?
};

struct chess_move
{
    enum chess_piece piece_type;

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

// Prints beautiful 8x8 board (for debugging)
void board_print(const struct chess_board *board);

#endif
