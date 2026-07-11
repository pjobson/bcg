#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "compat.h"

int main(void) {
    gw_randomize();

    printf("%32sBULLSEYE\n", "");
    printf("%15sCREATIVE COMPUTING  MORRISTOWN, NEW JERSEY\n", "");
    printf("\n\n\n");
    
    printf("IN THIS GAME, UP TO 20 PLAYERS THROW DARTS AT A TARGET\n");
    printf("WITH 10, 20, 30, AND 40 POINT ZONES.  THE OBJECTIVE IS\n");
    printf("TO GET 200 POINTS.\n\n");
    printf("THROW               DESCRIPTION                      PROBABLE SCORE\n");
    printf(" 1                  FAST OVERARM                     BULLSEYE OR COMPLETE MISS\n");
    printf(" 2                  CONTROLLED OVERARM               10, 20 OR 30 POINTS\n");
    printf(" 3                  UNDERARM                         ANYTHING\n\n");
    
    char A_str[21][256];
    int S[21] = {0};
    int W[11] = {0};
    int M = 0;
    int R = 0;
    
    char input[256];
    int N = 0;
    printf("HOW MANY PLAYERS? ");
    if (fgets(input, sizeof(input), stdin)) N = atoi(input);
    if (N < 1) N = 1;
    if (N > 20) N = 20;
    
    printf("\n");
    
    for (int I = 1; I <= N; I++) {
        printf("NAME OF PLAYER #%d? ", I);
        if (fgets(A_str[I], sizeof(A_str[I]), stdin)) {
            A_str[I][strcspn(A_str[I], "\n")] = 0;
        }
    }
    
L150:
    R = R + 1;
    printf("\nROUND %d\n---------\n", R);
    
    for (int I = 1; I <= N; I++) {
L170:
        printf("\n%s'S THROW? ", A_str[I]);
        int T = 0;
        if (fgets(input, sizeof(input), stdin)) T = atoi(input);
        
        if (T < 1 || T > 3) {
            printf("INPUT 1, 2, OR 3!\n");
            goto L170;
        }
        
        float P1, P2, P3, P4;
        
        if (T == 1 || T == 3) {
            P1 = 0.65f; P2 = 0.55f; P3 = 0.5f; P4 = 0.5f;
        } else if (T == 2) {
            P1 = 0.99f; P2 = 0.77f; P3 = 0.43f; P4 = 0.01f;
        } else {
            // Unreachable in BASIC, but just in case
            P1 = 0.95f; P2 = 0.75f; P3 = 0.45f; P4 = 0.05f;
        }
        
        float U = gw_rnd();
        int B = 0;
        if (U >= P1) {
            printf("BULLSEYE!!  40 POINTS!\n");
            B = 40;
        } else if (U >= P2) {
            printf("30-POINT ZONE!\n");
            B = 30;
        } else if (U >= P3) {
            printf("20-POINT ZONE\n");
            B = 20;
        } else if (U >= P4) {
            printf("WHEW!  10 POINTS.\n");
            B = 10;
        } else {
            printf("MISSED THE TARGET!  TOO BAD.\n");
            B = 0;
        }
        
        S[I] = S[I] + B;
        printf("TOTAL SCORE = %d\n", S[I]);
    }
    
    for (int I = 1; I <= N; I++) {
        if (S[I] >= 200) {
            M = M + 1;
            if (M <= 10) {
                W[M] = I;
            }
        }
    }
    
    if (M == 0) goto L150;
    
    printf("\nWE HAVE A WINNER!!\n\n");
    for (int I = 1; I <= M && I <= 10; I++) {
        printf("%s SCORED %d POINTS.\n", A_str[W[I]], S[W[I]]);
    }
    
    printf("\nTHANKS FOR THE GAME.\n");
    return 0;
}
