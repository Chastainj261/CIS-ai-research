#include "helpers.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>


void readLine(char *buffer, size_t size)
{
    if (fgets(buffer, (int)size, stdin) != NULL) {
        size_t length = strlen(buffer);
        if (length > 0 && buffer[length - 1] == '\n') {
            buffer[length - 1] = '\0';
        }
    }
}
static void playGame(Player *player)
{
    int balls[75];
    for (int i = 0; i < 75; i++) {
        balls[i] = i + 1;
    }
    randomShuffle(balls, 75);

    printf("Starting the draw for %s.\n", player->name);
    for (int i = 0; i < 75; i++) {
        int ball = drawNumber(balls, i);
        char letter = ball <= 15 ? 'B' : ball <= 30 ? 'I' :
                      ball <= 45 ? 'N' : ball <= 60 ? 'G' : 'O';

        printf("\nBall %d: %c-%02d\n", i + 1, letter, ball);
        markCard(&player->card, ball);
        printCard(&player->card);

        if (checkWin(&player->card)) {
            player->wins++;
            if (recordPlayerWin(player->name, &player->wins)) {
                printf("BINGO! %s wins after %d balls. Total wins: %d.\n",
                       player->name, i + 1, player->wins);
            } else {
                printf("BINGO! %s wins after %d balls, but the win could not be saved.\n",
                       player->name, i + 1);
            }
            return;
        }
    }

    printf("All balls were called without a winning line.\n");
}

int menu(void)
{
    int menuVal;
    char name[16];

    for (;;) {
        printf("Welcome to BINGO!\n Make your selection below:\n");
        printf("  1 - Start a Game\n");
        printf("  2 - See Player History\n");
        printf("  3 - Quit Game\n");

        if (scanf("%d", &menuVal) != 1) {
            int character;
            while ((character = getchar()) != '\n' && character != EOF) {
            }
            printf("Invalid selection. Choose 1, 2, or 3.\n\n");
            continue;
        }

        if (menuVal == 1) {
            printf("Enter Player's Name: ");
            if (scanf(" %15s", name) != 1) {
                return -1;
            }

            int character = getchar();
            if (character != '\n' && character != EOF) {
                while (character != '\n' && character != EOF) {
                    character = getchar();
                }
                printf("Name must be 15 characters or fewer. Try again.\n\n");
                continue;
            }

            Player player = {
                .name = name,
                .card = new_card(),
                .wins = 0,
                .next = NULL
            };
            printf("Player %s's card:\n", player.name);
            printCard(&player.card);
            playGame(&player);
        } else if (menuVal == 2) {
            printPlayerHistory();
        } else if (menuVal == 3) {
            return -1;
        } else {
            printf("Invalid selection. Choose 1, 2, or 3.\n\n");
        }
    }
}

int main(void)
{
    srand((unsigned int)time(NULL));
    menu();
    return 0;
}



