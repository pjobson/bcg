#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "compat.h"

int main(void) {
    gw_randomize();
    
    printf("%34sBOWL\n", "");
    printf("%15sCREATIVE COMPUTING  MORRISTOWN, NEW JERSEY\n", "");
    printf("\n\n\n");
    
    int C[20];
    int A[150][7];
    char input[256];
    
    printf("WELCOME TO THE ALLEY\n");
    printf("BRING YOUR FRIENDS\n");
    printf("OKAY LET'S FIRST GET ACQUAINTED\n\n");
    printf("THE INSTRUCTIONS (Y/N)\n");
    
    if (!fgets(input, sizeof(input), stdin)) return 0;
    
    if (input[0] == 'Y' || input[0] == 'y') {
        printf("THE GAME OF BOWLING TAKES MIND AND SKILL.DURING THE GAME\n");
        printf("THE COMPUTER WILL KEEP SCORE.YOU MAY COMPETE WITH\n");
        printf("OTHER PLAYERS[UP TO FOUR].YOU WILL BE PLAYING TEN FRAMES\n");
        printf("ON THE PIN DIAGRAM 'O' MEANS THE PIN IS DOWN...'+' MEANS THE\n");
        printf("PIN IS STANDING.AFTER THE GAME THE COMPUTER WILL SHOW YOUR\n");
        printf("SCORES .\n");
    }

L1530:
    printf("FIRST OF ALL...HOW MANY ARE PLAYING? ");
    if (!fgets(input, sizeof(input), stdin)) return 0;
    int R = atoi(input);
    if (R < 1) R = 1;
    
    printf("\nVERY GOOD...\n");

L1890:    
    for (int I = 1; I <= 100; I++) {
        for (int J = 1; J <= 6; J++) {
            A[I][J] = 0;
        }
    }
    
    int F = 1;
L2070:
    for (int P = 1; P <= R; P++) {
        int M = 0;
        int B = 1;
        int Q = 0;
        
        for (int I = 1; I <= 15; I++) C[I] = 0;
        
L2520:
        printf("TYPE ROLL TO GET THE BALL GOING.\n");
        if (!fgets(input, sizeof(input), stdin)) return 0;
        
        int K = 0;
        int D = 0;
        
        for (int I = 1; I <= 20; I++) {
            int X = (int)(gw_rnd() * 100.0f);
            int J;
            for (J = 1; J <= 10; J++) {
                if (X < 15 * J) goto L3330;
            }
L3330:
            if (15 * J - X >= 1 && 15 * J - X <= 15) {
                C[15 * J - X] = 1;
            }
        }
        
        printf("PLAYER:%d FRAME:%d BALL:%d\n", P, F, B);
        
        for (int I = 0; I <= 3; I++) {
            printf("\n");
            for (int J = 1; J <= 4 - I; J++) {
                K = K + 1;
                
                if (J == 1) {
                    for (int tab_idx = 0; tab_idx < I; tab_idx++) printf(" ");
                }
                
                if (C[K] == 1) {
                    printf("O ");
                } else {
                    printf("+ ");
                }
            }
        }
        printf("\n\n");
        
        for (int I = 1; I <= 10; I++) {
            D = D + C[I];
        }
        
        if (D - M == 0) {
            printf("GUTTER!!\n");
        }
        
        if (B == 1 && D == 10) {
            printf("STRIKE!!!!!    \n");
            Q = 3;
        }
        
        if (B == 2 && D == 10) {
            printf("SPARE!!!!\n");
            Q = 2;
        }
        
        if (B == 2 && D < 10) {
            printf("ERROR!!!\n");
            Q = 1;
        }
        
        if (B == 1 && D < 10) {
            printf("ROLL YOUR 2ND BALL\n");
        }
        
L6210:
        printf("\n");
        A[F * P][B] = D;
        
        if (B == 2) goto L7020;
        
        B = 2;
        M = D;
        if (Q == 3) goto L6210;
        
        A[F * P][B] = D - M;
        if (Q == 0) goto L2520;
        
L7020:
        A[F * P][3] = Q;
    }
    
    F = F + 1;
    if (F < 11) goto L2070;
    
    printf("FRAMES\n");
    for (int I = 1; I <= 10; I++) {
        printf("%d ", I);
    }
    printf("\n");
    
    for (int P = 1; P <= R; P++) {
        for (int I = 1; I <= 3; I++) {
            for (int J = 1; J <= 10; J++) {
                printf("%d ", A[J * P][I]);
            }
            printf("\n");
        }
        printf("\n");
    }
    
    printf("DO YOU WANT ANOTHER GAME? ");
    if (fgets(input, sizeof(input), stdin)) {
        if (input[0] == 'Y' || input[0] == 'y') {
            goto L1890;
        }
    }
    
    return 0;
}
