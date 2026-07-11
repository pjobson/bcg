#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "compat.h"

/*
 * REVERSE
 *
 * A game where the player must sort a scrambled list of numbers from 1 to N
 * by specifying how many items from the left to reverse.
 *
 * C17 translation notes:
 * - Direct translation of the GW-BASIC algorithm.
 * - String comparisons handle "YES"/"NO" safely.
 */

void clear_input(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

void print_rules(int n) {
    printf("\nTHIS IS THE GAME OF 'REVERSE'.  TO WIN, ALL YOU HAVE\n");
    printf("TO DO IS ARRANGE A LIST OF NUMBERS (1 THROUGH %d)\n", n);
    printf("IN NUMERICAL ORDER FROM LEFT TO RIGHT.  TO MOVE, YOU\n");
    printf("TELL ME HOW MANY NUMBERS (COUNTING FROM THE LEFT) TO\n");
    printf("REVERSE.  FOR EXAMPLE, IF THE CURRENT LIST IS:\n\n");
    printf("2 3 4 5 1 6 7 8 9\n\n");
    printf("AND YOU REVERSE 4, THE RESULT WILL BE:\n\n");
    printf("5 4 3 2 1 6 7 8 9\n\n");
    printf("NOW IF YOU REVERSE 5, YOU WIN!\n\n");
    printf("1 2 3 4 5 6 7 8 9\n\n");
    printf("NO DOUBT YOU WILL LIKE THIS GAME, BUT\n");
    printf("IF YOU WANT TO QUIT, REVERSE 0 (ZERO).\n\n");
}

int main(void) {
    gw_randomize();

    printf("                                REVERSE\n");
    printf("               CREATIVE COMPUTING  MORRISTOWN, NEW JERSEY\n\n\n\n");

    printf("REVERSE -- A GAME OF SKILL\n\n");

    int n = 9;
    int a[21]; // 1-indexed up to 20

    printf("DO YOU WANT THE RULES? ");
    char ans[256];
    if (fgets(ans, sizeof(ans), stdin)) {
        ans[strcspn(ans, "\r\n")] = '\0';
        if (strcmp(ans, "NO") != 0 && strcmp(ans, "no") != 0) {
            print_rules(n);
        }
    }

restart_game:
    // Make a random list
    // Guarantee A[1] != 1 so it's not solved on turn 0
    a[1] = (int)((n - 1) * gw_rnd() + 2);
    
    for (int k = 2; k <= n; k++) {
        while (1) {
            a[k] = (int)(n * gw_rnd() + 1);
            int duplicate = 0;
            for (int j = 1; j < k; j++) {
                if (a[k] == a[j]) {
                    duplicate = 1;
                    break;
                }
            }
            if (!duplicate) {
                break;
            }
        }
    }

    printf("\nHERE WE GO ... THE LIST IS:\n");
    int t = 0; // Move counter

print_list:
    printf("\n");
    for (int k = 1; k <= n; k++) {
        printf("%d ", a[k]);
    }
    printf("\n\n");

ask_reverse:
    printf("HOW MANY SHALL I REVERSE? ");
    int r = 0;
    if (scanf("%d", &r) != 1) {
        clear_input();
        goto ask_reverse;
    }

    if (r == 0) {
        goto end_game;
    }

    if (r > n || r < 0) {
        printf("OOPS! TOO MANY! I CAN REVERSE AT MOST %d\n", n);
        goto ask_reverse;
    }

    t++;

    // Reverse R numbers
    for (int k = 1; k <= r / 2; k++) {
        int z = a[k];
        a[k] = a[r - k + 1];
        a[r - k + 1] = z;
    }

    printf("\n");
    for (int k = 1; k <= n; k++) {
        printf("%d ", a[k]);
    }
    printf("\n\n");

    // Check for win
    for (int k = 1; k <= n; k++) {
        if (a[k] != k) {
            goto ask_reverse;
        }
    }

    printf("YOU WON IT IN %d MOVES!!!\n\n", t);

end_game:
    clear_input();
    printf("\nTRY AGAIN (YES OR NO)? ");
    if (fgets(ans, sizeof(ans), stdin)) {
        ans[strcspn(ans, "\r\n")] = '\0';
        if (strcmp(ans, "YES") == 0 || strcmp(ans, "yes") == 0) {
            goto restart_game;
        }
    }

    printf("\nO.K. HOPE YOU HAD FUN!!\n");
    return 0;
}
