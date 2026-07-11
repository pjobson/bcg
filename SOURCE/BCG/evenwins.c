#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>
#include "compat.h"

int main(void) {
    gw_randomize();

    float Y1 = 0.0f;
    float M1 = 0.0f;
    float M_arr[21];
    float Y_arr[21];
    float C = 0.0f;
    float T = 0.0f;
    float M_val = 0.0f;
    float Y_val = 0.0f;
    float R = 0.0f;
    float A1 = 0.0f;

    (void)M_arr;
    (void)Y_arr;

    printf("%31sEVEN WINS\n", "");
    printf("%15sCREATIVE COMPUTING  MORRISTOWN, NEW JERSEY\n", "");
    printf("\n\n");

    Y1 = 0.0f;
    M1 = 0.0f;

    printf("     THIS IS A TWO PERSON GAME CALLED 'EVEN WINS.'\n");
    printf("TO PLAY THE GAME, THE PLAYERS NEED 27 MARBLES OR\n");
    printf("OTHER OBJECTS ON A TABLE.\n\n\n");

    printf("     THE 2 PLAYERS ALTERNATE TURNS, WITH EACH PLAYER\n");
    printf("REMOVING FROM 1 TO 4 MARBLES ON EACH MOVE.  THE GAME\n");
    printf("ENDS WHEN THERE ARE NO MARBLES LEFT, AND THE WINNER\n");
    printf("IS THE ONE WITH AN EVEN NUMBER OF MARBLES.\n\n\n");

    printf("     THE ONLY RULES ARE THAT (1) YOU MUST ALTERNATE TURNS,\n");
    printf("(2) YOU MUST TAKE BETWEEN 1 AND 4 MARBLES EACH TURN,\n");
    printf("AND (3) YOU CANNOT SKIP A TURN.\n\n\n\n");

line_200:
    printf("     TYPE A '1' IF YOU WANT TO GO FIRST, AND TYPE\n");
    printf("A '0' IF YOU WANT ME TO GO FIRST.\n");
    printf("? ");
    scanf("%f", &C);
    printf("\n");

    if (C == 0.0f) {
        goto line_250;
    }
    goto line_1060;

line_250:
    T = 27.0f;
    M_val = 2.0f;
    printf("\nTOTAL= %g\n\n", T);

line_280:
    M1 = M1 + M_val;
    T = T - M_val;

line_300:
    printf("I PICK UP %g MARBLES.\n", M_val);
    if (T == 0.0f) goto line_880;

    printf("\nTOTAL= %g\n\n", T);

line_340:
    printf("     AND WHAT IS YOUR NEXT MOVE, MY TOTAL IS %g\n", M1);
line_350:
    printf("? ");
    scanf("%f", &Y_val);

line_360:
    printf("\n");
    if (Y_val < 1.0f) goto line_1160;
    if (Y_val > 4.0f) goto line_1160;
    if (Y_val <= T) goto line_430;

    printf("     YOU HAVE TRIED TO TAKE MORE MARBLES THAN THERE ARE\n");
    printf("LEFT.  TRY AGAIN.\n");
    goto line_350;

line_430:
    Y1 = Y1 + Y_val;
    T = T - Y_val;
    if (T == 0.0f) goto line_880;

    printf("TOTAL= %g\n\n", T);
    printf("YOUR TOTAL IS %g\n", Y1);

    if (T < 0.5f) goto line_880;

    R = T - 6.0f * (float)((int)(T / 6.0f));

    if ((int)(Y1 / 2.0f) == (Y1 / 2.0f)) goto line_700;

    if (T < 4.2f) goto line_580;
    if (R > 3.4f) goto line_620;

    M_val = R + 1.0f;
    M1 = M1 + M_val;
    T = T - M_val;
    goto line_300;

line_580:
    M_val = T;
    T = T - M_val;
    goto line_830;

line_620:
    if (R < 4.7f) goto line_660;
    if (R > 3.5f) goto line_660;
line_640:
    M_val = 1.0f;
    goto line_670;

line_660:
    M_val = 4.0f;

line_670:
    T = T - M_val;
    M1 = M1 + M_val;
    goto line_300;

line_700:
    if (R < 1.5f) goto line_1020;
    if (R > 5.3f) goto line_1020;

    M_val = R - 1.0f;
    M1 = M1 + M_val;
    T = T - M_val;

    if (T < 0.2f) goto line_790;
    goto line_300;

line_790:
    printf("I PICK UP %g MARBLES.\n\n", M_val);
    goto line_880;

line_830:
    printf("I PICK UP %g MARBLES.\n\n", M_val);
    printf("TOTAL = 0\n");
    M1 = M1 + M_val;

line_880:
    printf("THAT IS ALL OF THE MARBLES.\n\n");
    printf(" MY TOTAL IS %g , YOUR TOTAL IS %g\n\n", M1, Y1);

    if ((int)(M1 / 2.0f) == (M1 / 2.0f)) goto line_950;

    printf("     YOU WON.  DO YOU WANT TO PLAY\n");
    goto line_960;

line_950:
    printf("     I WON.  DO YOU WANT TO PLAY\n");

line_960:
    printf("AGAIN?  TYPE 1 FOR YES AND 0 FOR NO.\n");
    printf("? ");
    scanf("%f", &A1);

    if (A1 == 0.0f) goto line_1030;

    M1 = 0.0f;
    Y1 = 0.0f;
    goto line_200;

line_1020:
    goto line_640;

line_1030:
    printf("\nOK.  SEE YOU LATER.\n");
    goto line_1230;

line_1060:
    T = 27.0f;
    printf("\n\n\n");
    printf("TOTAL= %g\n\n\n", T);
    printf("WHAT IS YOUR FIRST MOVE? ");
    scanf("%f", &Y_val);
    goto line_360;

line_1160:
    printf("\nTHE NUMBER OF MARBLES YOU TAKE MUST BE A POSITIVE\n");
    printf("INTEGER BETWEEN 1 AND 4.\n\n");
    printf("     WHAT IS YOUR NEXT MOVE?\n\n");
    goto line_350;

line_1230:
    return 0;
}
