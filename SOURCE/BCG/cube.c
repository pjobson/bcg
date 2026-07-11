#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>
#include "compat.h"

int main(void) {
    gw_randomize();

    float A1 = 500.0f;
    float B7 = 0.0f;
    float A=0, B=0, C=0, D=0, E=0, F_=0, G=0, H=0, I=0, J=0, K=0, L=0, M=0, N=0, O=0;
    float P=0, Q=0, R=0;
    float W=0, X=0, Y=0;
    float Z=0, Z1=0, Z2=0;
    float S=0;

    printf("%34sCUBE\n", "");
    printf("%15sCREATIVE COMPUTING  MORRISTOWN, NEW JERSEY\n", "");
    printf("\n\n\n");

    printf("DO YOU WANT TO SEE THE INSTRUCTIONS? (YES--1,NO--0)\n");
    printf("? ");
    scanf("%f", &B7);

    if (B7 == 0.0f) {
        goto line_370;
    }

    printf("THIS IS A GAME IN WHICH YOU WILL BE PLAYING AGAINST THE\n");
    printf("RANDOM DECISION OF THE COMPUTER. THE FIELD OF PLAY IS A\n");
    printf("CUBE OF SIDE 3. ANY OF THE 27 LOCATIONS CAN BE DESIGNATED\n");
    printf("BY INPUTING THREE NUMBERS SUCH AS 2,3,1. AT THE START,\n");
    printf("YOU ARE AUTOMATICALLY AT LOCATION 1,1,1. THE OBJECT OF\n");
    printf("THE GAME IS TO GET TO LOCATION 3,3,3. ONE MINOR DETAIL:\n");
    printf("THE COMPUTER WILL PICK, AT RANDOM, 5 LOCATIONS AT WHICH\n");
    printf("IT WILL PLANT LAND MINES. IF YOU HIT ONE OF THESE LOCATIONS\n");
    printf("YOU LOSE. ONE OTHER DETAIL: YOU MAY MOVE ONLY ONE SPACE \n");
    printf("IN ONE DIRECTION EACH MOVE. FOR  EXAMPLE: FROM 1,1,2 YOU\n");
    printf("MAY MOVE TO 2,1,2 OR 1,1,3. YOU MAY NOT CHANGE\n");
    printf("TWO OF THE NUMBERS ON THE SAME MOVE. IF YOU MAKE AN ILLEGAL\n");
    printf("MOVE, YOU LOSE AND THE COMPUTER TAKES THE MONEY YOU MAY\n");
    printf("HAVE BET ON THAT ROUND.\n\n\n");

    printf("ALL YES OR NO QUESTIONS WILL BE ANSWERED BY A 1 FOR YES\n");
    printf("OR A 0 (ZERO) FOR NO.\n\n");

    printf("WHEN STATING THE AMOUNT OF A WAGER, PRINT ONLY THE NUMBER\n");
    printf("OF DOLLARS (EXAMPLE: 250)  YOU ARE AUTOMATICALLY STARTED WITH\n");
    printf("500 DOLLARS IN YOUR ACCOUNT.\n\n");
    printf("GOOD LUCK!\n");

line_370:
    A1 = 500.0f;

line_380:
    A = (float)((int)(3.0f * gw_rnd()));
    if (A == 0.0f) A = 3.0f;

    B = (float)((int)(3.0f * gw_rnd()));
    if (B == 0.0f) B = 2.0f;

    C = (float)((int)(3.0f * gw_rnd()));
    if (C == 0.0f) C = 3.0f;

    D = (float)((int)(3.0f * gw_rnd()));
    if (D == 0.0f) D = 1.0f;

    E = (float)((int)(3.0f * gw_rnd()));
    if (E == 0.0f) E = 3.0f;

    F_ = (float)((int)(3.0f * gw_rnd()));
    if (F_ == 0.0f) F_ = 3.0f;

    G = (float)((int)(3.0f * gw_rnd()));
    if (G == 0.0f) G = 3.0f;

    H = (float)((int)(3.0f * gw_rnd()));
    if (H == 0.0f) H = 3.0f;

    I = (float)((int)(3.0f * gw_rnd()));
    if (I == 0.0f) I = 2.0f;

    J = (float)((int)(3.0f * gw_rnd()));
    if (J == 0.0f) J = 3.0f;

    K = (float)((int)(3.0f * gw_rnd()));
    if (K == 0.0f) K = 2.0f;

    L = (float)((int)(3.0f * gw_rnd()));
    if (L == 0.0f) L = 3.0f;

    M = (float)((int)(3.0f * gw_rnd()));
    if (M == 0.0f) M = 3.0f;

    N = (float)((int)(3.0f * gw_rnd()));
    if (N == 0.0f) N = 1.0f;

    O = (float)((int)(3.0f * gw_rnd()));
    if (O == 0.0f) O = 3.0f;

    printf("WANT TO MAKE A WAGER?\n");
    printf("? ");
    scanf("%f", &Z);

    if (Z == 0.0f) {
        goto line_920;
    }

line_860:
    printf("HOW MUCH ");
    scanf("%f", &Z1);

line_876:
    if (A1 < Z1) {
        printf("TRIED TO FOOL ME; BET AGAIN");
        goto line_860;
    }

    W = 1.0f;
    X = 1.0f;
    Y = 1.0f;
    printf("\n");

line_920:
    printf("IT'S YOUR MOVE:  ");
    scanf("%f,%f,%f", &P, &Q, &R);

    if (P > W + 1.0f) goto line_1030;
    if (P == W + 1.0f) goto line_1000;
    if (Q > X + 1.0f) goto line_1030;
    if (Q == X + 1.0f) goto line_1010;
    if (R > Y + 1.0f) goto line_1030;
    goto line_1050;

line_1000:
    if (Q >= X + 1.0f) goto line_1030;
line_1010:
    if (R >= Y + 1.0f) goto line_1030;
    goto line_1050;

line_1030:
    printf("\nILLEGAL MOVE. YOU LOSE.\n");
    goto line_1440;

line_1050:
    W = P;
    X = Q;
    Y = R;

    if (P == 3.0f) {
        if (Q == 3.0f) {
            if (R == 3.0f) {
                goto line_1530;
            }
        }
    }

    if (P == A && Q == B && R == C) goto line_1400;
    if (P == D && Q == E && R == F_) goto line_1400;
    if (P == G && Q == H && R == I) goto line_1400;
    if (P == J && Q == K && R == L) goto line_1440; /* Original has 1440 instead of 1400 */
    if (P == M && Q == N && R == O) goto line_1400;

line_1380:
    printf("NEXT MOVE: ");
    goto line_920; /* was 930 */

line_1400:
    printf("******BANG******\n");
    printf("YOU LOSE!\n\n\n");

line_1440:
    if (Z == 0.0f) goto line_1580;
    printf("\n");
    Z2 = A1 - Z1;
    if (Z2 > 0.0f) {
        printf(" YOU NOW HAVE %g DOLLARS.\n", Z2);
        A1 = Z2;
        goto line_1580;
    } else {
        printf("YOU BUST.\n");
        goto line_1610;
    }

line_1530:
    printf("CONGRATULATIONS!\n");
    if (Z == 0.0f) goto line_1580;
    Z2 = A1 + Z1;
    printf("YOU NOW HAVE %g DOLLARS.\n", Z2);
    A1 = Z2;

line_1580:
    printf("DO YOU WANT TO TRY AGAIN ");
    printf("? ");
    scanf("%f", &S);
    if (S == 1.0f) {
        goto line_380;
    }

line_1610:
    printf("TOUGH LUCK!\n\n");
    printf("GOODBYE.\n");

    return 0;
}
