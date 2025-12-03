#include "board.h"
#include "panic.h"
#include <stdio.h>

int get_abs(int x)
{
    if (x < 0)
    {
        return -x;
    }
    return x;
}

const char *player_string(enum chess_player player)
{
    if (player == PLAYER_WHITE)
    {
        return "white";
    }
    else
    {
        return "black";
    }
}

const char *piece_string(enum chess_piece piece)
{
    if (piece == PIECE_PAWN) return "pawn";
    if (piece == PIECE_KNIGHT) return "knight";
    if (piece == PIECE_BISHOP) return "bishop";
    if (piece == PIECE_ROOK) return "rook";
    if (piece == PIECE_QUEEN) return "queen";
    if (piece == PIECE_KING) return "king";
    return "unknown";
}

void board_initialize(struct chess_board *board)
{
    board->next_move_player = PLAYER_WHITE;

    // clear the board first
    for (int i = 0; i < 8; i++)
    {
        for (int j = 0; j < 8; j++)
        {
            board->squares[i][j] = '.';
        }
    }

    // white pieces
    board->squares[0][0] = 'R'; 
    board->squares[0][1] = 'N'; 
    board->squares[0][2] = 'B';
    board->squares[0][3] = 'Q'; 
    board->squares[0][4] = 'K'; 
    board->squares[0][5] = 'B';
    board->squares[0][6] = 'N'; 
    board->squares[0][7] = 'R';
    
    // white pawns
    for (int j = 0; j < 8; j++)
    {
        board->squares[1][j] = 'P';
    }

    // black pieces
    board->squares[7][0] = 'r'; 
    board->squares[7][1] = 'n'; 
    board->squares[7][2] = 'b';
    board->squares[7][3] = 'q'; 
    board->squares[7][4] = 'k'; 
    board->squares[7][5] = 'b';
    board->squares[7][6] = 'n'; 
    board->squares[7][7] = 'r';

    // black pawns
    for (int j = 0; j < 8; j++)
    {
        board->squares[6][j] = 'p';
    }

    board->castleWhiteKingside = true;
    board->castleWhiteQueenside = true;
    board->castleBlackKingside = true;
    board->castleBlackQueenside = true;
    board->enPassant = -1;
}

bool UnderAttack(const struct chess_board *board, int row, int col, enum chess_player attacker)
{
    // check pawns first
    if (attacker == PLAYER_WHITE)
    {
        int pRow = row - 1;
        if (pRow >= 0)
        {
            if (col - 1 >= 0 && board->squares[pRow][col - 1] == 'P') return true;
            if (col + 1 <= 7 && board->squares[pRow][col + 1] == 'P') return true;
        }
    }
    else
    {
        int pRow = row + 1;
        if (pRow <= 7)
        {
            if (col - 1 >= 0 && board->squares[pRow][col - 1] == 'p') return true;
            if (col + 1 <= 7 && board->squares[pRow][col + 1] == 'p') return true;
        }
    }

    // check knights
    char knightChar;
    if (attacker == PLAYER_WHITE) knightChar = 'N'; else knightChar = 'n';

    int kMoves[8][2] = { {2,1}, {2,-1}, {-2,1}, {-2,-1}, {1,2}, {1,-2}, {-1,2}, {-1,-2} };
    
    for (int i = 0; i < 8; i++)
    {
        int r = row + kMoves[i][0];
        int c = col + kMoves[i][1];
        
        if (r >= 0 && r < 8 && c >= 0 && c < 8)
        {
            if (board->squares[r][c] == knightChar)
            {
                return true;
            }
        }
    }

    // check king
    char kingChar;
    if (attacker == PLAYER_WHITE) kingChar = 'K'; else kingChar = 'k';

    for (int r = row - 1; r <= row + 1; r++)
    {
        for (int c = col - 1; c <= col + 1; c++)
        {
            if (r == row && c == col) continue;
            if (r >= 0 && r < 8 && c >= 0 && c < 8)
            {
                if (board->squares[r][c] == kingChar) return true;
            }
        }
    }

    // check sliding pieces (rook, bishop, queen)
    char rookChar, bishopChar, queenChar;
    if (attacker == PLAYER_WHITE)
    {
        rookChar = 'R'; bishopChar = 'B'; queenChar = 'Q';
    }
    else
    {
        rookChar = 'r'; bishopChar = 'b'; queenChar = 'q';
    }

    // straight lines up
    for (int r = row + 1; r < 8; r++)
    {
        char p = board->squares[r][col];
        if (p != '.')
        {
            if (p == rookChar || p == queenChar) return true;
            break; 
        }
    }
    // down
    for (int r = row - 1; r >= 0; r--)
    {
        char p = board->squares[r][col];
        if (p != '.')
        {
            if (p == rookChar || p == queenChar) return true;
            break;
        }
    }
    // right
    for (int c = col + 1; c < 8; c++)
    {
        char p = board->squares[row][c];
        if (p != '.')
        {
            if (p == rookChar || p == queenChar) return true;
            break;
        }
    }
    // left
    for (int c = col - 1; c >= 0; c--)
    {
        char p = board->squares[row][c];
        if (p != '.')
        {
            if (p == rookChar || p == queenChar) return true;
            break;
        }
    }

    // diagonals up and right
    for (int i = 1; row + i < 8 && col + i < 8; i++)
    {
        char p = board->squares[row + i][col + i];
        if (p != '.')
        {
            if (p == bishopChar || p == queenChar) return true;
            break;
        }
    }
    // up and left
    for (int i = 1; row + i < 8 && col - i >= 0; i++)
    {
        char p = board->squares[row + i][col - i];
        if (p != '.')
        {
            if (p == bishopChar || p == queenChar) return true;
            break;
        }
    }
    // down and right
    for (int i = 1; row - i >= 0 && col + i < 8; i++)
    {
        char p = board->squares[row - i][col + i];
        if (p != '.')
        {
            if (p == bishopChar || p == queenChar) return true;
            break;
        }
    }
    // down and left
    for (int i = 1; row - i >= 0 && col - i >= 0; i++)
    {
        char p = board->squares[row - i][col - i];
        if (p != '.')
        {
            if (p == bishopChar || p == queenChar) return true;
            break;
        }
    }

    return false;
}

bool is_in_check(const struct chess_board *board, enum chess_player player)
{
    char kingChar;
    if (player == PLAYER_WHITE) kingChar = 'K'; else kingChar = 'k';

    // find the king
    int kRow = -1;
    int kCol = -1;

    for (int r = 0; r < 8; r++)
    {
        for (int c = 0; c < 8; c++)
        {
            if (board->squares[r][c] == kingChar)
            {
                kRow = r;
                kCol = c;
            }
        }
    }

    if (kRow == -1) return false;

    enum chess_player attacker;
    if (player == PLAYER_WHITE) attacker = PLAYER_BLACK; else attacker = PLAYER_WHITE;

    return UnderAttack(board, kRow, kCol, attacker);
}

void board_complete_move(const struct chess_board *board, struct chess_move *move)
{
    if (move->initialRow != -1 && move->initialColumn != -1) return;

    // special case for castling
    if (move->castle == true)
    {
        if (board->next_move_player == PLAYER_WHITE)
        {
            move->initialRow = 0;
            move->newRow = 0;
        }
        else
        {
            move->initialRow = 7;
            move->newRow = 7;
        }
        move->initialColumn = 4;
        return;
    }

    int targetR = move->newRow;
    int targetC = move->newColumn;
    enum chess_player currentPlayer = board->next_move_player;

    int foundR = -1;
    int foundC = -1;
    int matchCount = 0;

    // go through the board to find the piece
    for (int r = 0; r < 8; r++)
    {
        for (int c = 0; c < 8; c++)
        {
            char p = board->squares[r][c];
            if (p == '.') continue;

            // check if it's our piece
            bool isWhite = (p >= 'A' && p <= 'Z');
            if (currentPlayer == PLAYER_WHITE && !isWhite) continue;
            if (currentPlayer == PLAYER_BLACK && isWhite) continue;

            // match the piece type
            enum chess_piece type;
            if (p == 'P' || p == 'p') type = PIECE_PAWN;
            else if (p == 'N' || p == 'n') type = PIECE_KNIGHT;
            else if (p == 'B' || p == 'b') type = PIECE_BISHOP;
            else if (p == 'R' || p == 'r') type = PIECE_ROOK;
            else if (p == 'Q' || p == 'q') type = PIECE_QUEEN;
            else if (p == 'K' || p == 'k') type = PIECE_KING;

            if (type != move->piece_type) continue;

            // check if it matches the hint
            if (move->initialRow != -1 && move->initialRow != r) continue;
            if (move->initialColumn != -1 && move->initialColumn != c) continue;

            // check movement rules
            int dr = targetR - r;
            int dc = targetC - c;
            int absDr = get_abs(dr);
            int absDc = get_abs(dc);
            bool logicOK = false;

            if (type == PIECE_KNIGHT)
            {
                if ((absDr == 2 && absDc == 1) || (absDr == 1 && absDc == 2)) logicOK = true;
            }
            else if (type == PIECE_ROOK)
            {
                if (dr == 0 || dc == 0) logicOK = true;
            }
            else if (type == PIECE_BISHOP)
            {
                if (absDr == absDc) logicOK = true;
            }
            else if (type == PIECE_QUEEN)
            {
                if (absDr == absDc || dr == 0 || dc == 0) logicOK = true;
            }
            else if (type == PIECE_KING)
            {
                if (absDr <= 1 && absDc <= 1) logicOK = true;
            }
            else if (type == PIECE_PAWN)
            {
                int forward;
                if (currentPlayer == PLAYER_WHITE) forward = 1; else forward = -1;

                if (move->capturePiece == true)
                {
                    if (dr == forward && absDc == 1) logicOK = true;
                }
                else
                {
                    if (dc == 0)
                    {
                        if (dr == forward) logicOK = true;
                        // check double push
                        int startRank;
                        if (currentPlayer == PLAYER_WHITE) startRank = 1; else startRank = 6;
                        if (r == startRank && dr == 2 * forward) logicOK = true;
                    }
                }
            }

            if (logicOK)
            {
                // make sure path isn't blocked
                bool blocked = false;
                
                if (type == PIECE_ROOK || type == PIECE_BISHOP || type == PIECE_QUEEN)
                {
                    int stepR = 0; 
                    if (dr > 0) stepR = 1; else if (dr < 0) stepR = -1;
                    int stepC = 0; 
                    if (dc > 0) stepC = 1; else if (dc < 0) stepC = -1;

                    int curR = r + stepR;
                    int curC = c + stepC;
                    while (curR != targetR || curC != targetC)
                    {
                        if (board->squares[curR][curC] != '.')
                        {
                            blocked = true;
                            break;
                        }
                        curR += stepR;
                        curC += stepC;
                    }
                }
                
                if (type == PIECE_PAWN)
                {
                    if (!move->capturePiece)
                    {
                        if (board->squares[targetR][targetC] != '.') blocked = true;
                        if (get_abs(dr) == 2)
                        {
                            int forward;
                            if (currentPlayer == PLAYER_WHITE) forward = 1; else forward = -1;
                            if (board->squares[r + forward][c] != '.') blocked = true;
                        }
                    }
                    else
                    {
                        // en passant check
                        if (board->squares[targetR][targetC] == '.')
                        {
                            int epRank;
                            if (currentPlayer == PLAYER_WHITE) epRank = 5; else epRank = 2;
                            if (board->enPassant != targetC || targetR != epRank)
                            {
                                blocked = true;
                            }
                        }
                    }
                }

                if (!blocked)
                {
                    // simulate move to see if safe
                    struct chess_board temp = *board;
                    temp.squares[targetR][targetC] = temp.squares[r][c];
                    temp.squares[r][c] = '.';
                    
                    if (is_in_check(&temp, currentPlayer) == false)
                    {
                        foundR = r;
                        foundC = c;
                        matchCount++;
                    }
                }
            }
        }
    }

    if (matchCount == 0)
    {
        panicf("move completion error: %s %s to %c%d\n", player_string(currentPlayer), piece_string(move->piece_type), 'a' + targetC, 1 + targetR);
    }
    if (matchCount > 1)
    {
        panicf("move completion error: %s %s to %c%d (ambiguous)\n", player_string(currentPlayer), piece_string(move->piece_type), 'a' + targetC, 1 + targetR);
    }

    move->initialRow = foundR;
    move->initialColumn = foundC;
}

void board_apply_move(struct chess_board *board, const struct chess_move *move)
{
    // make a copy to check if move is legal
    struct chess_board temp = *board;
    bool isLegal = true;

    int r1 = move->initialRow;
    int c1 = move->initialColumn;
    int r2 = move->newRow;
    int c2 = move->newColumn;
    enum chess_player p = temp.next_move_player;

    // apply move on temp board
    if (move->castle == true)
    {
        int row;
        if (p == PLAYER_WHITE) row = 0; else row = 7;

        if (is_in_check(&temp, p)) isLegal = false;

        int dir;
        if (c2 == 6) dir = 1; else dir = -1;

        for (int i = 1; i <= 2; i++)
        {
            int checkCol = 4 + (i * dir);
            if (temp.squares[row][checkCol] != '.') isLegal = false;
            
            struct chess_board t2 = temp;
            t2.squares[row][checkCol] = t2.squares[row][4];
            t2.squares[row][4] = '.';
            if (is_in_check(&t2, p)) isLegal = false;
        }

        if (isLegal)
        {
            temp.squares[row][c2] = temp.squares[row][4];
            temp.squares[row][4] = '.';
            int oldRook, newRook;
            if (c2 == 6) { oldRook = 7; newRook = 5; } else { oldRook = 0; newRook = 3; }
            temp.squares[row][newRook] = temp.squares[row][oldRook];
            temp.squares[row][oldRook] = '.';
        }
    }
    else
    {
        if (move->piece_type == PIECE_PAWN && move->capturePiece && temp.squares[r2][c2] == '.')
        {
            if (p == PLAYER_WHITE) temp.squares[r2 - 1][c2] = '.';
            else temp.squares[r2 + 1][c2] = '.';
        }
        temp.squares[r2][c2] = temp.squares[r1][c1];
        temp.squares[r1][c1] = '.';
    }

    // check if move was bad
    if (isLegal == false || is_in_check(&temp, board->next_move_player))
    {
        if (move->castle)
        {
             int row;
             if (board->next_move_player == PLAYER_WHITE) row = 1; else row = 8;
             char colChar;
             if (move->newColumn == 6) colChar = 'g'; else colChar = 'c';
             panicf("illegal move: %s king from e%d to %c%d\n", player_string(board->next_move_player), row, colChar, row);
        }
        else
        {
             panicf("illegal move: %s %s from %c%d to %c%d\n", 
                    player_string(board->next_move_player), piece_string(move->piece_type), 
                    'a' + move->initialColumn, 1 + move->initialRow, 
                    'a' + move->newColumn, 1 + move->newRow);
        }
    }

    // move is valid apply to real board
    r1 = move->initialRow;
    c1 = move->initialColumn;
    r2 = move->newRow;
    c2 = move->newColumn;
    p = board->next_move_player;

    if (move->castle == true)
    {
        int row;
        if (p == PLAYER_WHITE) row = 0; else row = 7;

        board->squares[row][c2] = board->squares[row][4];
        board->squares[row][4] = '.';
        
        int oldRook, newRook;
        if (c2 == 6) { oldRook = 7; newRook = 5; } else { oldRook = 0; newRook = 3; }
        board->squares[row][newRook] = board->squares[row][oldRook];
        board->squares[row][oldRook] = '.';
    }
    else
    {
        // handle en passant capture
        if (move->piece_type == PIECE_PAWN && move->capturePiece && board->squares[r2][c2] == '.')
        {
            if (p == PLAYER_WHITE) board->squares[r2 - 1][c2] = '.';
            else board->squares[r2 + 1][c2] = '.';
        }

        // move piece
        board->squares[r2][c2] = board->squares[r1][c1];
        board->squares[r1][c1] = '.';

        // handle promotion
        if (move->promotion)
        {
            char pc;
            if (move->promotion_piece == PIECE_QUEEN) pc = 'Q';
            else if (move->promotion_piece == PIECE_ROOK) pc = 'R';
            else if (move->promotion_piece == PIECE_BISHOP) pc = 'B';
            else pc = 'N'; 

            if (p == PLAYER_BLACK) pc += 32; 
            board->squares[r2][c2] = pc;
        }
    }

    // update castling flags
    if (r1 == 0 && c1 == 0) board->castleWhiteQueenside = false;
    if (r1 == 0 && c1 == 7) board->castleWhiteKingside = false;
    if (r1 == 7 && c1 == 0) board->castleBlackQueenside = false;
    if (r1 == 7 && c1 == 7) board->castleBlackKingside = false;
    
    if (move->piece_type == PIECE_KING)
    {
        if (p == PLAYER_WHITE) { board->castleWhiteKingside = false; board->castleWhiteQueenside = false; }
        else { board->castleBlackKingside = false; board->castleBlackQueenside = false; }
    }

    // set en passant
    board->enPassant = -1;
    if (move->piece_type == PIECE_PAWN && get_abs(r2 - r1) == 2)
    {
        board->enPassant = c1;
    }

    // change turn
    if (board->next_move_player == PLAYER_WHITE)
    {
        board->next_move_player = PLAYER_BLACK;
    }
    else
    {
        board->next_move_player = PLAYER_WHITE;
    }
}

bool has_any_legal_move(const struct chess_board *board)
{
    enum chess_player p = board->next_move_player;

    // check every square
    for (int r1 = 0; r1 < 8; r1++)
    {
        for (int c1 = 0; c1 < 8; c1++)
        {
            char piece = board->squares[r1][c1];
            if (piece == '.') continue;

            bool isWhite = (piece >= 'A' && piece <= 'Z');
            if (p == PLAYER_WHITE && !isWhite) continue;
            if (p == PLAYER_BLACK && isWhite) continue;

            enum chess_piece type;
            if (piece == 'P' || piece == 'p') type = PIECE_PAWN;
            else if (piece == 'N' || piece == 'n') type = PIECE_KNIGHT;
            else if (piece == 'B' || piece == 'b') type = PIECE_BISHOP;
            else if (piece == 'R' || piece == 'r') type = PIECE_ROOK;
            else if (piece == 'Q' || piece == 'q') type = PIECE_QUEEN;
            else type = PIECE_KING;

            // try every move
            for (int r2 = 0; r2 < 8; r2++)
            {
                for (int c2 = 0; c2 < 8; c2++)
                {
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

                    if (testMove.capturePiece)
                    {
                        char dest = board->squares[r2][c2];
                        bool destWhite = (dest >= 'A' && dest <= 'Z');
                        if (p == PLAYER_WHITE && destWhite) continue;
                        if (p == PLAYER_BLACK && !destWhite) continue;
                    }

                    int dr = r2 - r1;
                    int dc = c2 - c1;
                    int absDr = get_abs(dr);
                    int absDc = get_abs(dc);
                    bool geomOK = false;

                    if (type == PIECE_KNIGHT)
                    {
                        if ((absDr==2 && absDc==1) || (absDr==1 && absDc==2)) geomOK = true;
                    }
                    else if (type == PIECE_ROOK) { if (dr==0 || dc==0) geomOK = true; }
                    else if (type == PIECE_BISHOP) { if (absDr == absDc) geomOK = true; }
                    else if (type == PIECE_QUEEN) { if (absDr == absDc || dr==0 || dc==0) geomOK = true; }
                    else if (type == PIECE_KING) { if (absDr <= 1 && absDc <= 1) geomOK = true; }
                    else if (type == PIECE_PAWN)
                    {
                        int fwd;
                        if (p == PLAYER_WHITE) fwd = 1; else fwd = -1;
                        if (testMove.capturePiece)
                        {
                            if (dr == fwd && absDc == 1) geomOK = true;
                        }
                        else
                        {
                            if (dc == 0)
                            {
                                if (dr == fwd) geomOK = true;
                                int startRank;
                                if (p == PLAYER_WHITE) startRank = 1; else startRank = 6;
                                if (r1 == startRank && dr == 2 * fwd) geomOK = true;
                            }
                        }
                    }

                    if (!geomOK) continue;

                    bool blocked = false;
                    if (type == PIECE_ROOK || type == PIECE_BISHOP || type == PIECE_QUEEN)
                    {
                        int sR = 0; if (dr>0) sR=1; else if (dr<0) sR=-1;
                        int sC = 0; if (dc>0) sC=1; else if (dc<0) sC=-1;
                        int curR = r1 + sR;
                        int curC = c1 + sC;
                        while (curR != r2 || curC != c2)
                        {
                            if (board->squares[curR][curC] != '.') { blocked = true; break; }
                            curR += sR; curC += sC;
                        }
                    }
                    if (type == PIECE_PAWN && !testMove.capturePiece)
                    {
                        if (board->squares[r2][c2] != '.') blocked = true;
                        if (absDr == 2)
                        {
                            int fwd;
                            if (p == PLAYER_WHITE) fwd = 1; else fwd = -1;
                            if (board->squares[r1+fwd][c1] != '.') blocked = true;
                        }
                    }
                    if (blocked) continue;

                    // check if move is safe
                    struct chess_board temp = *board;
                    temp.squares[r2][c2] = temp.squares[r1][c1];
                    temp.squares[r1][c1] = '.';
                    
                    if (is_in_check(&temp, p) == false)
                    {
                        return true;
                    }
                }
            }
        }
    }
    return false;
}

void board_summarize(const struct chess_board *board)
{
    // board_print(board); // uncomment for testing
    bool check = is_in_check(board, board->next_move_player);
    bool canMove = has_any_legal_move(board);

    if (canMove == false)
    {
        if (check == true)
        {
            if (board->next_move_player == PLAYER_WHITE) printf("black wins by checkmate\n");
            else printf("white wins by checkmate\n");
        }
        else
        {
            printf("draw by stalemate\n");
        }
    }
    else
    {
        printf("game incomplete\n");
    }
}
