#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include "compat.h"

int main(void) {
    gw_randomize();

    int F[13];
    int Q, S, V;
    float X_in;
    int X;
    int A, B, R;
    char Z_str[256];

    printf("%34sDICE\n", "");
    printf("%15sCREATIVE COMPUTING  MORRISTOWN, NEW JERSEY\n", "");
    printf("\n\n\n");

    printf("THIS PROGRAM SIMULATES THE ROLLING OF A\n");
    printf("PAIR OF DICE.\n");
    printf("YOU ENTER THE NUMBER OF TIMES YOU WANT THE COMPUTER TO\n");
    printf("'ROLL' THE DICE.  WATCH OUT, VERY LARGE NUMBERS TAKE\n");
    printf("A LONG TIME.  IN PARTICULAR, NUMBERS OVER 5000.\n");

line_80:
    for (Q = 1; Q <= 12; Q++) {
        F[Q] = 0;
    }

    printf("\n\nHOW MANY ROLLS? ");
    scanf("%f", &X_in);
    X = (int)X_in;

    for (S = 1; S <= X; S++) {
        A = (int)(6.0f * gw_rnd() + 1.0f);
        B = (int)(6.0f * gw_rnd() + 1.0f);
        R = A + B;
        if (R >= 2 && R <= 12) {
            F[R] = F[R] + 1;
        }
    }

    printf("\n");
    printf("%-14s%-14s\n", "TOTAL SPOTS", "NUMBER OF TIMES");

    for (V = 2; V <= 12; V++) {
        printf(" %-13d %d\n", V, F[V]);
    }

    printf("\n\n\nTRY AGAIN? ");
    scanf("%255s", Z_str);

    /* GW-BASIC IF Z$="YES" ... */
    if (strcmp(Z_str, "YES") == 0 || strcmp(Z_str, "yes") == 0) {
        goto line_80;
    }

    return 0;
}
