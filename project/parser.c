#include "parser.h"
#include "panic.h"
#include <stdio.h>

bool parse_move(struct chess_move *move)
{
    char c;

    // Get the first character of the move, ignoring any initial spaces.
    do {
        c = getc(stdin);
    } while (c == ' ');

    // Check if we are at the end of input (blank line).
    if (c == '\n' || c == '\r') {
        return false;
    }

    // Reset move fields for this new move.
    (*move).initialColumn   = -1;
    (*move).initialRow      = -1;
    (*move).capturePiece    = false;
    (*move).promotion       = false;
    (*move).castle          = false;
    (*move).enPassant       = false;
    (*move).promotion_piece = PIECE_QUEEN;  // default, used only if promotion == true

    switch (c)
    {
        // ---------------------------
        // Castling (you use 'C')
        // Example: C--K (kingside), C--Q (queenside)
        // ---------------------------
        case 'C':
        {
            char dash1 = getc(stdin);   // should be '-'
            char dash2 = getc(stdin);   // should be '-'
            char side  = getc(stdin);   // 'K' or 'Q'

            if (dash1 != '-' || dash2 != '-') {
                panicf("parse error: invalid castle format\n");
            }

            (*move).piece_type = PIECE_KING;
            (*move).castle = true;

            if (side == 'K') {
                (*move).newColumn = 6;  // final king file g
                (*move).newRow    = -1; // filled in board_complete_move
                return true;
            }
            if (side == 'Q') {
                (*move).newColumn = 2;  // final king file c
                (*move).newRow    = -1;
                return true;
            }

            panicf("parse error: castle must end in K or Q\n");
        }

        // ---------------------------------
        // Piece moves: K Q R B N
        // Example: Nf3, Qd1, Bc4
        // ---------------------------------
        case 'K':
        case 'Q':
        case 'R':
        case 'B':
        case 'N':
        {
            switch (c) {
                case 'K': (*move).piece_type = PIECE_KING;   break;
                case 'Q': (*move).piece_type = PIECE_QUEEN;  break;
                case 'R': (*move).piece_type = PIECE_ROOK;   break;
                case 'B': (*move).piece_type = PIECE_BISHOP; break;
                case 'N': (*move).piece_type = PIECE_KNIGHT; break;
            }

            // For this version, we only support simple moves like Nf3, Qh5 (no "Nxe5" etc.)
            char file = getc(stdin);            // destination file
            if (file < 'a' || file > 'h') {
                panicf("parse error: invalid file '%c'\n", file);
            }

            char rank = getc(stdin);            // destination rank
            if (rank < '1' || rank > '8') {
                panicf("parse error: invalid rank '%c'\n", rank);
            }

            (*move).newColumn = file - 'a';     // 'a'..'h' → 0..7
            (*move).newRow    = rank - '1';     // '1'..'8' → 0..7

            // Eat the rest of the line (so next move starts fresh)
            char tail = getc(stdin);
            while (tail != '\n' && tail != '\r' && tail != EOF) {
                tail = getc(stdin);
            }

            return true;
        }

        // ---------------------------------
        // Pawn moves: e4, exd5, e8=Q
        // ---------------------------------
        default:
        {
            // First char for pawn must be file letter.
            if (c < 'a' || c > 'h') {
                panicf("parse error at character '%c'\n", c);
            }

            (*move).piece_type = PIECE_PAWN;
            char fileFrom = c;                  // starting file for the pawn

            char next = getc(stdin);            // could be 'x' or rank digit

            // --------- Pawn capture: exd5 ----------
            if (next == 'x') {
                (*move).capturePiece = true;

                char destFile = getc(stdin);    // destination file
                if (destFile < 'a' || destFile > 'h') {
                    panicf("parse error: invalid file '%c'\n", destFile);
                }

                char destRank = getc(stdin);    // destination rank
                if (destRank < '1' || destRank > '8') {
                    panicf("parse error: invalid rank '%c'\n", destRank);
                }

                (*move).newColumn = destFile - 'a';
                (*move).newRow    = destRank - '1';

                // Optional promotion, like exd8=Q
                char promo = getc(stdin);
                if (promo == '=') {
                    char pc = getc(stdin);      // promotion piece letter
                    (*move).promotion = true;
                    if      (pc == 'Q') (*move).promotion_piece = PIECE_QUEEN;
                    else if (pc == 'R') (*move).promotion_piece = PIECE_ROOK;
                    else if (pc == 'B') (*move).promotion_piece = PIECE_BISHOP;
                    else if (pc == 'N') (*move).promotion_piece = PIECE_KNIGHT;
                    else panicf("invalid promotion '%c'\n", pc);
                } else if (promo != '\n' && promo != '\r') {
                    // if it's not end-of-line, push it back for later
                    ungetc(promo, stdin);
                }
                // If promo was newline, we just end the move.

                return true;
            }

            // --------- Normal pawn move: e4 ----------
            if (next >= '1' && next <= '8') {
                (*move).newColumn = fileFrom - 'a';
                (*move).newRow    = next - '1';

                // Optional promotion, like e8=Q
                char promo = getc(stdin);
                if (promo == '=') {
                    char pc = getc(stdin);
                    (*move).promotion = true;
                    if      (pc == 'Q') (*move).promotion_piece = PIECE_QUEEN;
                    else if (pc == 'R') (*move).promotion_piece = PIECE_ROOK;
                    else if (pc == 'B') (*move).promotion_piece = PIECE_BISHOP;
                    else if (pc == 'N') (*move).promotion_piece = PIECE_KNIGHT;
                    else panicf("invalid promotion '%c'\n", pc);
                } else if (promo != '\n' && promo != '\r') {
                    // if it's not end-of-line, push it back for next read
                    ungetc(promo, stdin);
                }
                // If promo was newline, we just end the move.

                return true;
            }

            panicf("parse error at character '%c'\n", next);
        }
    }
}
