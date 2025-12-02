#include "board.h"
#include "panic.h"
#include <stdio.h>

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
    (*board).next_move_player = PLAYER_WHITE;   // white starts
    // TODO: initialize the board state for a new chess game.
    // Clear the board to empty dots
    for (int row = 0; row < 8; row++) {
        for (int col = 0; col < 8; col++) {
            (*board).squares[row][col] = '.';   // '.' means empty square
        }
    }

    // White main pieces on rank 1 (row 0)
    (*board).squares[0][0] = 'R';
    (*board).squares[0][1] = 'N';
    (*board).squares[0][2] = 'B';
    (*board).squares[0][3] = 'Q';
    (*board).squares[0][4] = 'K';
    (*board).squares[0][5] = 'B';
    (*board).squares[0][6] = 'N';
    (*board).squares[0][7] = 'R';

    // White pawns on rank 2 (row 1)
    for (int col = 0; col < 8; col++) {
        (*board).squares[1][col] = 'P';
    }

    // Black pawns on rank 7 (row 6)
    for (int col = 0; col < 8; col++) {
        (*board).squares[6][col] = 'p';
    }

    // Black main pieces on rank 8 (row 7)
    (*board).squares[7][0] = 'r';
    (*board).squares[7][1] = 'n';
    (*board).squares[7][2] = 'b';
    (*board).squares[7][3] = 'q';
    (*board).squares[7][4] = 'k';
    (*board).squares[7][5] = 'b';
    (*board).squares[7][6] = 'n';
    (*board).squares[7][7] = 'r';

    // All castling rights true at the start
    (*board).castleWhiteKingside  = true;
    (*board).castleWhiteQueenside = true;
    (*board).castleBlackKingside  = true;
    (*board).castleBlackQueenside = true;

    // No en passant square at start
    (*board).enPassant = -1;


}

void board_print(const struct chess_board *board)
{

    // Print from rank 8 down to rank 1
    for (int row = 7; row >= 0; row--) {
        printf("%d ", row + 1);                     // print rank number on the left
        for (int col = 0; col < 8; col++) {
            printf("%c ", (*board).squares[row][col]);
        }
        printf("\n");
    }
    printf("  a b c d e f g h\n");                 // file letters at bottom
}



void board_complete_move(const struct chess_board *board, struct chess_move *move)
{
    // TODO: complete the move.

    // If the starting square is already known, nothing to do
    if ((*move).initialRow != -1 && (*move).initialColumn != -1) {
        return;
    }

    // Handle castling: king starts on e1 (white) or e8 (black)
    if ((*move).castle == true) {
        if ((*board).next_move_player == PLAYER_WHITE) {
            (*move).initialRow = 0;    // rank 1
            (*move).newRow = 0;
        } else {
            (*move).initialRow = 7;    // rank 8
            (*move).newRow = 7;
        }
        (*move).initialColumn = 4;     // file e
        return;
    }

    int targetRow = (*move).newRow;
    int targetColumn = (*move).newColumn;
    int currentPlayer = (*board).next_move_player;

    // -----------------------------
    // Pawn moves (white and black)
    // -----------------------------
    if ((*move).piece_type == PIECE_PAWN) {
        if (currentPlayer == PLAYER_WHITE) {
            if ((*move).capturePiece == false) {
                // Normal white pawn push: one step up (towards higher row)
                if (targetRow - 1 >= 0 &&
                    (*board).squares[targetRow - 1][targetColumn] == 'P' &&
                    (*board).squares[targetRow][targetColumn] == '.') {
                    (*move).initialRow = targetRow - 1;
                    (*move).initialColumn = targetColumn;
                    return;
                }

                // Two squares from starting rank 2 → rank 4
                if (targetRow == 3 &&
                    (*board).squares[1][targetColumn] == 'P' &&
                    (*board).squares[2][targetColumn] == '.' &&
                    (*board).squares[3][targetColumn] == '.') {
                    (*move).initialRow = 1;
                    (*move).initialColumn = targetColumn;
                    return;
                }
            } else {
                // White pawn capture: one step up and one file left or right
                if (targetRow - 1 >= 0 && targetColumn - 1 >= 0 &&
                    (*board).squares[targetRow - 1][targetColumn - 1] == 'P') {
                    (*move).initialRow = targetRow - 1;
                    (*move).initialColumn = targetColumn - 1;
                    return;
                }
                if (targetRow - 1 >= 0 && targetColumn + 1 <= 7 &&
                    (*board).squares[targetRow - 1][targetColumn + 1] == 'P') {
                    (*move).initialRow = targetRow - 1;
                    (*move).initialColumn = targetColumn + 1;
                    return;
                }
            }
        } else {
            // Black pawn
            if ((*move).capturePiece == false) {
                // Black pawn push one step down (towards lower row)
                if (targetRow + 1 <= 7 &&
                    (*board).squares[targetRow + 1][targetColumn] == 'p' &&
                    (*board).squares[targetRow][targetColumn] == '.') {
                    (*move).initialRow = targetRow + 1;
                    (*move).initialColumn = targetColumn;
                    return;
                }

                // Two squares from starting rank 7 → rank 5
                if (targetRow == 4 &&
                    (*board).squares[6][targetColumn] == 'p' &&
                    (*board).squares[5][targetColumn] == '.' &&
                    (*board).squares[4][targetColumn] == '.') {
                    (*move).initialRow = 6;
                    (*move).initialColumn = targetColumn;
                    return;
                }
            } else {
                // Black pawn capture: one step down and one file left or right
                if (targetRow + 1 <= 7 && targetColumn - 1 >= 0 &&
                    (*board).squares[targetRow + 1][targetColumn - 1] == 'p') {
                    (*move).initialRow = targetRow + 1;
                    (*move).initialColumn = targetColumn - 1;
                    return;
                }
                if (targetRow + 1 <= 7 && targetColumn + 1 <= 7 &&
                    (*board).squares[targetRow + 1][targetColumn + 1] == 'p') {
                    (*move).initialRow = targetRow + 1;
                    (*move).initialColumn = targetColumn + 1;
                    return;
                }
            }
        }

        // If we get here, no pawn could make that move
        panicf("move completion error: %s pawn to %c%c\n",
               player_string(currentPlayer),
               'a' + targetColumn,
               '1' + targetRow);
    }

    // -----------------------------
    // Other pieces (K Q R B N)
    // -----------------------------

    char lookingFor = '.';                         // the char we expect on the board

    if (currentPlayer == PLAYER_WHITE) {
        if ((*move).piece_type == PIECE_KING)   lookingFor = 'K';
        if ((*move).piece_type == PIECE_QUEEN)  lookingFor = 'Q';
        if ((*move).piece_type == PIECE_ROOK)   lookingFor = 'R';
        if ((*move).piece_type == PIECE_BISHOP) lookingFor = 'B';
        if ((*move).piece_type == PIECE_KNIGHT) lookingFor = 'N';
    } else {
        if ((*move).piece_type == PIECE_KING)   lookingFor = 'k';
        if ((*move).piece_type == PIECE_QUEEN)  lookingFor = 'q';
        if ((*move).piece_type == PIECE_ROOK)   lookingFor = 'r';
        if ((*move).piece_type == PIECE_BISHOP) lookingFor = 'b';
        if ((*move).piece_type == PIECE_KNIGHT) lookingFor = 'n';
    }

    int foundRow = -1;
    int foundColumn = -1;
    int foundCount = 0;

    for (int row = 0; row < 8; row++) {
        for (int column = 0; column < 8; column++) {
            if ((*board).squares[row][column] != lookingFor) {
                continue;                          // not the correct piece
            }

            int rowDiff = targetRow - row;
            int colDiff = targetColumn - column;


            int legal = 0;                         // 0 = not legal, 1 = legal

            // Knight moves in an 'L'
            if ((*move).piece_type == PIECE_KNIGHT) {
                if ((rowDiff == 2 && colDiff == 1) ||
                    (rowDiff == 1 && colDiff == 2)) {
                    legal = 1;
                }
            }

            // Bishop moves on diagonals
            if ((*move).piece_type == PIECE_BISHOP) {
                if (rowDiff == colDiff && rowDiff != 0) {
                    int stepRow = (rowDiff > 0) ? 1 : -1;
                    int stepCol = (colDiff > 0) ? 1 : -1;
                    int clear = 1;
                    int currentRow = row + stepRow;
                    int currentCol = column + stepCol;
                    while (currentRow != targetRow && currentCol != targetColumn) {
                        if ((*board).squares[currentRow][currentCol] != '.') {
                            clear = 0;
                            break;
                        }
                        currentRow += stepRow;
                        currentCol += stepCol;
                    }
                    if (clear == 1) {
                        legal = 1;
                    }
                }
            }

            // Rook moves horizontally or vertically
            if ((*move).piece_type == PIECE_ROOK) {
                if ((rowDiff == 0 && colDiff != 0) || (rowDiff != 0 && colDiff == 0)) {
                    int clear = 1;
                    if (rowDiff == 0) {
                        int stepCol = (colDiff > 0) ? 1 : -1;
                        int currentCol = column + stepCol;
                        while (currentCol != targetColumn) {
                            if ((*board).squares[row][currentCol] != '.') {
                                clear = 0;
                                break;
                            }
                            currentCol += stepCol;
                        }
                    } else {
                        int stepRow = (rowDiff > 0) ? 1 : -1;
                        int currentRow = row + stepRow;
                        while (currentRow != targetRow) {
                            if ((*board).squares[currentRow][column] != '.') {
                                clear = 0;
                                break;
                            }
                            currentRow += stepRow;
                        }
                    }
                    if (clear == 1) {
                        legal = 1;
                    }
                }
            }

            // Queen = rook or bishop movement
            if ((*move).piece_type == PIECE_QUEEN) {
                // Rook-like
                if ((rowDiff == 0 && colDiff != 0) || (rowDiff != 0 && colDiff == 0)) {
                    int clear = 1;
                    if (rowDiff == 0) {
                        int stepCol = (colDiff > 0) ? 1 : -1;
                        int currentCol = column + stepCol;
                        while (currentCol != targetColumn) {
                            if ((*board).squares[row][currentCol] != '.') {
                                clear = 0;
                                break;
                            }
                            currentCol += stepCol;
                        }
                    } else {
                        int stepRow = (rowDiff > 0) ? 1 : -1;
                        int currentRow = row + stepRow;
                        while (currentRow != targetRow) {
                            if ((*board).squares[currentRow][column] != '.') {
                                clear = 0;
                                break;
                            }
                            currentRow += stepRow;
                        }
                    }
                    if (clear == 1) {
                        legal = 1;
                    }
                }
                // Bishop-like
                if (rowDiff == colDiff && rowDiff != 0) {
                    int stepRow = (rowDiff > 0) ? 1 : -1;
                    int stepCol = (colDiff > 0) ? 1 : -1;
                    int clear = 1;
                    int currentRow = row + stepRow;
                    int currentCol = column + stepCol;
                    while (currentRow != targetRow && currentCol != targetColumn) {
                        if ((*board).squares[currentRow][currentCol] != '.') {
                            clear = 0;
                            break;
                        }
                        currentRow += stepRow;
                        currentCol += stepCol;
                    }
                    if (clear == 1) {
                        legal = 1;
                    }
                }
            }

            // King: one square in any direction
            if ((*move).piece_type == PIECE_KING) {
                if (rowDiff <= 1 && colDiff <= 1 &&
                    (rowDiff != 0 || colDiff != 0)) {
                    legal = 1;
                }
            }

            if (legal == 1) {
                foundRow = row;
                foundColumn = column;
                foundCount++;
            }
        }
    }

    if (foundCount == 0) {
        panicf("move completion error: %s %s to %c%c\n",
               player_string(currentPlayer),
               piece_string((*move).piece_type),
               'a' + targetColumn,
               '1' + targetRow);
    }

    if (foundCount > 1) {
        panicf("move completion error: %s %s to %c%c (ambiguous)\n",
               player_string(currentPlayer),
               piece_string((*move).piece_type),
               'a' + targetColumn,
               '1' + targetRow);
    }

    (*move).initialRow = foundRow;
    (*move).initialColumn = foundColumn;
}

void board_apply_move(struct chess_board *board, const struct chess_move *move)
{
    // TODO: apply a completed move to the board.
    int startRow = (*move).initialRow;
    int startColumn = (*move).initialColumn;
    int targetRow = (*move).newRow;
    int targetColumn = (*move).newColumn;
    int currentPlayer = (*board).next_move_player;

    char piece = (*board).squares[startRow][startColumn];   // piece we are moving
    char destination = (*board).squares[targetRow][targetColumn];  // piece on target square (or '.')

    int pieceIsWhite = (piece >= 'A' && piece <= 'Z');
    int pieceIsBlack = (piece >= 'a' && piece <= 'z');

    // Basic checks for piece ownership
    if (piece == '.') {
        panicf("illegal move: no piece at %c%c\n",
               'a' + startColumn,
               '1' + startRow);
    }

    if (currentPlayer == PLAYER_WHITE && !pieceIsWhite) {
        panicf("illegal move: not white's piece at %c%c\n",
               'a' + startColumn,
               '1' + startRow);
    }

    if (currentPlayer == PLAYER_BLACK && !pieceIsBlack) {
        panicf("illegal move: not black's piece at %c%c\n",
               'a' + startColumn,
               '1' + startRow);
    }

    // Check destination vs capture flag
    if ((*move).capturePiece == false && destination != '.') {
        panicf("illegal move: destination not empty for non-capture\n");
    }

    if ((*move).capturePiece == true && destination == '.') {
        panicf("illegal move: capture move onto empty square\n");
    }

    if ((*move).capturePiece == true && destination != '.') {
        int destinationIsWhite = (destination >= 'A' && destination <= 'Z');
        int destinationIsBlack = (destination >= 'a' && destination <= 'z');
        if ((currentPlayer == PLAYER_WHITE && destinationIsWhite) ||
            (currentPlayer == PLAYER_BLACK && destinationIsBlack)) {
            panicf("illegal move: capture own piece\n");
        }
    }

    // -----------------------------
    // Castling (move king and rook)
    // -----------------------------
    if ((*move).castle == true) {
        int kingRow = (currentPlayer == PLAYER_WHITE) ? 0 : 7;

        // Basic castling right check
        if (currentPlayer == PLAYER_WHITE) {
            if (targetColumn == 6 && (*board).castleWhiteKingside == false) {
                panicf("illegal castle: white kingside not allowed\n");
            }
            if (targetColumn == 2 && (*board).castleWhiteQueenside == false) {
                panicf("illegal castle: white queenside not allowed\n");
            }
        } else {
            if (targetColumn == 6 && (*board).castleBlackKingside == false) {
                panicf("illegal castle: black kingside not allowed\n");
            }
            if (targetColumn == 2 && (*board).castleBlackQueenside == false) {
                panicf("illegal castle: black queenside not allowed\n");
            }
        }

        if (targetColumn == 6) {
            // Kingside castle: king e→g, rook h→f
            (*board).squares[kingRow][6] = (*board).squares[kingRow][4];
            (*board).squares[kingRow][4] = '.';
            (*board).squares[kingRow][5] = (*board).squares[kingRow][7];
            (*board).squares[kingRow][7] = '.';
        } else {
            // Queenside castle: king e→c, rook a→d
            (*board).squares[kingRow][2] = (*board).squares[kingRow][4];
            (*board).squares[kingRow][4] = '.';
            (*board).squares[kingRow][3] = (*board).squares[kingRow][0];
            (*board).squares[kingRow][0] = '.';
        }

        // After castling, that side can't castle again
        if (currentPlayer == PLAYER_WHITE) {
            (*board).castleWhiteKingside = false;
            (*board).castleWhiteQueenside = false;
        } else {
            (*board).castleBlackKingside = false;
            (*board).castleBlackQueenside = false;
        }

        // Switch player and return
        if ((*board).next_move_player == PLAYER_WHITE) {
            (*board).next_move_player = PLAYER_BLACK;
        } else {
            (*board).next_move_player = PLAYER_WHITE;
        }
        return;
    }

    // -----------------------------
    // Normal move (with or without promotion)
    // -----------------------------

    if ((*move).promotion == true && (*move).piece_type == PIECE_PAWN) {
        // Change pawn into chosen piece type
        char newPiece;
        if (currentPlayer == PLAYER_WHITE) {
            if ((*move).promotion_piece == PIECE_QUEEN)  newPiece = 'Q';
            else if ((*move).promotion_piece == PIECE_ROOK)   newPiece = 'R';
            else if ((*move).promotion_piece == PIECE_BISHOP) newPiece = 'B';
            else                                              newPiece = 'N';
        } else {
            if ((*move).promotion_piece == PIECE_QUEEN)  newPiece = 'q';
            else if ((*move).promotion_piece == PIECE_ROOK)   newPiece = 'r';
            else if ((*move).promotion_piece == PIECE_BISHOP) newPiece = 'b';
            else                                              newPiece = 'n';
        }
        (*board).squares[targetRow][targetColumn] = newPiece;
    } else {
        // Just move the piece as-is
        (*board).squares[targetRow][targetColumn] = piece;
    }

    // Clear starting square
    (*board).squares[startRow][startColumn] = '.';

    // If a king moves, that side loses all castling rights
    if (piece == 'K') {
        (*board).castleWhiteKingside = false;
        (*board).castleWhiteQueenside = false;
    }
    if (piece == 'k') {
        (*board).castleBlackKingside = false;
        (*board).castleBlackQueenside = false;
    }

    // If a rook moves from corner, remove that specific castling right
    if (piece == 'R') {
        if (startRow == 0 && startColumn == 0) (*board).castleWhiteQueenside = false;
        if (startRow == 0 && startColumn == 7) (*board).castleWhiteKingside = false;
    }
    if (piece == 'r') {
        if (startRow == 7 && startColumn == 0) (*board).castleBlackQueenside = false;
        if (startRow == 7 && startColumn == 7) (*board).castleBlackKingside = false;
    }

    // Very simple: we reset enPassant each move (no full en passant support here)
    (*board).enPassant = -1;

    switch ((*board).next_move_player)
    {
        case PLAYER_WHITE:
            (*board).next_move_player = PLAYER_BLACK;
            break;
        case PLAYER_BLACK:
            (*board).next_move_player = PLAYER_WHITE;
            break;
    }
}

void board_summarize(const struct chess_board *board)
{
    // TODO: print the state of the game.

    // Very simple summary
    if ((*board).next_move_player == PLAYER_WHITE) {
        printf("game incomplete - white to move\n");
    } else {
        printf("game incomplete - black to move\n");
    }
    //need check, checkmate, stalemate

    //The rest is bonus
}
