#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>
#include <string.h>
#include <ctype.h>
#include "compat.h"

int main(void) {
    gw_randomize();

    char A_str[11];
    float Q = 0.0f;
    int C = 0;
    int Z = 0;
    float N_in = 0.0f;
    int N = 0;
    int M = 0;
    float R = 0.0f;
    char X_str[256];

    printf("%32sFLIPFLOP\n", "");
    printf("%15sCREATIVE COMPUTING  MORRISTOWN, NEW JERSEY\n", "");
    printf("\n");
    printf("THE OBJECT OF THIS PUZZLE IS TO CHANGE THIS:\n\n");
    printf("X X X X X X X X X X\n\n");
    printf("TO THIS:\n\n");
    printf("O O O O O O O O O O\n\n");
    printf("BY TYPING THE NUMBER CORRESPONDING TO THE POSITION OF THE\n");
    printf("LETTER ON SOME NUMBERS, ONE POSITION WILL CHANGE, ON\n");
    printf("OTHERS, TWO WILL CHANGE.  TO RESET LINE TO ALL X'S, TYPE 0\n");
    printf("(ZERO) AND TO START OVER IN THE MIDDLE OF A GAME, TYPE \n");
    printf("11 (ELEVEN).\n\n");

line_180:
    Q = gw_rnd();
    printf("HERE IS THE STARTING LINE OF X'S.\n\n");
    C = 0;

line_230:
    printf("1 2 3 4 5 6 7 8 9 10\n");
    printf("X X X X X X X X X X\n\n");

    for (Z = 1; Z <= 10; Z++) {
        A_str[Z] = 'X';
    }
    A_str[0] = 'X'; /* GW-BASIC arrays are 0-indexed, and N can be 0. We set A_str[0] to X just in case. */
    goto line_320;

line_310:
    printf("ILLEGAL ENTRY--TRY AGAIN.\n");

line_320:
    printf("INPUT THE NUMBER? ");
    scanf("%f", &N_in);

    N = (int)N_in;
    if ((float)N != N_in) goto line_310;
    if (N == 11) goto line_180;
    if (N > 11) goto line_310;
    if (N < 0) goto line_310; /* Added safety for array bounds */
    if (N == 0) goto line_230;

    if (M == N) goto line_510;
    M = N;

    if (A_str[N] == 'O') goto line_480;
    A_str[N] = 'O';

line_420:
    R = tan(Q + (float)N / Q - (float)N) - sin(Q / (float)N) + 336.0f * sin(8.0f * (float)N);
    {
        float int_part = floorf(R); /* GW-BASIC INT() is floor() */
        N = (int)(10.0f * (R - int_part));
    }
    if (A_str[N] == 'O') goto line_480;
    A_str[N] = 'O';
    goto line_610;

line_480:
    A_str[N] = 'X';
    if (M == N) goto line_420;
    goto line_610;

line_510:
    if (A_str[N] == 'O') goto line_590;
    A_str[N] = 'O';

line_530:
    R = 0.592f * (1.0f / tan(Q / (float)N + Q)) / sin((float)N * 2.0f + Q) - cos((float)N);
    {
        float int_part = floorf(R);
        N = (int)(10.0f * (R - int_part));
    }
    if (A_str[N] == 'O') goto line_590;
    A_str[N] = 'O';
    goto line_610;

line_590:
    A_str[N] = 'X';
    if (M == N) goto line_530;

line_610:
    printf("1 2 3 4 5 6 7 8 9 10\n");
    for (Z = 1; Z <= 10; Z++) {
        printf("%c ", A_str[Z]);
    }
    printf("\n");
    C = C + 1;
    printf("\n");

    for (Z = 1; Z <= 10; Z++) {
        if (A_str[Z] != 'O') goto line_320;
    }

    if (C > 12) goto line_710;
    printf("VERY GOOD.  YOU GUESSED IT IN ONLY %d GUESSES.\n", C);
    goto line_720;

line_710:
    printf("TRY HARDER NEXT TIME.  IT TOOK YOU %d GUESSES.\n", C);

line_720:
    printf("DO YOU WANT TO TRY ANOTHER PUZZLE? ");
    scanf("%255s", X_str);

    if (toupper((unsigned char)X_str[0]) == 'N') goto line_780;
    printf("\n");
    goto line_180;

line_780:
    return 0;
}
