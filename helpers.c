#include "helpers.h"
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define PLAYER_HISTORY_FILE "player_history.txt"
#define PLAYER_HISTORY_TEMP "player_history.tmp"

/* Create a 5x5 Bingo card with unique numbers and no marked spaces. */
Card new_card(void)
{
    Card card;

    for (int column = 0; column < 5; column++) {
        int pool[15];
        int first = column * 15 + 1;

        for (int i = 0; i < 15; i++) {
            pool[i] = first + i;
        }

        randomShuffle(pool, 15);
        for (int row = 0; row < 5; row++) {
            card.numbers[row][column] = pool[row];
            card.marked[row][column] = false;
        }
    }

    card.marked[2][2] = true;
    return card;
}

/* Randomly reorder n entries in pool using a uniform shuffling algorithm. */
void randomShuffle(int pool[], int n)
{
    if (pool == NULL || n <= 1) {
        return;
    }

    for (int i = n - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        int temporary = pool[i];
        pool[i] = pool[j];
        pool[j] = temporary;
    }
}

/* Remove or return the number at pool[index] while preserving the caller's pool contract. */
int drawNumber(int pool[], int index)
{
    if (pool == NULL || index < 0) {
        return -1;
    }

    return pool[index];
}

/* Locate number in card and set its corresponding marked entry to true. */
void markCard(Card *card, int number)
{
    if (card == NULL) {
        return;
    }

    for (int row = 0; row < 5; row++) {
        for (int column = 0; column < 5; column++) {
            if (card->numbers[row][column] == number) {
                card->marked[row][column] = true;
                return;
            }
        }
    }
}

/* Return true when the card has a completed row, column, or diagonal. */
bool checkWin(const Card *card)
{
    if (card == NULL) {
        return false;
    }

    for (int i = 0; i < 5; i++) {
        bool rowComplete = true;
        bool columnComplete = true;

        for (int j = 0; j < 5; j++) {
            rowComplete = rowComplete && card->marked[i][j];
            columnComplete = columnComplete && card->marked[j][i];
        }

        if (rowComplete || columnComplete) {
            return true;
        }
    }

    bool diagonalComplete = true;
    bool reverseDiagonalComplete = true;
    for (int i = 0; i < 5; i++) {
        diagonalComplete = diagonalComplete && card->marked[i][i];
        reverseDiagonalComplete = reverseDiagonalComplete && card->marked[i][4 - i];
    }

    return diagonalComplete || reverseDiagonalComplete;
}

/* Format and print each row and marked status of card to standard output. */
//WRITTEN WITHOUT AI 
void printCard(const Card *card)
{
    if (card == NULL) {
        return;
    }

    printf(" B  I  N  G  O\n");
    for (int row = 0; row < 5; row++) {
        for (int column = 0; column < 5; column++) {
            if (card->marked[row][column]) {
                printf(" X ");
            } else {
                printf("%2d ", card->numbers[row][column]);
            }
        }
        printf("\n");
    }
}

/* Add one win to the player's saved total, preserving other players' records. */
bool recordPlayerWin(const char *name, int *totalWins)
{
    if (name == NULL || totalWins == NULL) {
        return false;
    }

    FILE *input = fopen(PLAYER_HISTORY_FILE, "r");
    if (input == NULL && errno != ENOENT) {
        return false;
    }

    FILE *output = fopen(PLAYER_HISTORY_TEMP, "w");
    if (output == NULL) {
        if (input != NULL) {
            fclose(input);
        }
        return false;
    }

    bool found = false;
    bool success = true;
    int updatedWins = 1;
    char line[128];
    char savedName[50];
    int savedWins;

    if (input != NULL) {
        while (fgets(line, sizeof line, input) != NULL) {
            if (sscanf(line, "%49s %d", savedName, &savedWins) != 2 || savedWins < 0) {
                continue;
            }

            if (strcmp(savedName, name) == 0) {
                savedWins++;
                found = true;
                updatedWins = savedWins;
            }

            if (fprintf(output, "%s %d\n", savedName, savedWins) < 0) {
                success = false;
                break;
            }
        }

        if (ferror(input)) {
            success = false;
        }
        if (fclose(input) != 0) {
            success = false;
        }
    }

    if (success && !found && fprintf(output, "%s 1\n", name) < 0) {
        success = false;
    }
    if (fclose(output) != 0) {
        success = false;
    }

    if (success && rename(PLAYER_HISTORY_TEMP, PLAYER_HISTORY_FILE) != 0) {
        success = false;
    }
    if (!success) {
        remove(PLAYER_HISTORY_TEMP);
        return false;
    }

    *totalWins = updatedWins;
    return true;
}

/* Display saved player totals from the persistent history file. */
void printPlayerHistory(void)
{
    FILE *history = fopen(PLAYER_HISTORY_FILE, "r");
    if (history == NULL) {
        puts("No player history yet.\n");
        return;
    }

    char line[128];
    char name[50];
    int wins;
    int records = 0;

    printf("\nPlayer History\n");
    printf("--------------\n");
    while (fgets(line, sizeof line, history) != NULL) {
        if (sscanf(line, "%49s %d", name, &wins) == 2) {
            printf("%-20s %d win%s\n", name, wins, wins == 1 ? "" : "s");
            records++;
        }
    }
    fclose(history);

    if (records == 0) {
        puts("No player history yet.");
    }
    putchar('\n');
}