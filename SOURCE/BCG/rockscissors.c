// rockscissors.c
// A translation of the GW-BASIC classic ROCK, SCISSORS, PAPER to strict C17.
// This file teaches standard I/O, looping, conditionals, and input validation in C.

#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include "compat.h"

int main(void) {
    // Seed the random number generator using our compatibility library.
    gw_randomize();
    
    // Clear the screen like in the classic game.
    gw_cls();

    // Print the welcome header. 
    // In BASIC, TAB(21) would advance the cursor to column 21.
    // In C, we can just print spaces.
    printf("                    GAME OF ROCK, SCISSORS, PAPER\n");
    printf("              CREATIVE COMPUTING  MORRISTOWN, NEW JERSEY\n\n\n\n");

    int q = 0; // Number of games to play

    // We use a label here to easily restart the input process if it's invalid.
    // While structured programming (loops) is preferred, labels mirror the BASIC 
    // GOTO flow precisely.
label_30:
    printf("HOW MANY GAMES? ");
    
    // scanf reads formatted input from stdin.
    // If it fails to read an integer (e.g. user types text), we clear the buffer.
    if (scanf("%d", &q) != 1) {
        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF);
        goto label_30;
    }

    // GW-BASIC line 40-50 limit to less than 11 games.
    if (q >= 11) {
        printf("SORRY, BUT WE AREN'T ALLOWED TO PLAY THAT MANY.\n");
        goto label_30;
    }

    int h = 0; // Human score
    int c = 0; // Computer score

    // Standard for loop, executing Q times (GW-BASIC line 60 FOR G=1 TO Q)
    for (int g = 1; g <= q; g++) {
        printf("\nGAME NUMBER %d\n", g);
        
        // Random computer choice: 1=Paper, 2=Scissors, 3=Rock
        int x = (int)(gw_rnd() * 3) + 1;

label_90:
        printf("3=ROCK...2=SCISSORS...1=PAPER\n");
        int k = 0;
        printf("1...2...3...WHAT'S YOUR CHOICE? ");
        
        if (scanf("%d", &k) != 1) {
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF);
            printf("INVALID.\n");
            goto label_90;
        }

        // Validate choice. BASIC did: IF (K-1)*(K-2)*(K-3)<>0 THEN ...
        if (k != 1 && k != 2 && k != 3) {
            printf("INVALID.\n");
            goto label_90;
        }

        printf("THIS IS MY CHOICE...\n");
        if (x == 1) {
            printf("...PAPER\n");
        } else if (x == 2) {
            printf("...SCISSORS\n");
        } else if (x == 3) {
            printf("...ROCK\n");
        }

        // Compare choices
        if (x == k) {
            printf("TIE GAME.  NO WINNER.\n");
            continue; // Go to the next iteration of the loop (GW-BASIC line 260 NEXT G)
        }

        // Determine the winner
        if (x > k) {
            if (k == 1 && x == 3) {
                // Rock vs Paper -> Paper wins (Human)
                printf("YOU WIN!!!\n");
                h++;
            } else {
                // Scissors vs Paper or Rock vs Scissors -> Computer wins
                printf("WOW!  I WIN!!!\n");
                c++;
            }
        } else {
            // x < k
            if (x == 1 && k == 3) {
                // Paper vs Rock -> Paper wins (Computer)
                printf("WOW!  I WIN!!!\n");
                c++;
            } else {
                // Paper vs Scissors or Scissors vs Rock -> Human wins
                printf("YOU WIN!!!\n");
                h++;
            }
        }
    }

    // Print final score
    printf("\nHERE IS THE FINAL GAME SCORE:\n");
    printf("I HAVE WON %d GAME(S).\n", c);
    printf("YOU HAVE WON %d GAME(S).\n", h);
    printf("AND %d GAME(S) ENDED IN A TIE.\n", q - (c + h));
    printf("\nTHANKS FOR PLAYING!!\n");

    return 0;
}
