#include "parser.h"
#include "panic.h"
#include <stdio.h>

bool parse_move(struct chess_move *move)
{
    char c;

    // Skip spaces
    while (1) {
        c = getc(stdin);
        if (c == EOF) return false;

        // If we hit newline, there might be more input on next line
        if (c == '\n' || c == '\r') {
            // Check if there's more input
            char next = getc(stdin);
            if (next == EOF) return false;

            // If next is also newline or EOF, end input
            if (next == '\n' || next == '\r' || next == EOF) {
                return false;
            }

            // Put it back and continue
            ungetc(next, stdin);
            continue;
        }

        if (c != ' ') break;
    }

    // Initialize move
    (*move).initialColumn = -1;
    (*move).initialRow = -1;
    (*move).newColumn = -1;
    (*move).newRow = -1;
    (*move).capturePiece = false;
    (*move).promotion = false;
    (*move).castle = false;
    (*move).enPassant = false;
    (*move).promotion_piece = PIECE_QUEEN;

    // Main parsing
    switch (c) {
        case 'O': {
            // Castling
            char dash1 = getc(stdin);
            char o2 = getc(stdin);

            if (dash1 != '-' || o2 != 'O') {
                panicf("parse error at character '%c'\n", dash1);
            }

            (*move).piece_type = PIECE_KING;
            (*move).castle = true;

            // Check for O-O-O
            char next = getc(stdin);
            if (next == '-') {
                char dash2 = getc(stdin);
                char o3 = getc(stdin);
                if (dash2 != '-' || o3 != 'O') {
                    panicf("parse error at character '%c'\n", dash2);
                }
                (*move).newColumn = 2;  // queenside
            } else {
                // Put back if not whitespace
                if (next != ' ' && next != '\n' && next != '\r') {
                    ungetc(next, stdin);
                }
                (*move).newColumn = 6;  // kingside
            }
            return true;
        }

        case 'K':
        case 'Q':
        case 'R':
        case 'B':
        case 'N': {
            // Piece move
            switch (c) {
                case 'K': (*move).piece_type = PIECE_KING; break;
                case 'Q': (*move).piece_type = PIECE_QUEEN; break;
                case 'R': (*move).piece_type = PIECE_ROOK; break;
                case 'B': (*move).piece_type = PIECE_BISHOP; break;
                case 'N': (*move).piece_type = PIECE_KNIGHT; break;
            }

            char next = getc(stdin);

            // Check for capture
            if (next == 'x') {
                (*move).capturePiece = true;
                next = getc(stdin);
            }

            // Destination file
            if (next < 'a' || next > 'h') {
                panicf("parse error at character '%c'\n", next);
            }

            char fileChar = next;

            // Destination rank
            char rankChar = getc(stdin);
            if (rankChar < '1' || rankChar > '8') {
                panicf("parse error at character '%c'\n", rankChar);
            }

            (*move).newColumn = fileChar - 'a';
            (*move).newRow = rankChar - '1';

            return true;
        }

        default: {
            // Check if pawn move (starts with a-h)
            if (c >= 'a' && c <= 'h') {
                (*move).piece_type = PIECE_PAWN;

                char next = getc(stdin);

                // Check for capture
                if (next == 'x') {
                    (*move).capturePiece = true;

                    char destFile = getc(stdin);
                    if (destFile < 'a' || destFile > 'h') {
                        panicf("parse error at character '%c'\n", destFile);
                    }

                    char destRank = getc(stdin);
                    if (destRank < '1' || destRank > '8') {
                        panicf("parse error at character '%c'\n", destRank);
                    }

                    (*move).newColumn = destFile - 'a';
                    (*move).newRow = destRank - '1';
                }
                // Simple pawn move
                else if (next >= '1' && next <= '8') {
                    (*move).newColumn = c - 'a';
                    (*move).newRow = next - '1';
                }
                else {
                    panicf("parse error at character '%c'\n", next);
                }

                // Check for promotion
                char promo = getc(stdin);
                switch (promo) {
                    case '=':
                        (*move).promotion = true;
                        promo = getc(stdin);
                        // Fall through
                    case 'Q':
                    case 'R':
                    case 'B':
                    case 'N':
                        if (!(*move).promotion && promo != '=') {
                            (*move).promotion = true;
                        }
                        if ((*move).promotion) {
                            switch (promo) {
                                case 'Q': (*move).promotion_piece = PIECE_QUEEN; break;
                                case 'R': (*move).promotion_piece = PIECE_ROOK; break;
                                case 'B': (*move).promotion_piece = PIECE_BISHOP; break;
                                case 'N': (*move).promotion_piece = PIECE_KNIGHT; break;
                            }
                        }
                        break;
                    default:
                        // Put back if not whitespace
                        if (promo != ' ' && promo != '\n' && promo != '\r' && promo != EOF) {
                            ungetc(promo, stdin);
                        }
                        break;
                }

                return true;
            }

            panicf("parse error at character '%c'\n", c);
            return false;
        }
    }
}
