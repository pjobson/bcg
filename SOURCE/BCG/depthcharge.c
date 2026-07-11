#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>
#include <string.h>
#include "compat.h"

int main(void) {
    gw_randomize();

    float G = 0.0f;
    int N = 0;
    float A = 0.0f, B = 0.0f, C = 0.0f;
    float X = 0.0f, Y = 0.0f, Z = 0.0f;
    int D = 0;
    char A_str[256];

    printf("%30sDEPTH CHARGE\n", "");
    printf("%15sCREATIVE COMPUTING  MORRISTOWN, NEW JERSEY\n", "");
    printf("\n\n\n");

    printf("DIMENSION OF SEARCH AREA? ");
    scanf("%f", &G);
    printf("\n");

    N = (int)(log(G) / log(2.0)) + 1;

    printf("YOU ARE THE CAPTAIN OF THE DESTROYER USS COMPUTER\n");
    printf("AN ENEMY SUB HAS BEEN CAUSING YOU TROUBLE.  YOUR\n");
    printf("MISSION IS TO DESTROY IT.  YOU HAVE %d SHOTS.\n", N);
    printf("SPECIFY DEPTH CHARGE EXPLOSION POINT WITH A\n");
    printf("TRIO OF NUMBERS -- THE FIRST TWO ARE THE\n");
    printf("SURFACE COORDINATES; THE THIRD IS THE DEPTH.\n");

line_100:
    printf("\nGOOD LUCK !\n\n");

    A = (float)((int)(G * gw_rnd()));
    B = (float)((int)(G * gw_rnd()));
    C = (float)((int)(G * gw_rnd()));

    for (D = 1; D <= N; D++) {
        printf("\nTRIAL # %d ? ", D);
        scanf("%f,%f,%f", &X, &Y, &Z);

        if (fabs(X - A) + fabs(Y - B) + fabs(Z - C) == 0.0f) {
            goto line_300;
        }

        /* GOSUB 500 */
        printf("SONAR REPORTS SHOT WAS ");
        if (Y > B) printf("NORTH");
        if (Y < B) printf("SOUTH");
        if (X > A) printf("EAST");
        if (X < A) printf("WEST");
        if (Y != B || X != A) printf(" AND");
        if (Z > C) printf(" TOO LOW.\n");
        if (Z < C) printf(" TOO HIGH.\n");
        if (Z == C) printf(" DEPTH OK.\n");

        printf("\n");
    }

    printf("\nYOU HAVE BEEN TORPEDOED!  ABANDON SHIP!\n");
    printf("THE SUBMARINE WAS AT %g , %g , %g\n", A, B, C);
    goto line_400;

line_300:
    printf("\nB O O M ! ! YOU FOUND IT IN %d TRIES!\n", D);

line_400:
    printf("\n\nANOTHER GAME (Y OR N)? ");
    scanf("%255s", A_str);

    if (A_str[0] == 'Y' || A_str[0] == 'y') {
        goto line_100;
    }

    printf("OK.  HOPE YOU ENJOYED YOURSELF.\n");
    return 0;
}
