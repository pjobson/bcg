#include <stdio.h>
#include <stdlib.h>
#include "compat.h"

/*
 * NUMBER
 *
 * This program plays a simple number guessing game where the player
 * guesses a number from 1 to 5. Five random numbers are drawn.
 * Depending on which of the five random numbers matches the player's
 * guess, different point adjustments are made. The game continues
 * until the player exceeds 500 points.
 *
 * C17 translation notes:
 * - We use a `while` loop instead of `GOTO` to run the main game cycle.
 * - In C, scanning user input is best done with `scanf()`, though robust
 *   programs might use `fgets()` and `sscanf()`.
 * - GW-BASIC `RND(1)` generates a random float between 0.0 and 1.0. We map
 *   this using `(int)(5 * gw_rnd() + 1)` which effectively gives 1 to 5.
 */

int main(void) {
    // Initialize random number generator from compat.h
    gw_randomize();

    // Print headers using simple spaces to mimic GW-BASIC's TAB(x)
    printf("                                 NUMBER\n");
    printf("               CREATIVE COMPUTING  MORRISTOWN, NEW JERSEY\n\n\n\n");

    printf("YOU HAVE 100 POINTS.  BY GUESSING NUMBERS FROM 1 TO 5, YOU\n");
    printf("CAN GAIN OR LOSE POINTS DEPENDING UPON HOW CLOSE YOU GET TO\n");
    printf("A RANDOM NUMBER SELECTED BY THE COMPUTER.\n\n");
    printf("YOU OCCASIONALLY WILL GET A JACKPOT WHICH WILL DOUBLE(!)\n");
    printf("YOUR POINT COUNT.  YOU WIN WHEN YOU GET 500 POINTS.\n\n");

    int p = 100; // Player starts with 100 points

    // Main game loop: continue as long as points are 500 or less
    while (p <= 500) {
        int g;
        printf("GUESS A NUMBER FROM 1 TO 5? ");
        
        // Read the player's guess
        if (scanf("%d", &g) != 1) {
            // If input is invalid (e.g. text), clear the input buffer and try again
            while(getchar() != '\n');
            continue;
        }

        // Generate the 5 random numbers for this turn
        int r = (int)(5 * gw_rnd() + 1);
        int s = (int)(5 * gw_rnd() + 1);
        int t = (int)(5 * gw_rnd() + 1);
        int u = (int)(5 * gw_rnd() + 1);
        int v = (int)(5 * gw_rnd() + 1);

        // GW-BASIC logic follows: checks each variable sequentially
        if (g == r) {
            p = p - 5;
        } else if (g == s) {
            p = p + 5;
        } else if (g == t) {
            p = p + p;
            printf("YOU HIT THE JACKPOT!!!\n");
        } else if (g == u) {
            p = p + 1;
        } else if (g == v) {
            p = p - (int)(p * 0.5);
        } else if (g > 5) {
            // In the original, G > 5 jumps back to input without modifying points
            continue;
        } else {
            // Fallthrough: if no match and G <= 5, it hits line 30 (P = P - 5)
            p = p - 5;
        }

        // If points exceed 500, we break out to win
        if (p > 500) {
            break;
        }
        
        // Print current points
        printf("YOU HAVE %d POINTS.\n\n", p);
    }

    // Win condition
    printf("!!!!YOU WIN!!!! WITH %d POINTS.\n", p);

    return 0;
}
