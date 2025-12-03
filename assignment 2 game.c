/* Assignment 2 - Console Dodge Game with:
   - Score System
   - Player Lives
   - Start Menu
   - Restart Option
*/

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define TRACK_LENGTH 20
#define MAX_LIVES 3

void printTrack(int playerPos, int obstaclePos, int lives, int score) {
    printf("\n----------------------------------------\n");
    printf("Lives: %d\tScore: %d\n", lives, score);
    printf("----------------------------------------\n");
    for (int i = 0; i < TRACK_LENGTH; i++) {
        if (i == playerPos && i == obstaclePos) {
            printf("X");  // collision
        } else if (i == playerPos) {
            printf("P");  // player
        } else if (i == obstaclePos) {
            printf("|");  // obstacle
        } else {
            printf(".");
        }
    }
    printf("\n");
    printf("Controls: a = left, d = right, s = stay\n");
}

void showInstructions() {
    printf("\n========== INSTRUCTIONS ==========\n");
    printf("You are 'P' on a horizontal track.\n");
    printf("A '|' symbol is an obstacle coming from the right.\n");
    printf("Each turn:\n");
    printf("  - Move with 'a' (left), 'd' (right), or 's' (stay).\n");
    printf("  - The obstacle moves one step towards you.\n");
    printf("If the obstacle reaches your position, you lose 1 life.\n");
    printf("You start with %d lives.\n", MAX_LIVES);
    printf("Your score increases as you survive more turns.\n");
    printf("Game ends when your lives reach 0.\n");
    printf("==================================\n\n");
}

void playGame() {
    int lives = MAX_LIVES;
    int score = 0;
    int playerPos = TRACK_LENGTH / 2;
    int obstaclePos;
    char move;

    srand((unsigned int)time(NULL));

    while (lives > 0) {
        // create a new obstacle at random position near the right end
        obstaclePos = TRACK_LENGTH - 1;

        // obstacle moves until it leaves track or hits player
        while (obstaclePos >= 0 && lives > 0) {
            printTrack(playerPos, obstaclePos, lives, score);

            printf("Enter your move: ");
            scanf(" %c", &move);  // notice space before %c to skip newline

            // update player position
            if (move == 'a' || move == 'A') {
                if (playerPos > 0) {
                    playerPos--;
                }
            } else if (move == 'd' || move == 'D') {
                if (playerPos < TRACK_LENGTH - 1) {
                    playerPos++;
                }
            } else if (move == 's' || move == 'S') {
                // stay
            } else {
                printf("Invalid input, staying in place.\n");
            }

            // move obstacle
            obstaclePos--;

            // check collision (after moving obstacle)
            if (obstaclePos == playerPos) {
                printf("\n*** Ouch! You hit an obstacle! ***\n");
                lives--;
                if (lives > 0) {
                    printf("You lost a life. Remaining lives: %d\n", lives);
                }
                break; // start a new obstacle
            } else if (obstaclePos < 0) {
                // you successfully dodged
                score++;
                printf("\n*** Nice! You dodged the obstacle. Score: %d ***\n", score);
            }
        }
    }

    printf("\n========= GAME OVER =========\n");
    printf("Your final score: %d\n", score);
    printf("=============================\n");
}

int main() {
    int choice;
    char playAgain;

    do {
        printf("=========== DODGE GAME ===========\n");
        printf("1. Start Game\n");
        printf("2. Instructions\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            playGame();
            break;
        case 2:
            showInstructions();
            break;
        case 3:
            printf("Exiting... Goodbye!\n");
            return 0;
        default:
            printf("Invalid choice. Please try again.\n");
            continue;
        }

        printf("\nDo you want to play again? (y/n): ");
        scanf(" %c", &playAgain);

    } while (playAgain == 'y' || playAgain == 'Y');

    printf("Thanks for playing!\n");
    return 0;
}
