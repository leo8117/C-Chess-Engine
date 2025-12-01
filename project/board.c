#include "board.h"
#include <stdio.h>
#include <ctype.h>     // For toupper()
#include <string.h>    // For memset()

const char *player_string(enum chess_player player)
{
    switch (player)
    {
    case PLAYER_WHITE:
        return "white";
    case PLAYER_BLACK:
        return "black";
    }
}

const char *piece_string(enum chess_piece piece)
{
    switch (piece)
    {
    case PIECE_PAWN:
        return "pawn";
    case PIECE_KNIGHT:
        return "knight";
    case PIECE_BISHOP:
        return "bishop";
    case PIECE_ROOK:
        return "rook";
    case PIECE_QUEEN:
        return "queen";
    case PIECE_KING:
        return "king";
    }
}

void board_initialize(struct chess_board *board)
{
    // Clear the entire board
    memset(board->squares, SQUARE_EMPTY, sizeof(board->squares));

    // WHITE - Rank 1 (back rank)
    board->squares[0]  = WHITE_ROOK;    // a1
    board->squares[1]  = WHITE_KNIGHT;
    board->squares[2]  = WHITE_BISHOP;
    board->squares[3]  = WHITE_QUEEN;
    board->squares[4]  = WHITE_KING;
    board->squares[5]  = WHITE_BISHOP;
    board->squares[6]  = WHITE_KNIGHT;
    board->squares[7]  = WHITE_ROOK;    // h1

    // WHITE - Rank 2 (pawns)
    for (int i = 0; i < 8; i++) {
        board->squares[8 + i] = WHITE_PAWN;     // a2 to h2
    }

    // BLACK - Rank 7 (pawns) — THIS IS THE CRITICAL LINE
    for (int i = 0; i < 8; i++) {
        board->squares[48 + i] = BLACK_PAWN;    // a7=49, b7=50, ..., h7=56
    }

    // BLACK - Rank 8 (back rank)
    board->squares[56] = BLACK_ROOK;    // a8
    board->squares[57] = BLACK_KNIGHT;
    board->squares[58] = BLACK_BISHOP;
    board->squares[59] = BLACK_QUEEN;
    board->squares[60] = BLACK_KING;
    board->squares[61] = BLACK_BISHOP;
    board->squares[62] = BLACK_KNIGHT;
    board->squares[63] = BLACK_ROOK;    // h8

    // Game state
    board->next_move_player = PLAYER_WHITE;

    board->castling_white_kingside   = true;
    board->castling_white_queenside  = true;
    board->castling_black_kingside   = true;
    board->castling_black_queenside  = true;

    board->en_passant_square = -1;
    board->halfmove_clock    = 0;
    board->fullmove_number   = 1;
}

void board_complete_move(const struct chess_board *board, struct chess_move *move)
{
    // TODO: complete the move.
}

void board_apply_move(struct chess_board *board, const struct chess_move *move)
{
    // TODO: apply a completed move to the board.

    // The final step is to update the the turn of players in the board state.
    switch (board->next_move_player)
    {
    case PLAYER_WHITE:
        board->next_move_player = PLAYER_BLACK;
        break;
    case PLAYER_BLACK:
        board->next_move_player = PLAYER_WHITE;
        break;
    }
}

// Helper: Get char for piece ('P' white pawn, 'p' black pawn, '.' empty)
static char get_piece_char(int8_t p)
{
    if (p == SQUARE_EMPTY) return '.';
    int abs_p = (p > 0) ? p : -p;
    char c = '\0';
    switch (abs_p) {
        case 1: c = 'p'; break;
        case 2: c = 'n'; break;
        case 3: c = 'b'; break;
        case 4: c = 'r'; break;
        case 5: c = 'q'; break;
        case 6: c = 'k'; break;
    }
    return (p > 0) ? toupper(c) : c;
}

void board_print(const struct chess_board *board)
{
    printf("Initial Chess Board:\n");
    for (int rank = 7; rank >= 0; --rank) {
        printf("%d ", rank + 1);
        for (int file = 0; file < 8; ++file) {
            int sq = rank * 8 + file;
            printf("%c ", get_piece_char(board->squares[sq]));
        }
        printf("\n");
    }
    printf("  a b c d e f g h\n\n");
    printf("White to move. All castling available.\n\n");
}

void board_summarize(const struct chess_board *board)
{
    // TODO: print the state of the game.
}
