1. Program Purpose
   * Identify a problem that will be solved by your program?
        My program will solve bordom. 
   * What will someone use your program to do?
        My program will be a BINGO game program, starting with a basic "menu" of options, designed to allow a user to play against the computer, generate a BINGO card for each user with random numerical values on it based on real BINGO letter/number values. It will randomly select values from the array of "BINGO BALLS", iterate through the 2-D array (array of array) to find if the value is on the card or not and change the value to X if it is. Once there are 5 values in a row, it will establish a winner.  
   * How does your program solve this problem?
        It is a game and entertaining, even if passive. 
2. Input, Output, and Memory Management
   * What input(s) will a user need to provide?
        The user will input the player's name. The computer's name will be randomly selected from an array of options. 
   * What output is the program expected to generate?
        The output will be a BINGO game card for each user, call out each of the BINGO balls randomly selected, mark winning squares and establish a winner. 
   * What variables will your program need to define?
        player names, BINGO ball values, boolean MARKED, list of numbers called, values on the cards. 
   * Identify which of your program's data will live on the stack and which data will live on the heap? Explain why.
        The 5x5 card, the fixed pool of BINGO numbers, and the boolean MARKED variable reside on the stack since they are small and known at compile. The array of players, the card object created, the list of numbers called, are all on the heap since they are established at runtime and have an unknown size. 
   * Estimate how many bytes your program will need to hold 10 records and 1,000 records. Show the arithmetic you used. You will check this estimate against the real numbers in Part 2.
        player node == 24 bytes (name, card, next 3x8)
        player card ==128 bytes; 25 ints x4 bytes each (total 100) + MARKED (5x5x1) + 3 padding
        Name = 16 bytes (assuming limited characters)

        TOTAL = 168 bytes (10 records, 1680 bytes; 1000 records, 168,000 bytes)

3. Functions Needed
   * Example: `int addNumbers(int a, int b);`
   * List 5–8 functions your program will require.
        1. Card new_card(void) -- Generates a players Bingo card and assigns random values on the 5X5
        2. void randomShuffle(int pool[], int n) -- shuffles the array of 75 values. 
        3. int drawNumber -- draws the next number from the array of random values.
        4. void markCard (int number) -- finds the matching number on the player card. If found, changes value to X.
        5. void printCard -- displays the card in a readable grid format indicating spot values and which spots that have been found. 

   * Mark which function changes a value through a pointer, which function searches or sorts your records and which function you will write yourself without AI.
        -- The card spot values (void markCard) will change with a pointer
        -- void randomShuffle(int pool[], int n) will shuffle and sort the BINGO ball values.
        --  I plan to write the  printCard functions myself, challenging myself without overcommitting more than I have to...

4. Data Structures
   * Define a simple struct to use in your program.
   * This struct should represent the “object” of your program 
        -- the player card will be the struct.
   * Example: a Student struct might have members such as name, age, grade.
   * Your struct must have at least one string member (a char array) and at least one numeric member.
   * Your records will be stored in an array that grows as the user adds records. Explain why a growing array fits your program better than a fixed-size array. Then name one situation where a linked list would be the better choice.
      --  A growing array would work since it would allow more and more users to join the game, keeping track of how many times each player has won. A linked list would be appropriate if the game allowed user to leave the game mid-way through, removing the player from the game and becoming ineligible to win. 

5. File Responsibilities - The following files are required in your project submission. Describe the purpose and contents of each file.
   * main.c 
        -- starting file. It will run the functions to pick numbers and alert when someone wins BINGO 
   * helpers.h
        -- this file will list all of the things that can be done, all of the functions and what exists.
   * helpers.c
        -- this file will store many of the functions called to produce a player, a card, and operate the game. 
   * The data file that your program saves records to and loads records from. Describe the format of one line in this file.
        -- the data file will store the data so that when the game quits, it can recall previous users and scores. 

6. Test Plan - Write a table with at least 6 test cases that you will run in Part 2. Each row needs the input you will type, the output you expect and one sentence on why the case matters. Your table must include:
   * one case with normal input
   * one case with a boundary value (for example zero or a very large number)
   * one case with invalid input (for example a letter typed where a number is expected)
   * one case that views or searches the list while the list is empty
   * one case that adds enough records to force the array to grow
   * one case that quits the program, starts it again and confirms that the saved records were loaded

        | # | Case type | Input I will type | Expected output | Why it matters |
        |---|-----------|-------------------|-----------------|----------------|
        | 1 | Normal    | Menu `1`, name `Jackie` | "Player added." | Confirms the add path works. |
        | 2 | Boundry value | Menu `1`, name over 15 characters  | name will either truncate or error/alert | limits the size of the file |
        | 3 | Invalid input | Menu option selection, enter random/invalid characters | Prompt "Invalid Choice, enter 1-5"| validation ensures proper data entry and   reduce compiling issues|
        | 4 | Empty List| Menu option with no data yet (ie. past player scores)| Prompt "No Players Yet"| if this is not caught, and a prompt returned, it can create an error and/or confuse the user.|
        | 5 | Array Growth | Add 5 Players| All 5 Players are listed with names and player cards| ensures records are preserved and kept in order| *** THIS WAS ELIMINATED ONCE THE GAME BECAME A 1 PLAYER GAME 
        | 6 | Save and Reload  | Play a few rounds and save game to data file.| After restart, player data and stats appear after menu selection| verifies that save and load are functioning.|

7. Research Plan - Write a 250 words describing your strategy for using AI to help you to write the code for this project.
   * In addition to your 250 words, include 3–5 prompts you might give the AI to help you generate your code.

        My strategy is to direct the AI GPT to assume the roll of a junior C developer needing clear programming direction, to stay focused on using C language and best practices for memory management and habits. I will then use each section of this outline as thorough direction for what the BINGO came should include and be structured. This could be done by turning the questions and responses into direction statements. The AI should understand the format of what the output should be, and understand any constraints that may influence generating the code or what the output should be. I want the GPT to know exactly what the output should look like before generating anything. All file structure and direction is in the prompt. All constraints are also outlined in the file. This will ensure clarity, thorough direction and less correction once it is generated. I will also review the code to ensure that it is operating as described and as expected, before making any changes. If there are errors or things are not working as expected, I will collaborate with AI to understand and resolve the functional issues. 

        1. Act as an experienced C developer helping a peer. Build a console bingo game with main.c, helpers.h, helpers.c and a text data file. Confirm understanding before writing code. (this provides context for the GPT, in the AI context window)

        2. In helpers.h. define a Card struct with a 5x5 int numbers array and a Player struct with a heap-allocated name, a players Card, a wins count and a next pointer. 

        3. Generate a starting menu on main.c for the user to select an option. It should include the following: 1 - Start Game, 2 - Player History, 3 Save & Quit. (Edited to only require one player)

        4. Write a 'checkWin' function that runs after the cards are checked for a ball match. It should check all 5 columns and rows. Treat the center as a FREE space. If there are 5 X in a row, in a column, or make an X, return "winner".

        5. When game is over,save game stats to the data file. reload the menu to start over. If user selects Save & Quit. exit the game. 

######################################
           | # | Case type | Input I will type | Expected output | Why it matters | RESULTS|
        |---|-----------|-------------------|-----------------|----------------|
        | 1 | Normal    | Menu `1`, name `Jackie` | "Player added." | Confirms the add path works. | PASS
        | 2 | Boundry value | Menu `1`, name over 15 characters  | name will either truncate or error/alert | limits the size of the file |
        | 3 | Invalid input | Menu option selection, enter random/invalid characters | Prompt "Invalid Choice, enter 1-5"| validation ensures proper data entry and   reduce compiling issues| PASS
        | 4 | Empty List| Menu option with no data yet (ie. past player scores)| Prompt "No Players Yet"| if this is not caught, and a prompt returned, it can create an error and/or confuse the user.| PASS
        | 5 | Array Growth | Add 5 Players| All 5 Players are listed with names and player cards| ensures records are preserved and kept in order| *** THIS WAS ELIMINATED ONCE THE GAME BECAME A 1 PLAYER GAME 
        | 6 | Save and Reload  | Play a few rounds and save game to data file.| After restart, player data and stats appear after menu selection| verifies that save and load are functioning.| PASS