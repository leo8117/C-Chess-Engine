#include "board.h"
#include "panic.h"
#include <stdio.h>

// Simple function for absolute value
int get_abs(int x) {
    if (x < 0) {
        return -x;
    }
    return x;
}

const char *player_string(enum chess_player player) {
    if (player == PLAYER_WHITE) {
        return "white";
    } else {
        return "black";
    }
}

const char *piece_string(enum chess_piece piece) {
    if (piece == PIECE_PAWN) return "pawn";
    if (piece == PIECE_KNIGHT) return "knight";
    if (piece == PIECE_BISHOP) return "bishop";
    if (piece == PIECE_ROOK) return "rook";
    if (piece == PIECE_QUEEN) return "queen";
    if (piece == PIECE_KING) return "king";
    return "unknown";
}

void board_initialize(struct chess_board *board) {
    board->next_move_player = PLAYER_WHITE;

    // Set everything to empty dots first
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            board->squares[i][j] = '.';
        }
    }

    // Place White pieces manually
    board->squares[0][0] = 'R';
    board->squares[0][1] = 'N';
    board->squares[0][2] = 'B';
    board->squares[0][3] = 'Q';
    board->squares[0][4] = 'K';
    board->squares[0][5] = 'B';
    board->squares[0][6] = 'N';
    board->squares[0][7] = 'R';

    // Place White pawns
    for (int j = 0; j < 8; j++) {
        board->squares[1][j] = 'P';
    }

    // Place Black pieces manually
    board->squares[7][0] = 'r';
    board->squares[7][1] = 'n';
    board->squares[7][2] = 'b';
    board->squares[7][3] = 'q';
    board->squares[7][4] = 'k';
    board->squares[7][5] = 'b';
    board->squares[7][6] = 'n';
    board->squares[7][7] = 'r';

    // Place Black pawns
    for (int j = 0; j < 8; j++) {
        board->squares[6][j] = 'p';
    }

    board->castleWhiteKingside = true;
    board->castleWhiteQueenside = true;
    board->castleBlackKingside = true;
    board->castleBlackQueenside = true;
    board->enPassant = -1;
}

// Check if a square is attacked
bool is_square_attacked(const struct chess_board *board, int row, int col, enum chess_player attacker) {
    // 1. Check Pawn attacks
    if (attacker == PLAYER_WHITE) {
        // White pawn attacks from row-1 (below the target)
        int pRow = row - 1;
        if (pRow >= 0) {
            // Check left and right
            if (col - 1 >= 0 && board->squares[pRow][col - 1] == 'P') return true;
            if (col + 1 <= 7 && board->squares[pRow][col + 1] == 'P') return true;
        }
    } else {
        // Black pawn attacks from row+1 (above the target)
        int pRow = row + 1;
        if (pRow <= 7) {
            if (col - 1 >= 0 && board->squares[pRow][col - 1] == 'p') return true;
            if (col + 1 <= 7 && board->squares[pRow][col + 1] == 'p') return true;
        }
    }

    // 2. Check Knight attacks (check all 8 spots manually)
    char knightChar;
    if (attacker == PLAYER_WHITE) knightChar = 'N';
    else knightChar = 'n';

    // Up 2, Left 1
    if (row + 2 < 8 && col - 1 >= 0) { if (board->squares[row + 2][col - 1] == knightChar) return true; }
    // Up 2, Right 1
    if (row + 2 < 8 && col + 1 <= 7) { if (board->squares[row + 2][col + 1] == knightChar) return true; }
    // Down 2, Left 1
    if (row - 2 >= 0 && col - 1 >= 0) { if (board->squares[row - 2][col - 1] == knightChar) return true; }
    // Down 2, Right 1
    if (row - 2 >= 0 && col + 1 <= 7) { if (board->squares[row - 2][col + 1] == knightChar) return true; }
    // Up 1, Left 2
    if (row + 1 < 8 && col - 2 >= 0) { if (board->squares[row + 1][col - 2] == knightChar) return true; }
    // Up 1, Right 2
    if (row + 1 < 8 && col + 2 <= 7) { if (board->squares[row + 1][col + 2] == knightChar) return true; }
    // Down 1, Left 2
    if (row - 1 >= 0 && col - 2 >= 0) { if (board->squares[row - 1][col - 2] == knightChar) return true; }
    // Down 1, Right 2
    if (row - 1 >= 0 && col + 2 <= 7) { if (board->squares[row - 1][col + 2] == knightChar) return true; }

    // 3. Check King attacks (adjacent squares)
    char kingChar;
    if (attacker == PLAYER_WHITE) kingChar = 'K';
    else kingChar = 'k';

    for (int r = row - 1; r <= row + 1; r++) {
        for (int c = col - 1; c <= col + 1; c++) {
            if (r >= 0 && r < 8 && c >= 0 && c < 8) {
                if (board->squares[r][c] == kingChar) return true;
            }
        }
    }

    // 4. Check Sliding pieces (Rook, Bishop, Queen)
    char rookChar, bishopChar, queenChar;
    if (attacker == PLAYER_WHITE) {
        rookChar = 'R'; bishopChar = 'B'; queenChar = 'Q';
    } else {
        rookChar = 'r'; bishopChar = 'b'; queenChar = 'q';
    }

    // Check Up
    for (int r = row + 1; r < 8; r++) {
        char p = board->squares[r][col];
        if (p != '.') {
            if (p == rookChar || p == queenChar) return true;
            break; // blocked
        }
    }
    // Check Down
    for (int r = row - 1; r >= 0; r--) {
        char p = board->squares[r][col];
        if (p != '.') {
            if (p == rookChar || p == queenChar) return true;
            break;
        }
    }
    // Check Right
    for (int c = col + 1; c < 8; c++) {
        char p = board->squares[row][c];
        if (p != '.') {
            if (p == rookChar || p == queenChar) return true;
            break;
        }
    }
    // Check Left
    for (int c = col - 1; c >= 0; c--) {
        char p = board->squares[row][c];
        if (p != '.') {
            if (p == rookChar || p == queenChar) return true;
            break;
        }
    }

    // Check Up-Right
    for (int i = 1; row + i < 8 && col + i < 8; i++) {
        char p = board->squares[row + i][col + i];
        if (p != '.') {
            if (p == bishopChar || p == queenChar) return true;
            break;
        }
    }
    // Check Up-Left
    for (int i = 1; row + i < 8 && col - i >= 0; i++) {
        char p = board->squares[row + i][col - i];
        if (p != '.') {
            if (p == bishopChar || p == queenChar) return true;
            break;
        }
    }
    // Check Down-Right
    for (int i = 1; row - i >= 0 && col + i < 8; i++) {
        char p = board->squares[row - i][col + i];
        if (p != '.') {
            if (p == bishopChar || p == queenChar) return true;
            break;
        }
    }
    // Check Down-Left
    for (int i = 1; row - i >= 0 && col - i >= 0; i++) {
        char p = board->squares[row - i][col - i];
        if (p != '.') {
            if (p == bishopChar || p == queenChar) return true;
            break;
        }
    }

    return false;
}

bool is_in_check(const struct chess_board *board, enum chess_player player) {
    char kingChar;
    if (player == PLAYER_WHITE) kingChar = 'K';
    else kingChar = 'k';

    int kRow = -1;
    int kCol = -1;

    // Find the king
    for (int r = 0; r < 8; r++) {
        for (int c = 0; c < 8; c++) {
            if (board->squares[r][c] == kingChar) {
                kRow = r;
                kCol = c;
            }
        }
    }

    // If king is gone (shouldn't happen), assume not in check
    if (kRow == -1) return false;

    // Determine attacker
    enum chess_player attacker;
    if (player == PLAYER_WHITE) attacker = PLAYER_BLACK;
    else attacker = PLAYER_WHITE;

    return is_square_attacked(board, kRow, kCol, attacker);
}

void board_complete_move(const struct chess_board *board, struct chess_move *move) {
    if (move->initialRow != -1 && move->initialColumn != -1) return;

    // Handle Castling
    if (move->castle) {
        if (board->next_move_player == PLAYER_WHITE) {
            move->initialRow = 0;
            move->newRow = 0;
        } else {
            move->initialRow = 7;
            move->newRow = 7;
        }
        move->initialColumn = 4; // King e-file
        return;
    }

    int targetR = move->newRow;
    int targetC = move->newColumn;
    enum chess_player p = board->next_move_player;
    int foundR = -1;
    int foundC = -1;
    int count = 0;

    for (int r = 0; r < 8; r++) {
        for (int c = 0; c < 8; c++) {
            char piece = board->squares[r][c];
            if (piece == '.') continue;

            // Check color
            bool isWhite = (piece >= 'A' && piece <= 'Z');
            if (p == PLAYER_WHITE && !isWhite) continue;
            if (p == PLAYER_BLACK && isWhite) continue;

            // Check piece type
            enum chess_piece type;
            if (piece == 'P' || piece == 'p') type = PIECE_PAWN;
            else if (piece == 'N' || piece == 'n') type = PIECE_KNIGHT;
            else if (piece == 'B' || piece == 'b') type = PIECE_BISHOP;
            else if (piece == 'R' || piece == 'r') type = PIECE_ROOK;
            else if (piece == 'Q' || piece == 'q') type = PIECE_QUEEN;
            else if (piece == 'K' || piece == 'k') type = PIECE_KING;
            
            if (type != move->piece_type) continue;

            // Check hints
            if (move->initialRow != -1 && move->initialRow != r) continue;
            if (move->initialColumn != -1 && move->initialColumn != c) continue;

            // Check Logic
            int dr = targetR - r;
            int dc = targetC - c;
            int absDr = get_abs(dr);
            int absDc = get_abs(dc);
            bool possible = false;

            if (type == PIECE_KNIGHT) {
                if ((absDr == 2 && absDc == 1) || (absDr == 1 && absDc == 2)) possible = true;
            } 
            else if (type == PIECE_ROOK) {
                if (dr == 0 || dc == 0) possible = true;
            } 
            else if (type == PIECE_BISHOP) {
                if (absDr == absDc) possible = true;
            } 
            else if (type == PIECE_QUEEN) {
                if (absDr == absDc || dr == 0 || dc == 0) possible = true;
            } 
            else if (type == PIECE_KING) {
                if (absDr <= 1 && absDc <= 1) possible = true;
            } 
            else if (type == PIECE_PAWN) {
                int forward;
                if (p == PLAYER_WHITE) forward = 1; else forward = -1;

                if (move->capturePiece) {
                    if (dr == forward && absDc == 1) possible = true;
                } else {
                    if (dc == 0) {
                        if (dr == forward) possible = true;
                        int startRank = (p == PLAYER_WHITE) ? 1 : 6;
                        if (r == startRank && dr == 2 * forward) possible = true;
                    }
                }
            }

            if (possible) {
                // Check Path Blockage
                bool blocked = false;
                if (type == PIECE_ROOK || type == PIECE_BISHOP || type == PIECE_QUEEN) {
                    int stepR = 0; if (dr > 0) stepR = 1; else if (dr < 0) stepR = -1;
                    int stepC = 0; if (dc > 0) stepC = 1; else if (dc < 0) stepC = -1;
                    
                    int curR = r + stepR;
                    int curC = c + stepC;
                    while (curR != targetR || curC != targetC) {
                        if (board->squares[curR][curC] != '.') { blocked = true; break; }
                        curR += stepR;
                        curC += stepC;
                    }
                }
                if (type == PIECE_PAWN) {
                    if (!move->capturePiece) {
                        if (board->squares[targetR][targetC] != '.') blocked = true;
                        if (get_abs(dr) == 2) {
                            int forward = (p == PLAYER_WHITE) ? 1 : -1;
                            if (board->squares[r + forward][c] != '.') blocked = true;
                        }
                    } else {
                        // En Passant check
                        if (board->squares[targetR][targetC] == '.') {
                            int epRank = (p == PLAYER_WHITE) ? 5 : 2;
                            if (board->enPassant != targetC || targetR != epRank) blocked = true;
                        }
                    }
                }

                if (!blocked) {
                    // Check if move causes Check
                    struct chess_board temp = *board;
                    temp.squares[targetR][targetC] = temp.squares[r][c];
                    temp.squares[r][c] = '.';
                    
                    if (!is_in_check(&temp, p)) {
                        foundR = r;
                        foundC = c;
                        count++;
                    }
                }
            }
        }
    }

    if (count != 1) {
        panicf("move completion error: %s %s to %c%d\n", player_string(p), piece_string(move->piece_type), 'a' + targetC, 1 + targetR);
    }
    move->initialRow = foundR;
    move->initialColumn = foundC;
}

// Logic to apply a move without checking legality (assumes checked already)
bool internal_apply(struct chess_board *board, const struct chess_move *move) {
    int r1 = move->initialRow;
    int c1 = move->initialColumn;
    int r2 = move->newRow;
    int c2 = move->newColumn;
    enum chess_player p = board->next_move_player;

    if (move->castle) {
        int row = (p == PLAYER_WHITE) ? 0 : 7;
        
        // Cannot castle out of check
        if (is_in_check(board, p)) return false;

        // Path check
        int dir;
        if (c2 == 6) dir = 1; else dir = -1; // King side vs Queen side

        for (int i = 1; i <= 2; i++) {
            int checkCol = 4 + (i * dir);
            if (board->squares[row][checkCol] != '.') return false;
            
            // Check safety
            struct chess_board temp = *board;
            temp.squares[row][checkCol] = temp.squares[row][4];
            temp.squares[row][4] = '.';
            if (is_in_check(&temp, p)) return false;
        }

        // Move King
        board->squares[row][c2] = board->squares[row][4];
        board->squares[row][4] = '.';
        
        // Move Rook
        int oldRookCol = (c2 == 6) ? 7 : 0;
        int newRookCol = (c2 == 6) ? 5 : 3;
        board->squares[row][newRookCol] = board->squares[row][oldRookCol];
        board->squares[row][oldRookCol] = '.';
    } else {
        // En Passant Capture
        if (move->piece_type == PIECE_PAWN && move->capturePiece && board->squares[r2][c2] == '.') {
            if (p == PLAYER_WHITE) board->squares[r2 - 1][c2] = '.';
            else board->squares[r2 + 1][c2] = '.';
        }

        // Move Piece
        board->squares[r2][c2] = board->squares[r1][c1];
        board->squares[r1][c1] = '.';

        // Promotion
        if (move->promotion) {
            char pc;
            if (move->promotion_piece == PIECE_QUEEN) pc = 'Q';
            else if (move->promotion_piece == PIECE_ROOK) pc = 'R';
            else if (move->promotion_piece == PIECE_BISHOP) pc = 'B';
            else pc = 'N'; // Knight

            if (p == PLAYER_BLACK) pc += 32; // Lowercase
            board->squares[r2][c2] = pc;
        }
    }

    // Castling Rights
    if (r1 == 0 && c1 == 0) board->castleWhiteQueenside = false;
    if (r1 == 0 && c1 == 7) board->castleWhiteKingside = false;
    if (r1 == 7 && c1 == 0) board->castleBlackQueenside = false;
    if (r1 == 7 && c1 == 7) board->castleBlackKingside = false;
    
    if (move->piece_type == PIECE_KING) {
        if (p == PLAYER_WHITE) { board->castleWhiteKingside = false; board->castleWhiteQueenside = false; }
        else { board->castleBlackKingside = false; board->castleBlackQueenside = false; }
    }

    // En Passant Flag
    board->enPassant = -1;
    if (move->piece_type == PIECE_PAWN && get_abs(r2 - r1) == 2) {
        board->enPassant = c1;
    }

    return true;
}

void board_apply_move(struct chess_board *board, const struct chess_move *move) {
    struct chess_board temp = *board;
    
    // Check strictly for legality
    bool legalApply = internal_apply(&temp, move);
    bool inCheck = is_in_check(&temp, board->next_move_player);

    if (!legalApply || inCheck) {
        if (move->castle) {
            int row = (board->next_move_player == PLAYER_WHITE) ? 1 : 8;
            char colChar = (move->newColumn == 6) ? 'g' : 'c';
            panicf("illegal move: %s king from e%d to %c%d\n", player_string(board->next_move_player), row, colChar, row);
        } else {
            panicf("illegal move: %s %s from %c%d to %c%d\n", 
                   player_string(board->next_move_player), piece_string(move->piece_type), 
                   'a' + move->initialColumn, 1 + move->initialRow, 
                   'a' + move->newColumn, 1 + move->newRow);
        }
    }

    internal_apply(board, move);

    // Switch turns
    if (board->next_move_player == PLAYER_WHITE) {
        board->next_move_player = PLAYER_BLACK;
    } else {
        board->next_move_player = PLAYER_WHITE;
    }
}

bool has_any_legal_move(const struct chess_board *board) {
    enum chess_player p = board->next_move_player;

    // Check ALL pieces
    for (int r1 = 0; r1 < 8; r1++) {
        for (int c1 = 0; c1 < 8; c1++) {
            char piece = board->squares[r1][c1];
            if (piece == '.') continue;

            bool isWhite = (piece >= 'A' && piece <= 'Z');
            if (p == PLAYER_WHITE && !isWhite) continue;
            if (p == PLAYER_BLACK && isWhite) continue;

            // Type check
            enum chess_piece type;
            if (piece == 'P' || piece == 'p') type = PIECE_PAWN;
            else if (piece == 'N' || piece == 'n') type = PIECE_KNIGHT;
            else if (piece == 'B' || piece == 'b') type = PIECE_BISHOP;
            else if (piece == 'R' || piece == 'r') type = PIECE_ROOK;
            else if (piece == 'Q' || piece == 'q') type = PIECE_QUEEN;
            else type = PIECE_KING;

            // Try ALL destinations
            for (int r2 = 0; r2 < 8; r2++) {
                for (int c2 = 0; c2 < 8; c2++) {
                    if (r1 == r2 && c1 == c2) continue;

                    struct chess_move testMove;
                    testMove.initialRow = r1;
                    testMove.initialColumn = c1;
                    testMove.newRow = r2;
                    testMove.newColumn = c2;
                    testMove.piece_type = type;
                    testMove.castle = false;
                    testMove.promotion = false;
                    
                    if (board->squares[r2][c2] != '.') testMove.capturePiece = true;
                    else testMove.capturePiece = false;

                    // Skip friendly fire
                    if (testMove.capturePiece) {
                        char dest = board->squares[r2][c2];
                        bool dWhite = (dest >= 'A' && dest <= 'Z');
                        if (p == PLAYER_WHITE && dWhite) continue;
                        if (p == PLAYER_BLACK && !dWhite) continue;
                    }

                    // 1. Geometry
                    int dr = r2 - r1;
                    int dc = c2 - c1;
                    int adr = get_abs(dr);
                    int adc = get_abs(dc);
                    bool geo = false;

                    if (type == PIECE_KNIGHT) { if ((adr==2 && adc==1) || (adr==1 && adc==2)) geo = true; }
                    else if (type == PIECE_ROOK) { if (dr==0 || dc==0) geo = true; }
                    else if (type == PIECE_BISHOP) { if (adr==adc) geo = true; }
                    else if (type == PIECE_QUEEN) { if (adr==adc || dr==0 || dc==0) geo = true; }
                    else if (type == PIECE_KING) { if (adr<=1 && adc<=1) geo = true; }
                    else if (type == PIECE_PAWN) {
                        int fwd = (p == PLAYER_WHITE) ? 1 : -1;
                        if (testMove.capturePiece) { if (dr == fwd && adc == 1) geo = true; }
                        else if (dc == 0) {
                            if (dr == fwd) geo = true;
                            if (r1 == ((p==PLAYER_WHITE)?1:6) && dr == 2*fwd) geo = true;
                        }
                    }

                    if (!geo) continue;

                    // 2. Blockage
                    bool blocked = false;
                    if (type == PIECE_ROOK || type == PIECE_BISHOP || type == PIECE_QUEEN) {
                        int sr = 0; if (dr>0) sr=1; else if (dr<0) sr=-1;
                        int sc = 0; if (dc>0) sc=1; else if (dc<0) sc=-1;
                        int cr = r1 + sr;
                        int cc = c1 + sc;
                        while (cr != r2 || cc != c2) {
                            if (board->squares[cr][cc] != '.') { blocked = true; break; }
                            cr += sr; cc += sc;
                        }
                    }
                    if (type == PIECE_PAWN && !testMove.capturePiece) {
                        if (board->squares[r2][c2] != '.') blocked = true;
                        if (adr == 2) {
                            int fwd = (p == PLAYER_WHITE) ? 1 : -1;
                            if (board->squares[r1+fwd][c1] != '.') blocked = true;
                        }
                    }
                    if (blocked) continue;

                    // 3. Safety
                    struct chess_board temp = *board;
                    temp.squares[r2][c2] = temp.squares[r1][c1];
                    temp.squares[r1][c1] = '.';
                    
                    if (!is_in_check(&temp, p)) return true;
                }
            }
        }
    }
    return false;
}

void board_summarize(const struct chess_board *board) {
    // board_print(board); // Debug only
    bool check = is_in_check(board, board->next_move_player);
    bool move = has_any_legal_move(board);

    if (!move) {
        if (check) {
            if (board->next_move_player == PLAYER_WHITE) printf("black wins by checkmate\n");
            else printf("white wins by checkmate\n");
        } else {
            printf("draw by stalemate\n");
        }
    } else {
        printf("game incomplete\n");
    }
}

void board_print(const struct chess_board *board) {
    for (int r = 7; r >= 0; r--) {
        printf("%d ", r + 1);
        for (int c = 0; c < 8; c++) printf("%c ", board->squares[r][c]);
        printf("\n");
    }
    printf("  a b c d e f g h\n");
}
