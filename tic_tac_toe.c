#include <stdio.h>

char board[9] = {'1','2','3','4','5','6','7','8','9'};

int scoreX = 0;
int scoreO = 0;

void displayBoard() {
    printf("\n");
    printf("     |     |     \n");
    printf("  %c  |  %c  |  %c  \n", board[0], board[1], board[2]);
    printf("_____|_____|_____\n");
    printf("     |     |     \n");
    printf("  %c  |  %c  |  %c  \n", board[3], board[4], board[5]);
    printf("_____|_____|_____\n");
    printf("     |     |     \n");
    printf("  %c  |  %c  |  %c  \n", board[6], board[7], board[8]);
    printf("     |     |     \n\n");
}

int checkWinner() {
    int wins[8][3] = {
        {0, 1, 2},
        {3, 4, 5},
        {6, 7, 8},
        {0, 3, 6},
        {1, 4, 7},
        {2, 5, 8},
        {0, 4, 8},
        {2, 4, 6}
    };

    for (int i = 0; i < 8; i++) {
        int a = wins[i][0];
        int b = wins[i][1];
        int c = wins[i][2];

        if (board[a] == board[b] && board[b] == board[c]) {
            return 1;
        }
    }

    return 0;
}

int checkDraw() {
    for (int i = 0; i < 9; i++) {
        if (board[i] != 'X' && board[i] != 'O') {
            return 0;
        }
    }

    return 1;
}

void resetBoard() {
    for (int i = 0; i < 9; i++) {
        board[i] = '1' + i;
    }
}

int main() {
    char currentPlayer = 'X';
    char playAgain = 'y';
    int position;

    printf("================================\n");
    printf("       TIC-TAC-TOE GAME\n");
    printf("================================\n");

    while (playAgain == 'y' || playAgain == 'Y') {

        resetBoard();
        currentPlayer = 'X';

        while (1) {
            displayBoard();

            printf("Player %c, enter a position (1-9): ", currentPlayer);

            if (scanf("%d", &position) != 1) {
                printf("Invalid input! Enter a number.\n");

                int ch;
                while ((ch = getchar()) != '\n' && ch != EOF) {
                }

                continue;
            }

            if (position < 1 || position > 9) {
                printf("Please choose a position between 1 and 9.\n");
                continue;
            }

            if (board[position - 1] == 'X' ||
                board[position - 1] == 'O') {
                printf("That position is already occupied. Try again.\n");
                continue;
            }

            board[position - 1] = currentPlayer;

            if (checkWinner()) {
                displayBoard();

                printf("Congratulations! Player %c wins!\n", currentPlayer);

                if (currentPlayer == 'X') {
                    scoreX++;
                } else {
                    scoreO++;
                }

                break;
            }

            if (checkDraw()) {
                displayBoard();
                printf("It's a draw!\n");
                break;
            }

            if (currentPlayer == 'X') {
                currentPlayer = 'O';
            } else {
                currentPlayer = 'X';
            }
        }

        printf("\n----- SCOREBOARD -----\n");
        printf("Player X: %d\n", scoreX);
        printf("Player O: %d\n", scoreO);

        printf("\nWould you like to play again? (y/n): ");
        scanf(" %c", &playAgain);
    }

    printf("\nThanks for playing Tic-Tac-Toe!\n");

    return 0;
}