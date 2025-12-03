#include "parser.h"
#include "panic.h"
#include <stdio.h>

bool parse_move(struct chess_move *move)
{
    char c;

    // 1. Skip whitespace (leading spaces, tabs, newlines if mixed)
    do {
        c = getc(stdin);
    } while (c == ' ' || c == '\t');

    // 2. Check for End of Input
    if (c == '\n' || c == '\r' || c == EOF) {
        return false;
    }

    // 3. Reset move fields
    (*move).initialColumn   = -1;
    (*move).initialRow      = -1;
    (*move).capturePiece    = false;
    (*move).promotion       = false;
    (*move).castle          = false;
    (*move).enPassant       = false;
    (*move).promotion_piece = PIECE_QUEEN; 

    // 4. Handle Castling (0-0 or O-O)
    // We check for '0' (number) or 'O' (letter)
    if (c == '0' || c == 'O') {
        char expectedChar = c; 
        
        char dash = getc(stdin);
        char secondChar = getc(stdin);
        
        if (dash == '-' && secondChar == expectedChar) {
            (*move).castle = true;
            (*move).piece_type = PIECE_KING;
            
            char next = getc(stdin);
            if (next == '-') {
                char thirdChar = getc(stdin); 
                if (thirdChar != expectedChar) {
                    panicf("parse error: invalid castle\n");
                }
                (*move).newColumn = 2; // Queenside (c-file)
            } else {
                ungetc(next, stdin);
                (*move).newColumn = 6; // Kingside (g-file)
            }
            (*move).newRow = -1; 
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
        
        // Get next char. Check if it's 'x' (capture) or start of coords
        c = getc(stdin);
        if (c == 'x') {
            (*move).capturePiece = true;
            c = getc(stdin); // Consume 'x'
        }
    } else {
        // Lowercase = Pawn
        (*move).piece_type = PIECE_PAWN;
        // Keep 'c' as it is the file letter
    }

    // 6. Parse Coordinates
    char buffer[5]; 
    int count = 0;

    buffer[count++] = c;
    
    while (count < 5) {
        char next = getc(stdin);
        
        if (next == 'x') {
            (*move).capturePiece = true;
            continue; 
        }

        bool isFile = (next >= 'a' && next <= 'h');
        bool isRank = (next >= '1' && next <= '8');

        if (isFile || isRank) {
            buffer[count++] = next;
        } else {
            ungetc(next, stdin);
            break;
        }
    }

    if (count < 2) panicf("parse error: move too short\n");

    char destRankChar = buffer[count-1];
    char destFileChar = buffer[count-2];

    (*move).newRow    = destRankChar - '1';
    (*move).newColumn = destFileChar - 'a';

    // Handle Disambiguation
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
            default: panicf("parse error: invalid promotion\n");
        }
    } else {
        ungetc(checkPromo, stdin);
    }

    return true;
}
