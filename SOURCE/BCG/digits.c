#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>
#include "compat.h"

int sgn(float x) {
    if (x > 0) return 1;
    if (x < 0) return -1;
    return 0;
}

int main(void) {
    gw_randomize();

    float E = 0.0f;
    int A = 0, B = 1, C = 3;
    int M[27][3], K[3][3], L_arr[9][3];
    int I, J, T, U, Q;
    int Z, Z1, Z2;
    int X;
    int N_arr[11];
    float N_in[11];
    float W;
    int N_val, S, S1, G;

    printf("%33sDIGITS\n", "");
    printf("%15sCREATIVE COMPUTING  MORRISTOWN, NEW JERSEY\n", "");
    printf("\n\n\n");

    printf("THIS IS A GAME OF GUESSING.\n");
    printf("FOR INSTRUCTIONS, TYPE '1', ELSE TYPE '0'? ");
    scanf("%f", &E);

    if (E == 0.0f) {
        goto line_360;
    }

    printf("\n");
    printf("PLEASE TAKE A PIECE OF PAPER AND WRITE DOWN\n");
    printf("THE DIGITS '0', '1', OR '2' THIRTY TIMES AT RANDOM.\n");
    printf("ARRANGE THEM IN THREE LINES OF TEN DIGITS EACH.\n");
    printf("I WILL ASK FOR THEN TEN AT A TIME.\n");
    printf("I WILL ALWAYS GUESS THEM FIRST AND THEN LOOK AT YOUR\n");
    printf("NEXT NUMBER TO SEE IF I WAS RIGHT. BY PURE LUCK,\n");
    printf("I OUGHT TO BE RIGHT TEN TIMES. BUT I HOPE TO DO BETTER\n");
    printf("THAN THAT *****\n\n\n");

line_360:
    /* READ A,B,C */
    A = 0; B = 1; C = 3;

line_400:
    for (I = 0; I <= 26; I++) {
        for (J = 0; J <= 2; J++) {
            M[I][J] = 1;
        }
    }
    for (I = 0; I <= 2; I++) {
        for (J = 0; J <= 2; J++) {
            K[I][J] = 9;
        }
    }
    for (I = 0; I <= 8; I++) {
        for (J = 0; J <= 2; J++) {
            L_arr[I][J] = 3;
        }
    }

    L_arr[0][0] = 2;
    L_arr[4][1] = 2;
    L_arr[8][2] = 2;

    Z = 26;
    Z1 = 8;
    Z2 = 2;
    X = 0;

    for (T = 1; T <= 3; T++) {
line_530:
        printf("\nTEN NUMBERS, PLEASE? ");
        scanf("%f,%f,%f,%f,%f,%f,%f,%f,%f,%f", 
              &N_in[1], &N_in[2], &N_in[3], &N_in[4], &N_in[5], 
              &N_in[6], &N_in[7], &N_in[8], &N_in[9], &N_in[10]);

        for (I = 1; I <= 10; I++) {
            N_arr[I] = (int)N_in[I];
            W = (float)N_arr[I] - 1.0f;
            if (W == (float)sgn(W)) {
                continue; /* Equivalent to IF W=SGN(W) THEN 620 (NEXT I) */
            } else {
                printf("ONLY USE THE DIGITS '0', '1', OR '2'.\n");
                printf("LET'S TRY AGAIN.\n");
                goto line_530;
            }
        }

        printf("\n%-14s%-14s%-14s%-14s\n\n", "MY GUESS", "YOUR NO.", "RESULT", "NO. RIGHT");

        for (U = 1; U <= 10; U++) {
            N_val = N_arr[U];
            S = 0;
            G = 0; /* Default initialization */

            for (J = 0; J <= 2; J++) {
                S1 = A * K[Z2][J] + B * L_arr[Z1][J] + C * M[Z][J];
                if (S > S1) {
                    continue; /* 710 IF S>S1 THEN 760 */
                }
                if (S < S1) {
                    S = S1;
                    G = J;
                    continue; /* 720 IF S<S1 THEN 740 */
                }
                if (gw_rnd() < 0.5f) {
                    continue; /* 730 IF RND(1)<.5 THEN 760 */
                }
                /* 740 S=S1: G=J */
                S = S1;
                G = J;
            }

            printf("  %-11d %-11d ", G, N_arr[U]);

            if (G == N_arr[U]) {
                X = X + 1;
                printf("RIGHT         %d\n", X);
                M[Z][N_val] = M[Z][N_val] + 1;
                L_arr[Z1][N_val] = L_arr[Z1][N_val] + 1;
                K[Z2][N_val] = K[Z2][N_val] + 1;
                Z = Z - (int)(Z / 9) * 9;
                Z = 3 * Z + N_arr[U];
            } else {
                printf("WRONG         %d\n", X);
                /* 800 GOTO 880 */
            }

            Z1 = Z - (int)(Z / 9) * 9;
            Z2 = N_arr[U];
        } /* NEXT U */
    } /* NEXT T */

    printf("\n");
    if (X > 10) goto line_980;
    if (X < 10) goto line_1010;

    printf("I GUESSED EXACTLY 1/3 OF YOUR NUMBERS.\n");
    printf("IT'S A TIE GAME.\n");
    goto line_1030;

line_980:
    printf("I GUESSED MORE THAN 1/3 OF YOUR NUMBERS.\n");
    printf("I WIN.\n");
    for (Q = 1; Q <= 10; Q++) {
        printf("\a"); /* CHR$(7) */
    }
    goto line_1030;

line_1010:
    printf("I GUESSED LESS THAN 1/3 OF YOUR NUMBERS.\n");
    printf("YOU BEAT ME.  CONGRATULATIONS *****\n");

line_1030:
    printf("\nDO YOU WANT TO TRY AGAIN (1 FOR YES, 0 FOR NO)? ");
    {
        float X_in;
        scanf("%f", &X_in);
        if (X_in == 1.0f) {
            goto line_400;
        }
    }

    printf("\n\nTHANKS FOR THE GAME.\n");

    return 0;
}
