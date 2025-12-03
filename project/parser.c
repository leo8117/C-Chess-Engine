#include "parser.h"
#include "panic.h"
#include <stdio.h>

bool parse_move(struct chess_move *move)
{
    char c;

    // read the first character
    c = getc(stdin);

    // skip spaces and tabs only
    // if we see a newline, the loop stops so we can check for end of line below
    while (c == ' ' || c == '\t')
    {
        c = getc(stdin);
    }

    // check for end of input or newline
    // getc returns -1 (which is less than 0) when there is no more input
    if (c == '\n' || c == '\r' || c < 0)
    {
        return false;
    }

    // initialize default values
    move->initialColumn = -1;
    move->initialRow = -1;
    move->capturePiece = false;
    move->promotion = false;
    move->castle = false;
    move->enPassant = false;
    move->promotion_piece = PIECE_QUEEN;

    // check for castling (0-0 or O-O)
    if (c == '0' || c == 'O')
    {
        char expected = c;
        char dash = getc(stdin);
        char next = getc(stdin);

        if (dash == '-' && next == expected)
        {
            move->castle = true;
            move->piece_type = PIECE_KING;

            char after = getc(stdin);
            if (after == '-')
            {
                char last = getc(stdin);
                if (last != expected)
                {
                    panicf("parse error at character '%c'\n", last);
                }
                move->newColumn = 2; // queenside
            }
            else
            {
                ungetc(after, stdin);
                move->newColumn = 6; // kingside
            }
            move->newRow = -1;
            return true;
        }
        else
        {
            panicf("parse error at character '%c'\n", c);
        }
    }

    // check for piece (upper case)
    if (c >= 'A' && c <= 'Z')
    {
        if (c == 'N')
        {
            move->piece_type = PIECE_KNIGHT;
        }
        else if (c == 'B')
        {
            move->piece_type = PIECE_BISHOP;
        }
        else if (c == 'R')
        {
            move->piece_type = PIECE_ROOK;
        }
        else if (c == 'Q')
        {
            move->piece_type = PIECE_QUEEN;
        }
        else if (c == 'K')
        {
            move->piece_type = PIECE_KING;
        }
        else
        {
            panicf("parse error at character '%c'\n", c);
        }

        // check for capture
        c = getc(stdin);
        if (c == 'x')
        {
            move->capturePiece = true;
            c = getc(stdin);
        }
    }
    else
    {
        // lower case means pawn
        move->piece_type = PIECE_PAWN;
        // keep 'c' because it is the file letter
    }

    // parse coordinates
    char buffer[5];
    int count = 0;

    buffer[count] = c;
    count = count + 1;

    // read until we hit space or newline
    int reading = 1;
    while (count < 5 && reading == 1)
    {
        char next = getc(stdin);

        if (next == 'x')
        {
            move->capturePiece = true;
        }
        else
        {
            int valid = 0;
            if (next >= 'a' && next <= 'h') valid = 1;
            if (next >= '1' && next <= '8') valid = 1;

            if (valid == 1)
            {
                buffer[count] = next;
                count = count + 1;
            }
            else
            {
                ungetc(next, stdin);
                reading = 0;
            }
        }
    }

    if (count < 2)
    {
        panicf("parse error at character '%c'\n", c);
    }

    char rankChar = buffer[count - 1];
    char fileChar = buffer[count - 2];

    if (rankChar < '1' || rankChar > '8') panicf("parse error at character '%c'\n", rankChar);
    if (fileChar < 'a' || fileChar > 'h') panicf("parse error at character '%c'\n", fileChar);

    move->newRow = rankChar - '1';
    move->newColumn = fileChar - 'a';

    // handle disambiguation
    if (count == 3)
    {
        char hint = buffer[0];
        if (hint >= 'a' && hint <= 'h')
        {
            move->initialColumn = hint - 'a';
        }
        else
        {
            move->initialRow = hint - '1';
        }
    }
    else if (count == 4)
    {
        move->initialColumn = buffer[0] - 'a';
        move->initialRow = buffer[1] - '1';
    }

    // check promotion
    char promo = getc(stdin);
    if (promo == '=')
    {
        move->promotion = true;
        char p = getc(stdin);
        if (p == 'Q')
        {
            move->promotion_piece = PIECE_QUEEN;
        }
        else if (p == 'R')
        {
            move->promotion_piece = PIECE_ROOK;
        }
        else if (p == 'B')
        {
            move->promotion_piece = PIECE_BISHOP;
        }
        else if (p == 'N')
        {
            move->promotion_piece = PIECE_KNIGHT;
        }
        else
        {
            panicf("parse error at character '%c'\n", p);
        }
    }
    else
    {
        ungetc(promo, stdin);
    }

    return true;
}
