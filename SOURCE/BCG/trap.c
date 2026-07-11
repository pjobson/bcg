#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "compat.h"

/*
 * ============================================================================
 * TRAP - C17 Translation
 * ============================================================================
 * Number guessing game using a range trap.
 * Uses a basic for loop and conditionals.
 * ============================================================================
 */

int main(void) {
    gw_randomize();

    printf("                                  TRAP\n");
    printf("               CREATIVE COMPUTING  MORRISTOWN, NEW JERSEY\n\n\n\n");

    int g = 6;
    int n = 100;
    
    printf("INSTRUCTIONS? ");
    char z_str[10];
    if (scanf("%9s", z_str) == 1) {
        if (z_str[0] == 'Y' || z_str[0] == 'y') {
            printf("I AM THINKING OF A NUMBER BETWEEN 1 AND %d\n", n);
            printf("TRY TO GUESS MY NUMBER. ON EACH GUESS,\n");
            printf("YOU ARE TO ENTER 2 NUMBERS, TRYING TO TRAP\n");
            printf("MY NUMBER BETWEEN THE TWO NUMBERS. I WILL\n");
            printf("TELL YOU IF YOU HAVE TRAPPED MY NUMBER, IF MY\n");
            printf("NUMBER IS LARGER THAN YOUR TWO NUMBERS, OR IF\n");
            printf("MY NUMBER IS SMALLER THAN YOUR TWO NUMBERS.\n");
            printf("IF YOU WANT TO GUESS ONE SINGLE NUMBER, TYPE\n");
            printf("YOUR GUESS FOR BOTH YOUR TRAP NUMBERS.\n");
            printf("YOU GET %d GUESSES TO GET MY NUMBER.\n", g);
        }
    }
    
    while (1) {
        int x = (int)(n * gw_rnd()) + 1;
        int q;
        int guessed_correctly = 0;
        
        for (q = 1; q <= g; q++) {
            printf("\nGUESS #%d ? ", q);
            int a, b;
            
            if (scanf("%d,%d", &a, &b) != 2) {
                if (scanf("%d %d", &a, &b) != 2) {
                    return 0; // exit on invalid
                }
            }
            
            if (a == b && x == a) {
                printf("YOU GOT IT!!!\n");
                guessed_correctly = 1;
                break;
            }
            
            if (a > b) {
                int r = a;
                a = b;
                b = r;
            }
            
            if (a <= x && x <= b) {
                printf("YOU HAVE TRAPPED MY NUMBER.\n");
            } else if (x < a) {
                printf("MY NUMBER IS SMALLER THAN YOUR TRAP NUMBERS.\n");
            } else {
                printf("MY NUMBER IS LARGER THAN YOUR TRAP NUMBERS.\n");
            }
        }
        
        if (!guessed_correctly) {
            printf("SORRY, THAT'S %d GUESSES. THE NUMBER WAS %d\n\n", g, x);
        }
        
        printf("\nTRY AGAIN.\n\n");
    }

    return 0;
}
