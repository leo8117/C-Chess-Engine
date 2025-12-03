#include "board.h"
#include "parser.h"
#include <stdio.h>

int main()
{
    struct chess_board board;
    board_initialize(&board);

    printf("Initial board:\n");
    board_print(&board);
    printf("\n");

    struct chess_move move;
    int move_number = 1;

    while (parse_move(&move)) {
        printf("Move %d: ", move_number++);

        // Print what move we're trying to make
        if (move.castle) {
            if (move.newColumn == 6) printf("O-O");
            else printf("O-O-O");
        } else {
            printf("%s ", piece_string(move.piece_type));
            if (move.capturePiece) printf("x ");
            printf("%c%d", 'a' + move.newColumn, move.newRow + 1);
            if (move.promotion) printf("=%c",
                move.promotion_piece == PIECE_QUEEN ? 'Q' :
                move.promotion_piece == PIECE_ROOK ? 'R' :
                move.promotion_piece == PIECE_BISHOP ? 'B' : 'N');
        }
        printf("\n");

        board_complete_move(&board, &move);
        board_apply_move(&board, &move);

        printf("Board after move:\n");
        board_print(&board);
        printf("\n");
    }
    
    board_summarize(&board);
    
    return 0;
}
