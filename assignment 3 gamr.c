/* Assignment 3 - Tic-Tac-Toe Game in C
   - Two players (X and O)
   - 3x3 board
   - Check winner or draw
   - Option to play again
*/

#include <stdio.h>

void initBoard(char board[]) {
    for (int i = 0; i < 9; i++) {
        board[i] = '1' + i;  // '1'..'9'
    }
}

void printBoard(char board[]) {
    printf("\n");
    printf(" %c | %c | %c\n", board[0], board[1], board[2]);
    printf("---+---+---\n");
    printf(" %c | %c | %c\n", board[3], board[4], board[5]);
    printf("---+---+---\n");
    printf(" %c | %c | %c\n\n", board[6], board[7], board[8]);
}

int checkWinner(char board[]) {
    // All possible winning combinations
    int wins[8][3] = {
        {0,1,2}, {3,4,5}, {6,7,8}, // rows
        {0,3,6}, {1,4,7}, {2,5,8}, // cols
        {0,4,8}, {2,4,6}           // diagonals
    };

    for (int i = 0; i < 8; i++) {
        int a = wins[i][0];
        int b = wins[i][1];
        int c = wins[i][2];
        if (board[a] == board[b] && board[b] == board[c]) {
            if (board[a] == 'X') return 1; // Player 1 wins
            if (board[a] == 'O') return 2; // Player 2 wins
        }
    }

    // Check for draw (no empty cells 1-9)
    for (int i = 0; i < 9; i++) {
        if (board[i] != 'X' && board[i] != 'O') {
            return 0; // game still running
        }
    }

    return 3; // draw
}

int main() {
    char board[9];
    int currentPlayer;
    int position;
    int result;
    char playAgain;

    do {
        initBoard(board);
        currentPlayer = 1; // Player 1 starts
        result = 0;

        printf("========== TIC-TAC-TOE ==========\n");
        printf("Player 1: X\nPlayer 2: O\n");
        printBoard(board);

        while (result == 0) {
            printf("Player %d, enter position (1-9): ", currentPlayer);
            scanf("%d", &position);

            // Validate input
            if (position < 1 || position > 9) {
                printf("Invalid position! Choose between 1 and 9.\n");
                continue;
            }

            // Adjust to 0-based index
            position--;

            // Check if the position is free
            if (board[position] == 'X' || board[position] == 'O') {
                printf("Position already taken! Choose another.\n");
                continue;
            }

            // Place symbol
            board[position] = (currentPlayer == 1) ? 'X' : 'O';

            printBoard(board);

            // Check game status
            result = checkWinner(board);

            if (result == 0) {
                // Switch player
                currentPlayer = (currentPlayer == 1) ? 2 : 1;
            }
        }

        if (result == 1) {
            printf("Player 1 (X) wins! Congratulations!\n");
        } else if (result == 2) {
            printf("Player 2 (O) wins! Congratulations!\n");
        } else if (result == 3) {
            printf("It's a draw!\n");
        }

        printf("\nDo you want to play again? (y/n): ");
        scanf(" %c", &playAgain);

    } while (playAgain == 'y' || playAgain == 'Y');

    printf("Thank you for playing Tic-Tac-Toe!\n");
    return 0;
}
