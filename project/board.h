#ifndef APSC143__BOARD_H
#define APSC143__BOARD_H

#include <stdint.h>
#include <stdbool.h>

// --- Piece Value Definitions for 2D Array ---
// 0 = Empty
#define EMPTY 0

// White Pieces (1-6)
#define W_PAWN   1
#define W_KNIGHT 2
#define W_BISHOP 3
#define W_ROOK   4
#define W_QUEEN  5
#define W_KING   6

// Black Pieces (7-12)
#define B_PAWN   7
#define B_KNIGHT 8
#define B_BISHOP 9
#define B_ROOK   10
#define B_QUEEN  11
#define B_KING   12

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
    enum chess_player next_move_player;

    //2D Array representation [rank][file]
    //rank 0 = Rank 1, rank 7 = Rank 8
    //file 0 = File a, file 7 = File h
    int8_t squares[8][8];

    // Castling availability flags
    bool white_can_castle_short; //King-side (O-O)
    bool white_can_castle_long;  //Queen-side (O-O-O)
    bool black_can_castle_short;
    bool black_can_castle_long;

    //Target file for en passant capture (-1 if none)
    //Only valid if the previous move was a pawn moving two squares forward.
    int8_t en_passant_target_file; 
};

struct chess_move
{
    enum chess_piece piece_type;

    // Coordinates are 0-7. 
    // -1 indicates the value is unknown (incomplete move input).
    int8_t from_rank;
    int8_t from_file;
    
    int8_t to_rank;
    int8_t to_file;

    // Flags for special moves
    bool is_capture;        // Input contained 'x'
    bool is_short_castle;   // Input was O-O
    bool is_long_castle;    // Input was O-O-O
    
    // For pawn promotion (e.g., e8=Q). 
    // If no promotion, this can be a default value or ignored.
    enum chess_piece promote_type; 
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

#endif
