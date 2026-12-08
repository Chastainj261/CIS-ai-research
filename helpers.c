#include "helpers.h"
#include <stdlib.h>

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

/* Format and print each row and marked status of card to standard output. */
//WRITTEN WITHOUT AI 
void printCard(const Card *card)
{
 for (int i=0; i < 2; i++){
    printf(card[i].name); 
    printf(card);
    }

Card new_card(void);

int drawNumber(int pool[], int index);
void markCard(Card *card, int number);
void printCard(const Card *card);