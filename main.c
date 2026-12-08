#include "helpers.h"
#include <stdio.h>
#include <string.h>

void readLine(char *buffer, size_t size)
{
    if (fgets(buffer, (int)size, stdin) != NULL) {
        size_t length = strlen(buffer);
        if (length > 0 && buffer[length - 1] == '\n') {
            buffer[length - 1] = '\0';
        }
    }
}
//WRITTEN WITHOUT AI -- MENU LOOP
 int menu(void){ //Generates the user menu
    printf("Welcome to BINGO!\n Make your selection below:\n");
    printf("  1 - Start a Game\n");
    printf("  2 - See Player History\n");
    printf("  3 - Quit Game\n");
    
    int menuVal;
    char name;
    scanf("%d", &menuVal);

        if(menuVal == 1){ //SWITCH STATEMENT 
            printf("Enter Player's Name: ");
            scanf(" %c", &name);
            Player(name); //Create new Player  **** STILL NEED TO VERIFY & LINK TO A CARD?
        }
            else if (menuVal == 2){
            printf("PLAYER HISTORY GOES HERE\n");  //REPLACE WITH HISTORY PRINT FUNCTION
                }
            else if (menuVal == 3){
             return -1; //QUIT GAME FUNCTION 
             }
            else {
                printf("Invalid Selection. Select a menu option\n"); //if option is not valid, reprint menu
                printf("\n"); //Empty space
                menu(); //reprint menu RECALLS THE IF statement if invalid entry
        }
       return 0;
}

int main(void)
{
    //generate a menu of player options; if the entry is not a number, generate menu again
    //print player card
    //randomly shuffle BINGO balls
    //call BINGO ball
    //Find matching value on BINGO card
    //Loop BINGO balls until winner declared
    //generate a menu of player options; if the entry is not a number, generate menu again
    
    menu();  //generate a menu of player options; if the entry is not a number, generate menu again

    randomShuffle();


    //*** IM LOST HAAAALP  */

    


   return 0;
}
