#include "board.h"
#include <string.h>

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
board->next_move_player = PLAYER_WHITE;

    // Clear the board (set all squares to EMPTY)
    // We can use a nested loop or memset
    for (int r = 0; r < 8; r++) {
        for (int f = 0; f < 8; f++) {
            board->squares[r][f] = EMPTY;
        }
    }

    // Setup White Pieces (Rank 1 and 2)
    // Rank 1 (Index 0): Major pieces
    board->squares[0][0] = W_ROOK;
    board->squares[0][1] = W_KNIGHT;
    board->squares[0][2] = W_BISHOP;
    board->squares[0][3] = W_QUEEN;
    board->squares[0][4] = W_KING;
    board->squares[0][5] = W_BISHOP;
    board->squares[0][6] = W_KNIGHT;
    board->squares[0][7] = W_ROOK;

    // Rank 2 (Index 1): Pawns
    for (int f = 0; f < 8; f++) {
        board->squares[1][f] = W_PAWN;
    }

    // Setup Black Pieces (Rank 7 and 8)
    // Rank 7 (Index 6): Pawns
    for (int f = 0; f < 8; f++) {
        board->squares[6][f] = B_PAWN;
    }

    // Rank 8 (Index 7): Major pieces
    board->squares[7][0] = B_ROOK;
    board->squares[7][1] = B_KNIGHT;
    board->squares[7][2] = B_BISHOP;
    board->squares[7][3] = B_QUEEN;
    board->squares[7][4] = B_KING;
    board->squares[7][5] = B_BISHOP;
    board->squares[7][6] = B_KNIGHT;
    board->squares[7][7] = B_ROOK;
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

void board_summarize(const struct chess_board *board)
{
    // TODO: print the state of the game.
}
