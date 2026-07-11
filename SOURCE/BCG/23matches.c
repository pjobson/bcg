/*
 * ============================================================================
 * 23 MATCHES
 * ============================================================================
 * Translated from GW-BASIC to strict C17.
 *
 * HOW THIS WORKS IN C:
 * 1. Entry Point: Every C program starts execution at the 'main' function.
 *    The 'int' return type indicates that we will return an integer to the 
 *    operating system when the program finishes (0 usually means success).
 * 2. Variables: Unlike BASIC where variables are created on the fly (like N),
 *    in C we must declare the type of each variable before using it (e.g., 
 *    'int' for integers).
 * 3. Loops: Instead of jumping around with GOTO statements, C uses structured
 *    loops like 'while (true)' to repeat blocks of code. You use 'break' to 
 *    exit a loop when a certain condition is met.
 * 4. Input/Output: We use printf() to display text and fgets()/sscanf() to 
 *    read input safely from the user. This avoids buffer overflows that can
 *    happen with standard scanf().
 * 5. Randomness: GW-BASIC's RND is replaced by a custom compatibility function
 *    gw_rnd() provided in compat.h, and we seed the random number generator
 *    using gw_randomize() at the start.
 * 
 * DEBUGGING TIPS:
 * - If the program seems to get stuck taking input, verify that you are 
 *   entering a valid number and pressing Enter.
 * - If compiling throws a warning or error, check your syntax carefully.
 *   C requires semicolons at the end of most statements.
 * ============================================================================
 */

#define _CRT_SECURE_NO_WARNINGS /* Suppress MSVC warnings for sscanf */
#include <stdio.h>    /* Provides printf, fgets, sscanf (Standard I/O) */
#include <stdlib.h>   /* Provides standard library utilities */
#include <stdbool.h>  /* Provides 'true' and 'false' boolean constants */
#include "compat.h"   /* Provides GW-BASIC compatibility functions */

int main(void) {
    /* 
     * Initialize the random number generator.
     * This is equivalent to 'RANDOMIZE TIMER' in GW-BASIC, ensuring 
     * that we get different random numbers each time the program runs.
     */
    gw_randomize();

    /* 
     * Introduction and Title
     * Using formatted strings to add padding to mimic BASIC's TAB(). 
     * %30s means "print a string, but pad it with spaces up to 30 characters wide".
     * We pass an empty string ("") to just get the spaces.
     */
    printf("%30s%s\n", "", "23 MATCHES");
    printf("%14s%s\n\n\n\n", "", "CREATIVE COMPUTING  MORRISTOWN, NEW JERSEY");

    printf(" THIS IS A GAME CALLED '23 MATCHES'.\n\n");
    printf("WHEN IT IS YOUR TURN, YOU MAY TAKE ONE, TWO, OR THREE\n");
    printf("MATCHES. THE OBJECT OF THE GAME IS NOT TO HAVE TO TAKE\n");
    printf("THE LAST MATCH.\n\n");
    printf("LET'S FLIP A COIN TO SEE WHO GOES FIRST.\n");
    printf("IF IT COMES UP HEADS, I WILL WIN THE TOSS.\n\n");

    /*
     * We define integer variables for our game state.
     * n = total matches left (starts at 23).
     * q = coin toss result (0 or 1).
     * k = player's choice of matches to remove.
     * z = computer's choice of matches to remove.
     */
    int n = 23;
    
    /* 
     * gw_rnd() returns a float from 0.0 up to 1.0. 
     * Multiplying by 2 gives us 0.0 to 1.999..., and casting to (int) 
     * drops the decimal, giving us exactly 0 or 1 randomly.
     */
    int q = (int)(2 * gw_rnd());

    if (q == 1) { 
        /* Heads - Computer wins the toss and goes first */
        printf("HEADS! I WIN! HA! HA!\n");
        printf("PREPARE TO LOSE, MEATBALL-NOSE!!\n\n");
        printf("I TAKE 2 MATCHES\n");
        
        n = n - 2;
        printf("THE NUMBER OF MATCHES IS NOW %d\n\n", n);
        printf("YOUR TURN -- YOU MAY TAKE 1, 2 OR 3 MATCHES.\n");
    } else {
        /* Tails - Player wins the toss and goes first */
        printf("TAILS! YOU GO FIRST. \n\n");
    }

    /* 
     * Main Game Loop 
     * We use a 'while (true)' infinite loop to keep playing until someone wins.
     * We will use 'break' statements inside to stop the loop when the game ends.
     */
    while (true) {
        int k = 0;
        printf("HOW MANY DO YOU WISH TO REMOVE? ");
        
        /* 
         * Input Loop for the Player
         * Keep asking until the player provides a valid number (1, 2, or 3).
         */
        while (true) {
            char buf[64];
            
            /* Read a line of text from standard input (the keyboard) */
            if (fgets(buf, sizeof(buf), stdin) != NULL) {
                /* Attempt to extract an integer (%d) from the text */
                if (sscanf(buf, "%d", &k) == 1) {
                    /* Ensure the input follows the rules */
                    if (k > 0 && k <= 3) {
                        break; /* Valid input, exit the input loop */
                    }
                }
            }
            
            /* If we get here, the input was invalid. Scold the player. */
            printf("VERY FUNNY! DUMMY!\n");
            printf("DO YOU WANT TO PLAY OR GOOF AROUND?\n");
            printf("NOW, HOW MANY MATCHES DO YOU WANT? ");
        }

        /* Deduct the player's matches from the total */
        n = n - k;
        printf("THERE ARE NOW %d MATCHES REMAINING.\n", n);

        /* 
         * Check if the player won.
         * The rule is: you don't want to take the last match. 
         * If the player leaves 1 match (or fewer), it's the computer's turn 
         * and the computer is forced to take the last match. 
         * Thus, the player wins!
         */
        if (n <= 1) {
            printf("YOU WON, FLOPPY EARS !\n");
            printf("THINK YOU'RE PRETTY SMART !\n");
            printf("LETS PLAY AGAIN AND I'LL BLOW YOUR SHOES OFF !!\n");
            break; /* Exit the main game loop */
        }

        /* 
         * Computer's Turn
         * The computer uses a simple AI strategy to try and win.
         * It wants to leave the player with a multiple of 4 plus 1 matches.
         */
        int z;
        if (n == 4) {
            z = 3;
        } else if (n == 3) {
            z = 2;
        } else if (n == 2) {
            z = 1;
        } else {
            /* 
             * If not in the end game, the computer counters the player 
             * by taking (4 - player's choice). This ensures exactly 4 
             * matches are removed every round, maintaining the winning 
             * pattern if it has the upper hand!
             */
            z = 4 - k;
        }

        printf("MY TURN ! I REMOVE %d MATCHES\n", z);
        n = n - z;

        /* 
         * Check if the computer won.
         * If the computer leaves 1 match (or fewer), the player is 
         * forced to take the last match on their next turn.
         */
        if (n <= 1) {
            printf("\nYOU POOR BOOB! YOU TOOK THE LAST MATCH! I GOTCHA!!\n");
            printf("HA ! HA ! I BEAT YOU !!!\n\n");
            printf("GOOD BYE LOSER!\n");
            break; /* Exit the main game loop */
        }

        /* Setup for the next round */
        printf("THE NUMBER OF MATCHES IS NOW %d\n\n", n);
        printf("YOUR TURN -- YOU MAY TAKE 1, 2 OR 3 MATCHES.\n");
    }

    /* 
     * Return 0 to indicate the program ran successfully. 
     * This is standard practice in C.
     */
    return 0;
}
