#ifndef HELPERS_H
#define HELPERS_H

#include <stdbool.h>

typedef struct {
    int numbers[5][5];
    bool marked[5][5];
} Card;

typedef struct Player {
    char *name;
    Card card;
    int wins;
    struct Player *next;
} Player;

Card new_card(void);
void randomShuffle(int pool[], int n);
int drawNumber(int pool[], int index);
void markCard(Card *card, int number);
void printCard(const Card *card);
int checkWin(const Card *card);

#endif
