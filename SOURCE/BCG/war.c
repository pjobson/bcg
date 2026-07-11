#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "compat.h"

/*
 * ============================================================================
 * WAR - C17 Translation
 * ============================================================================
 * A simulation of the card game War.
 * The deck array is initialized in standard C format. 
 * A simple while loop is used to draw cards and compare them.
 * ============================================================================
 */

int main(void) {
    gw_randomize();

    printf("                                  WAR\n");
    printf("               CREATIVE COMPUTING  MORRISTOWN, NEW JERSEY\n\n\n\n");

    const char *deck[52] = {
        "S-2", "H-2", "C-2", "D-2", "S-3", "H-3", "C-3", "D-3",
        "S-4", "H-4", "C-4", "D-4", "S-5", "H-5", "C-5", "D-5",
        "S-6", "H-6", "C-6", "D-6", "S-7", "H-7", "C-7", "D-7",
        "S-8", "H-8", "C-8", "D-8", "S-9", "H-9", "C-9", "D-9",
        "S-10","H-10","C-10","D-10","S-J", "H-J", "C-J", "D-J",
        "S-Q", "H-Q", "C-Q", "D-Q", "S-K", "H-K", "C-K", "D-K",
        "S-A", "H-A", "C-A", "D-A"
    };

    printf("THIS IS THE CARD GAME OF WAR.  EACH CARD IS GIVEN BY SUIT-#\n");
    printf("AS S-7 FOR SPADE 7.  DO YOU WANT DIRECTIONS? ");
    
    char b_str[10];
    while (1) {
        if (scanf("%9s", b_str) != 1) return 0;
        if (strcmp(b_str, "NO") == 0 || strcmp(b_str, "no") == 0 || strcmp(b_str, "N") == 0 || strcmp(b_str, "n") == 0) {
            break;
        } else if (strcmp(b_str, "YES") == 0 || strcmp(b_str, "yes") == 0 || strcmp(b_str, "Y") == 0 || strcmp(b_str, "y") == 0) {
            printf("THE COMPUTER GIVES YOU AND IT A 'CARD'.  THE HIGHER CARD\n");
            printf("(NUMERICALLY) WINS.  THE GAME ENDS WHEN YOU CHOOSE NOT TO\n");
            printf("CONTINUE OR WHEN YOU HAVE FINISHED THE PACK.\n");
            break;
        } else {
            printf("YES OR NO, PLEASE.  ");
        }
    }

    printf("\n\n");

    /* Shuffle cards */
    int l[52];
    for (int j = 0; j < 52; j++) {
        int r;
        int unique;
        do {
            unique = 1;
            r = (int)(52 * gw_rnd());
            for (int k = 0; k < j; k++) {
                if (l[k] == r) {
                    unique = 0;
                    break;
                }
            }
        } while (!unique);
        l[j] = r;
    }

    int p = 0;
    int a1 = 0, b1 = 0; // a1: computer score, b1: user score

    while (p < 52) {
        int m1 = l[p];
        p++;
        int m2 = l[p];
        p++;

        printf("\nYOU: %s\tCOMPUTER: %s\n", deck[m1], deck[m2]);

        /* Original logic: N1=INT((M1-.5)/4) 
           Since our indices are 0-51, we can simply divide by 4. */
        int n1 = m1 / 4;
        int n2 = m2 / 4;

        if (n1 < n2) {
            a1++;
            printf("THE COMPUTER WINS!!! YOU HAVE %d AND THE COMPUTER HAS %d\n", b1, a1);
        } else if (n1 > n2) {
            b1++;
            printf("YOU WIN. YOU HAVE %d AND THE COMPUTER HAS %d\n", b1, a1);
        } else {
            printf("TIE.  NO SCORE CHANGE.\n");
        }

        if (p >= 52) {
            printf("\n\nWE HAVE RUN OUT OF CARDS.  FINAL SCORE:  YOU: %d", b1);
            printf("  THE COMPUTER: %d\n\n", a1);
            break;
        }

        while (1) {
            printf("DO YOU WANT TO CONTINUE? ");
            char v_str[10];
            if (scanf("%9s", v_str) != 1) return 0;
            
            if (strcmp(v_str, "YES") == 0 || strcmp(v_str, "yes") == 0 || strcmp(v_str, "Y") == 0 || strcmp(v_str, "y") == 0) {
                break; // Break inner loop, continue game
            } else if (strcmp(v_str, "NO") == 0 || strcmp(v_str, "no") == 0 || strcmp(v_str, "N") == 0 || strcmp(v_str, "n") == 0) {
                goto END_GAME; // Break out of all loops
            } else {
                printf("YES OR NO, PLEASE.  \n");
            }
        }
    }

END_GAME:
    printf("THANKS FOR PLAYING.  IT WAS FUN.\n\n");

    return 0;
}
