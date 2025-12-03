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
(*board).next_move_player = PLAYER_WHITE;

// Clear the board to empty dots
for (int row = 0; row < 8; row++) {
    for (int col = 0; col < 8; col++) {
        (*board).squares[row][col] = '.';
    }
}

// initializes all the white pieces
(*board).squares[0][0] = 'R';//Rook
(*board).squares[0][1] = 'N';//Knight
(*board).squares[0][2] = 'B';//Bishop
(*board).squares[0][3] = 'Q';//Queen
(*board).squares[0][4] = 'K';//King (same for black but lowercase)
(*board).squares[0][5] = 'B';
(*board).squares[0][6] = 'N';
(*board).squares[0][7] = 'R';

// White pawns columns (2nd row)
for (int col = 0; col < 8; col++) {
    (*board).squares[1][col] = 'P';
}

// Black pawns columns (2nd row)
for (int col = 0; col < 8; col++) {
    (*board).squares[6][col] = 'p';
}

// initializes all the black pieces
(*board).squares[7][0] = 'r';
(*board).squares[7][1] = 'n';
(*board).squares[7][2] = 'b';
(*board).squares[7][3] = 'q';
(*board).squares[7][4] = 'k';
(*board).squares[7][5] = 'b';
(*board).squares[7][6] = 'n';
(*board).squares[7][7] = 'r';

// All castling conditions true at the start
(*board).castleWhiteKingside  = true;
(*board).castleWhiteQueenside = true;
(*board).castleBlackKingside  = true;
(*board).castleBlackQueenside = true;

// No en passant square at start
(*board).enPassantColumn = -1;
}

void board_print(const struct chess_board *board)
{
// Prints the board using a nested for loop
for (int row = 7; row >= 0; row--) {
    printf("%d ", row + 1); // print row number on the left
    for (int col = 0; col < 8; col++) {
        printf("%c ", (*board).squares[row][col]);
    }
    printf("\n");
}
printf("  a b c d e f g h\n"); //letters for algebraic notation on the bottom row
}

// Helper function to check if a square is attacked by a given player
static int is_square_attacked(const struct chess_board *board, int row, int col, enum chess_player attacker)
{
char attacker_knight = (attacker == PLAYER_WHITE) ? 'N' : 'n';
char attacker_bishop = (attacker == PLAYER_WHITE) ? 'B' : 'b';
char attacker_rook = (attacker == PLAYER_WHITE) ? 'R' : 'r';
char attacker_queen = (attacker == PLAYER_WHITE) ? 'Q' : 'q';
char attacker_king = (attacker == PLAYER_WHITE) ? 'K' : 'k';
char attacker_pawn = (attacker == PLAYER_WHITE) ? 'P' : 'p';

// Check knight attacks
int knight_moves[8][2] = {{2,1},{2,-1},{-2,1},{-2,-1},{1,2},{1,-2},{-1,2},{-1,-2}};
for (int i = 0; i < 8; i++) {
    int r = row + knight_moves[i][0];
    int c = col + knight_moves[i][1];
    if (r >= 0 && r < 8 && c >= 0 && c < 8) {
        if ((*board).squares[r][c] == attacker_knight) return 1;
    }
}

// Check pawn attacks
int pawn_dir = (attacker == PLAYER_WHITE) ? -1 : 1; // White pawns attack upward
int pawn_attack[2][2] = {{pawn_dir, -1}, {pawn_dir, 1}};
for (int i = 0; i < 2; i++) {
    int r = row + pawn_attack[i][0];
    int c = col + pawn_attack[i][1];
    if (r >= 0 && r < 8 && c >= 0 && c < 8) {
        if ((*board).squares[r][c] == attacker_pawn) return 1;
    }
}

// Check king attacks (adjacent squares)
for (int dr = -1; dr <= 1; dr++) {
    for (int dc = -1; dc <= 1; dc++) {
        if (dr == 0 && dc == 0) continue;
        int r = row + dr;
        int c = col + dc;
        if (r >= 0 && r < 8 && c >= 0 && c < 8) {
            if ((*board).squares[r][c] == attacker_king) return 1;
        }
    }
}

// Check rook/queen attacks (horizontal/vertical)
int rook_dirs[4][2] = {{1,0},{-1,0},{0,1},{0,-1}};
for (int d = 0; d < 4; d++) {
    int r = row + rook_dirs[d][0];
    int c = col + rook_dirs[d][1];
    while (r >= 0 && r < 8 && c >= 0 && c < 8) {
        char piece = (*board).squares[r][c];
        if (piece != '.') {
            if (piece == attacker_rook || piece == attacker_queen) return 1;
            break;
        }
        r += rook_dirs[d][0];
        c += rook_dirs[d][1];
    }
}

// Check bishop/queen attacks (diagonal)
int bishop_dirs[4][2] = {{1,1},{1,-1},{-1,1},{-1,-1}};
for (int d = 0; d < 4; d++) {
    int r = row + bishop_dirs[d][0];
    int c = col + bishop_dirs[d][1];
    while (r >= 0 && r < 8 && c >= 0 && c < 8) {
        char piece = (*board).squares[r][c];
        if (piece != '.') {
            if (piece == attacker_bishop || piece == attacker_queen) return 1;
            break;
        }
        r += bishop_dirs[d][0];
        c += bishop_dirs[d][1];
    }
}

return 0;
}

// Helper to find king position
static void find_king(const struct chess_board *board, enum chess_player player, int *row, int *col)
{
char king_char = (player == PLAYER_WHITE) ? 'K' : 'k';
for (int r = 0; r < 8; r++) {
    for (int c = 0; c < 8; c++) {
        if ((*board).squares[r][c] == king_char) {
            *row = r;
            *col = c;
            return;
        }
    }
}
*row = -1;
*col = -1;
}

// Helper to check if player is in check
static int player_in_check(const struct chess_board *board, enum chess_player player)
{
int king_row, king_col;
find_king(board, player, &king_row, &king_col);

if (king_row == -1) return 0;

enum chess_player attacker = (player == PLAYER_WHITE) ? PLAYER_BLACK : PLAYER_WHITE;
return is_square_attacked(board, king_row, king_col, attacker);
}

void board_complete_move(const struct chess_board *board, struct chess_move *move)
{
// If the starting square is already known, nothing to do
if ((*move).initialRow != -1 && (*move).initialColumn != -1) {
    return;
}

// Handle castling: king starts on e1 (white) or e8 (black)
if ((*move).castle == true) {
    if ((*board).next_move_player == PLAYER_WHITE) {
        (*move).initialRow = 0;// row  1
        (*move).newRow = 0;
    } else {
        (*move).initialRow = 7;    // row 8
        (*move).newRow = 7;
    }
    (*move).initialColumn = 4;     // column e
    return;
}

int targetRow = (*move).newRow; // declares and intizalizes the players target row, column and whos turn it is.
int targetColumn = (*move).newColumn;
int currentPlayer = (*board).next_move_player;

// Pawn moves (white and black)
if ((*move).piece_type == PIECE_PAWN) {
    if (currentPlayer == PLAYER_WHITE) {
        if ((*move).capturePiece == false) {
            // White pawn one square move up
            if (targetRow - 1 >= 0 &&
                (*board).squares[targetRow - 1][targetColumn] == 'P' &&
                (*board).squares[targetRow][targetColumn] == '.') {
                (*move).initialRow = targetRow - 1;
                (*move).initialColumn = targetColumn;
                return;
            }

            // Two squares up from starting row
            if (targetRow == 3 &&
                (*board).squares[1][targetColumn] == 'P' &&
                (*board).squares[2][targetColumn] == '.' &&
                (*board).squares[3][targetColumn] == '.') {
                (*move).initialRow = 1;
                (*move).initialColumn = targetColumn;
                return;
            }
        } else {
            // White pawn capture: one step up and one column left or right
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

            // Two squares from starting row
            if (targetRow == 4 &&
                (*board).squares[6][targetColumn] == 'p' &&
                (*board).squares[5][targetColumn] == '.' &&
                (*board).squares[4][targetColumn] == '.') {
                (*move).initialRow = 6;
                (*move).initialColumn = targetColumn;
                return;
            }
        } else {
            // Black pawn capture: one step down and one column left or right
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
    panicf("move completion error: %s pawn to %c%c\n", player_string(currentPlayer), 'a' + targetColumn, '1' + targetRow);
}

//Other Pieces

char lookingFor = '.';  // declare and intialize char lookingFor which basically looks for empty tiles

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
            continue; // not the correct piece
        }

        int rowDiff = targetRow - row;
        int colDiff = targetColumn - column;

        int legal = 0;  // 0 = not legal, 1 = legal

        // Knight moves in an 'L'
        if ((*move).piece_type == PIECE_KNIGHT) {
            if ((rowDiff == 2 && colDiff == 1) || (rowDiff == 1 && colDiff == 2)) {
                legal = 1;
            }
        }

        // Bishop moves on diagonals
        if ((*move).piece_type == PIECE_BISHOP) {
            if (rowDiff == colDiff && rowDiff != 0) {
                int stepRow = rowDiff > 0 ? 1 : -1;
                int stepCol = colDiff > 0 ? 1 : -1;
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

    // Check if squares between are empty
    int rook_col = (targetColumn == 6) ? 7 : 0;
    int step = (targetColumn == 6) ? 1 : -1;

    for (int c = 4 + step; c != rook_col; c += step) {
        if ((*board).squares[kingRow][c] != '.') {
            panicf("illegal move: %s king from e%d to %c%d\n",
                   player_string(currentPlayer),
                   kingRow + 1,
                   'a' + targetColumn,
                   kingRow + 1);
        }
    }

    // Check if king moves through or into check
    for (int c = 4; c != targetColumn + step; c += step) {
        struct chess_board test_board = *board;
        test_board.squares[kingRow][c] = (currentPlayer == PLAYER_WHITE) ? 'K' : 'k';
        if (c != 4) test_board.squares[kingRow][4] = '.';

        if (player_in_check(&test_board, currentPlayer)) {
            panicf("illegal move: %s king from e%d to %c%d\n",
                   player_string(currentPlayer),
                   kingRow + 1,
                   'a' + targetColumn,
                   kingRow + 1);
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

// Make a test board to check if move leaves king in check
struct chess_board test_board = *board;

// Handle en passant on test board
if ((*move).enPassant == true) {
    int capturedRow = (currentPlayer == PLAYER_WHITE) ? targetRow - 1 : targetRow + 1;
    test_board.squares[capturedRow][targetColumn] = '.';
    test_board.squares[targetRow][targetColumn] = piece;
    test_board.squares[startRow][startColumn] = '.';
}
// Handle promotion on test board
else if ((*move).promotion == true && (*move).piece_type == PIECE_PAWN) {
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
    test_board.squares[targetRow][targetColumn] = newPiece;
    test_board.squares[startRow][startColumn] = '.';
}
// Normal move on test board
else {
    test_board.squares[targetRow][targetColumn] = piece;
    test_board.squares[startRow][startColumn] = '.';
}

// Check if move leaves own king in check
if (player_in_check(&test_board, currentPlayer)) {
    panicf("illegal move: %s %s from %c%c to %c%c\n",
           player_string(currentPlayer),
           piece_string((*move).piece_type),
           'a' + startColumn, '1' + startRow,
           'a' + targetColumn, '1' + targetRow);
}

// If we get here, move is legal - apply it to real board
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

// Set en passant target for two-square pawn moves
(*board).enPassantColumn = -1;
if ((*move).piece_type == PIECE_PAWN && !(*move).capturePiece) {
    int rowDiff = targetRow - startRow;
    if ((currentPlayer == PLAYER_WHITE && rowDiff == 2) ||
        (currentPlayer == PLAYER_BLACK && rowDiff == -2)) {
        (*board).enPassantColumn = targetColumn;
    }
}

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
enum chess_player current_player = (*board).next_move_player;

// Check if player is in check
int in_check = player_in_check(board, current_player);

// Check if player has any legal moves
int has_legal_moves = 0;

// Try all possible moves for all pieces
for (int start_row = 0; start_row < 8 && !has_legal_moves; start_row++) {
    for (int start_col = 0; start_col < 8 && !has_legal_moves; start_col++) {
        char piece = (*board).squares[start_row][start_col];
        if (piece == '.') continue;

        // Check if piece belongs to current player
        int is_white_piece = (piece >= 'A' && piece <= 'Z');
        int is_black_piece = (piece >= 'a' && piece <= 'z');

        if ((current_player == PLAYER_WHITE && !is_white_piece) ||
            (current_player == PLAYER_BLACK && !is_black_piece)) {
            continue;
        }

        // Try all possible destination squares
        for (int target_row = 0; target_row < 8 && !has_legal_moves; target_row++) {
            for (int target_col = 0; target_col < 8 && !has_legal_moves; target_col++) {
                if (start_row == target_row && start_col == target_col) continue;

                // Create a test move
                struct chess_move test_move;
                test_move.initialRow = start_row;
                test_move.initialColumn = start_col;
                test_move.newRow = target_row;
                test_move.newColumn = target_col;

                // Determine piece type
                char piece_upper = piece;
                if (piece >= 'a' && piece <= 'z') {
                    piece_upper = piece - 'a' + 'A';
                }

                switch (piece_upper) {
                    case 'P': test_move.piece_type = PIECE_PAWN; break;
                    case 'N': test_move.piece_type = PIECE_KNIGHT; break;
                    case 'B': test_move.piece_type = PIECE_BISHOP; break;
                    case 'R': test_move.piece_type = PIECE_ROOK; break;
                    case 'Q': test_move.piece_type = PIECE_QUEEN; break;
                    case 'K': test_move.piece_type = PIECE_KING; break;
                    default: continue;
                }

                test_move.capturePiece = ((*board).squares[target_row][target_col] != '.');
                test_move.promotion = 0;
                test_move.castle = 0;
                test_move.enPassant = 0;
                test_move.promotion_piece = PIECE_QUEEN;

                // Check basic move validity
                int row_diff = target_row - start_row;
                int col_diff = target_col - start_col;
                int abs_row_diff = row_diff < 0 ? -row_diff : row_diff;
                int abs_col_diff = col_diff < 0 ? -col_diff : col_diff;

                int valid_move = 0;
                switch (test_move.piece_type) {
                    case PIECE_PAWN:
                        // Basic pawn check
                        valid_move = 1;
                        break;
                    case PIECE_KNIGHT:
                        if ((abs_row_diff == 2 && abs_col_diff == 1) ||
                            (abs_row_diff == 1 && abs_col_diff == 2)) {
                            valid_move = 1;
                        }
                        break;
                    case PIECE_BISHOP:
                        if (abs_row_diff == abs_col_diff && abs_row_diff > 0) {
                            valid_move = 1;
                        }
                        break;
                    case PIECE_ROOK:
                        if ((abs_row_diff == 0 && abs_col_diff > 0) ||
                            (abs_col_diff == 0 && abs_row_diff > 0)) {
                            valid_move = 1;
                        }
                        break;
                    case PIECE_QUEEN:
                        if ((abs_row_diff == abs_col_diff && abs_row_diff > 0) ||
                            (abs_row_diff == 0 && abs_col_diff > 0) ||
                            (abs_col_diff == 0 && abs_row_diff > 0)) {
                            valid_move = 1;
                        }
                        break;
                    case PIECE_KING:
                        if (abs_row_diff <= 1 && abs_col_diff <= 1 &&
                            (abs_row_diff + abs_col_diff > 0)) {
                            valid_move = 1;
                        }
                        break;
                }

                if (!valid_move) continue;

                // Try to apply the move to see if it's legal
                struct chess_board test_board = *board;

                // Apply the move to test board
                test_board.squares[target_row][target_col] = piece;
                test_board.squares[start_row][start_col] = '.';

                // Check if move leaves king in check
                if (!player_in_check(&test_board, current_player)) {
                    has_legal_moves = 1;
                    break;
                }
            }
        }
    }
}

// Determine game state
if (!has_legal_moves) {
    if (in_check) {
        // Checkmate
        if (current_player == PLAYER_WHITE) {
            printf("black wins by checkmate\n");
        } else {
            printf("white wins by checkmate\n");
        }
    } else {
        // Stalemate
        printf("draw by stalemate\n");
    }
} else {
    // Game continues
    printf("game incomplete\n");
}
}
