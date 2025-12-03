#include "parser.h"
#include "panic.h"
#include <stdio.h>

// STRICTLY COMPLIANT: No <ctype.h>, no <string.h>, no <stdlib.h>
// Only uses getc(), ungetc(), and panicf().

bool parse_move(struct chess_move *move)
{
    char c;

    // 1. Skip whitespace (leading spaces)
    do {
        c = getc(stdin);
    } while (c == ' ');

    // 2. Check for End of Input
    if (c == '\n' || c == '\r' || c == EOF) {
        return false;
    }

    // 3. Reset move fields to defaults
    (*move).initialColumn   = -1;
    (*move).initialRow      = -1;
    (*move).capturePiece    = false;
    (*move).promotion       = false;
    (*move).castle          = false;
    (*move).enPassant       = false;
    (*move).promotion_piece = PIECE_QUEEN; 

    // 4. Handle Castling (0-0 or O-O)
    if (c == '0' || c == 'O') {
        char expectedChar = c; // Expect the same char again
        
        char dash = getc(stdin);
        char secondChar = getc(stdin);
        
        if (dash == '-' && secondChar == expectedChar) {
            (*move).castle = true;
            (*move).piece_type = PIECE_KING;
            
            char next = getc(stdin);
            if (next == '-') {
                char thirdChar = getc(stdin); 
                // FIX: Check against expectedChar (O or 0), not hardcoded '0'
                if (thirdChar != expectedChar) {
                    panicf("parse error: invalid castle 0-0-%c\n", thirdChar);
                }
                (*move).newColumn = 2; // Queenside (c-file)
            } else {
                ungetc(next, stdin);
                (*move).newColumn = 6; // Kingside (g-file)
            }
            (*move).newRow = -1; // Determined later
            return true;
        }
        panicf("parse error: invalid move starting with %c\n", c);
    }

    // 5. Determine Piece Type
    if (c >= 'A' && c <= 'Z') {
        switch (c) {
            case 'N': (*move).piece_type = PIECE_KNIGHT; break;
            case 'B': (*move).piece_type = PIECE_BISHOP; break;
            case 'R': (*move).piece_type = PIECE_ROOK;   break;
            case 'Q': (*move).piece_type = PIECE_QUEEN;  break;
            case 'K': (*move).piece_type = PIECE_KING;   break;
            default: panicf("parse error: unknown piece %c\n", c);
        }
        
        // Get the next character to check for 'x'
        c = getc(stdin);

        if (c == 'x') {
            (*move).capturePiece = true;
            c = getc(stdin); // Consume 'x', get next (file)
        }
    } else {
        // Lowercase letter means Pawn move (e.g., "e4" or "exd5")
        (*move).piece_type = PIECE_PAWN;
        // Keep 'c' because it is the file letter
    }

    // 6. Parse Coordinates and Disambiguation
    char buffer[5]; 
    int count = 0;

    buffer[count] = c;
    count++;
    
    // Read up to 4 more chars
    while (count < 5) {
        char next = getc(stdin);
        
        if (next == 'x') {
            (*move).capturePiece = true;
            continue; 
        }

        bool isFile = (next >= 'a' && next <= 'h');
        bool isRank = (next >= '1' && next <= '8');

        if (isFile || isRank) {
            buffer[count] = next;
            count++;
        } else {
            ungetc(next, stdin);
            break;
        }
    }

    if (count < 2) {
        panicf("parse error: move too short\n");
    }

    char destRankChar = buffer[count-1];
    char destFileChar = buffer[count-2];

    if (destRankChar < '1' || destRankChar > '8') panicf("parse error: invalid rank %c\n", destRankChar);
    if (destFileChar < 'a' || destFileChar > 'h') panicf("parse error: invalid file %c\n", destFileChar);

    (*move).newRow    = destRankChar - '1';
    (*move).newColumn = destFileChar - 'a';

    if (count == 3) {
        char hint = buffer[0];
        if (hint >= 'a' && hint <= 'h') (*move).initialColumn = hint - 'a';
        else (*move).initialRow = hint - '1';
    } 
    else if (count == 4) {
        (*move).initialColumn = buffer[0] - 'a';
        (*move).initialRow    = buffer[1] - '1';
    }

    // 7. Handle Promotion
    char checkPromo = getc(stdin);
    if (checkPromo == '=') {
        (*move).promotion = true;
        char p = getc(stdin);
        switch(p) {
            case 'Q': (*move).promotion_piece = PIECE_QUEEN; break;
            case 'R': (*move).promotion_piece = PIECE_ROOK;  break;
            case 'B': (*move).promotion_piece = PIECE_BISHOP; break;
            case 'N': (*move).promotion_piece = PIECE_KNIGHT; break;
            default: panicf("parse error: invalid promotion piece %c\n", p);
        }
    } else {
        ungetc(checkPromo, stdin);
    }

    return true;
}
