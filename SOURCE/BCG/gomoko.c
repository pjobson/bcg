#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "compat.h"

// Gomoko
// A C17 translation of the original GW-BASIC program.

void game_loop(void) {
    int A[20][20] = {0};
    int N = 0, I = 0, J = 0, X = 0, Y = 0, L = 0, E = 0, F = 0, Q = 0;
    char input_buf[256];

label_110:
    printf("WHAT IS YOUR BOARD SIZE (MIN 7/ MAX 19)? ");
    if (fgets(input_buf, sizeof(input_buf), stdin)) {
        N = (int)strtol(input_buf, NULL, 10);
    }
    if (N > 6) goto label_117;

label_116:
    goto label_120;

label_117:
    if (N < 20) goto label_210;

label_120:
    printf("I SAID, THE MINIMUM IS 7, THE MAXIMUM IS 19.\n");
    goto label_110;

label_210:
    for (I = 1; I <= N; I++) {
        for (J = 1; J <= N; J++) {
            A[I][J] = 0;
        }
    }

label_300:
    printf("\nWE ALTERNATE MOVES.  YOU GO FIRST...\n\n");

label_310:
    printf("YOUR PLAY (I,J)? ");
    if (fgets(input_buf, sizeof(input_buf), stdin)) {
        if (sscanf(input_buf, "%d,%d", &I, &J) != 2) {
            if (sscanf(input_buf, "%d %d", &I, &J) != 2) {
                I = (int)strtol(input_buf, NULL, 10);
            }
        }
    }
    printf("\n");

label_320:
    if (I == -1) goto label_980;

label_330:
    X = I;
    Y = J;
    // GOSUB 910
    L = 1;
    if (X < 1 || X > N || Y < 1 || Y > N) L = 0;
    
    if (L == 1) goto label_410;

label_340:
    printf("ILLEGAL MOVE.  TRY AGAIN...\n");
    goto label_310;

label_410:
    if (A[I][J] == 0) goto label_440;

label_420:
    printf("SQUARE OCCUPIED.  TRY AGAIN...\n");
    goto label_310;

label_440:
    A[I][J] = 1;

    // REM *** COMPUTER TRIES AN INTELLIGENT MOVE ***
label_510:
    for (E = -1; E <= 1; E++) {
        for (F = -1; F <= 1; F++) {
            if (E + F - E * F == 0) goto label_590;

label_540:
            // Original GW-BASIC bug: X=I+F, Y=J+F instead of X=I+E, Y=J+F
            // We faithfully preserve original logic.
            X = I + F;
            Y = J + F;
            
            L = 1;
            if (X < 1 || X > N || Y < 1 || Y > N) L = 0;

label_570:
            if (L == 0) goto label_590;

label_580:
            if (A[X][Y] == 1) goto label_710;

label_590:
            ; // Loop iteration complete
        }
    }

    // REM *** COMPUTER TRIES A RANDOM MOVE ***
label_610:
    X = (int)(N * gw_rnd() + 1.0f);
    Y = (int)(N * gw_rnd() + 1.0f);
    L = 1;
    if (X < 1 || X > N || Y < 1 || Y > N) L = 0;
    if (L == 0) goto label_610;

label_650:
    if (A[X][Y] != 0) goto label_610;

label_660:
    A[X][Y] = 2;
    // GOSUB 810
    for (int R = 1; R <= N; R++) {
        for (int C = 1; C <= N; C++) {
            printf("%d ", A[R][C]);
        }
        printf("\n");
    }
    printf("\n");
    goto label_310;

label_710:
    X = I - E;
    Y = J - F;
    L = 1;
    if (X < 1 || X > N || Y < 1 || Y > N) L = 0;

label_750:
    if (L == 0) goto label_610;

label_760:
    goto label_650;

label_980:
    printf("\nTHANKS FOR THE GAME!!\n");
    printf("PLAY AGAIN (1 FOR YES, 0 FOR NO)? ");
    if (fgets(input_buf, sizeof(input_buf), stdin)) {
        Q = (int)strtol(input_buf, NULL, 10);
    }
    if (Q == 1) goto label_110;

// label_999:
    return;
}

int main(void) {
    gw_randomize();

    printf("%*sGOMOKO\n", 33, "");
    printf("%*sCREATIVE COMPUTING  MORRISTOWN, NEW JERSEY\n\n\n\n", 15, "");

    printf("WELCOME TO THE ORIENTAL GAME OF GOMOKO.\n\n");
    printf("THE GAME IS PLAYED ON AN N BY N GRID OF A SIZE\n");
    printf("THAT YOU SPECIFY.  DURING YOUR PLAY, YOU MAY COVER ONE GRID\n");
    printf("INTERSECTION WITH A MARKER. THE OBJECT OF THE GAME IS TO GET\n");
    printf("5 ADJACENT MARKERS IN A ROW -- HORIZONTALLY, VERTICALLY, OR\n");
    printf("DIAGONALLY.  ON THE BOARD DIAGRAM, YOUR MOVES ARE MARKED\n");
    printf("WITH A '1' AND THE COMPUTER MOVES WITH A '2'.\n\n");
    printf("THE COMPUTER DOES NOT KEEP TRACK OF WHO HAS WON.\n");
    printf("TO END THE GAME, TYPE -1,-1 FOR YOUR MOVE.\n\n");

    game_loop();
    return 0;
}
