// awari.c
// Translation of the classic BASIC "AWARI" (Mancala) to strict C17.

#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "compat.h"

int B[14], G[14];
long long F[50];
int N_games = 0;
int E, C, M, H, D, P, K, Q, A, L, R;

void get_input_move(void) {
    char buf[256];
    if (fgets(buf, sizeof(buf), stdin) != NULL) {
        M = atoi(buf);
    } else {
        M = 0;
    }
}

void gosub_500(void) {
    int I;
    printf("\n\n   ");
    for (I = 12; I >= 7; I--) {
        if (B[I] < 10) printf(" ");
        printf("%d ", B[I]);
    }
    printf("\n%d                       %d\n   ", B[13], B[6]);
    for (I = 0; I <= 5; I++) {
        if (B[I] < 10) printf(" ");
        printf("%d ", B[I]);
    }
    printf("\n\n");
}

void gosub_600(void) {
    P = B[M];
    B[M] = 0;
    for (; P >= 1; P--) {
        M = M + 1;
        if (M > 13) M = M - 14;
        B[M] = B[M] + 1;
    }
    if (B[M] == 1 && M != 6 && M != 13 && B[12 - M] != 0) {
        B[H] = B[H] + B[12 - M] + 1;
        B[M] = 0;
        B[12 - M] = 0;
    }
}

void gosub_200(void) {
    int I, J;
    K = M;
    gosub_600();
    E = 0;
    if (K > 6) K = K - 7;
    C = C + 1;
    if (C < 9) {
        F[N_games] = F[N_games] * 6 + K;
    }
    for (I = 0; I <= 5; I++) {
        if (B[I] != 0) {
            for (J = 7; J <= 12; J++) {
                if (B[J] != 0) {
                    E = 1;
                    return;
                }
            }
            return;
        }
    }
}

void gosub_110(void) {
L110:
    get_input_move();
    if (M < 7 && M > 0) {
        M = M - 1;
        goto L130;
    }
L120:
    printf("ILLEGAL MOVE\nAGAIN? ");
    goto L110;
L130:
    if (B[M] == 0) goto L120;
    H = 6;
    gosub_200();
    gosub_500();
}

void gosub_100(void) {
    printf("AGAIN? ");
    gosub_110();
}

void gosub_800(void) {
    int I, J;
    D = -99;
    H = 13;
    for (I = 0; I <= 13; I++) G[I] = B[I];
    
    for (J = 7; J <= 12; J++) {
        if (B[J] == 0) continue;
        
        M = J;
        gosub_600();
        
        Q = 0; // Fixes original BASIC typo (G=0)
        
        for (I = 0; I <= 5; I++) {
            if (B[I] == 0) continue;
            
            L = B[I] + I;
            R = 0;
            
            while (L > 13) {
                L = L - 14;
                R = 1;
            }
            
            if (B[L] == 0 && L != 6 && L != 13) {
                R = B[12 - L] + R;
            }
            
            if (R > Q) Q = R;
        }
        
        Q = B[13] - B[6] - Q;
        if (C <= 8) {
            K = J;
            if (K > 6) K = K - 7;
            
            for (I = 0; I < N_games; I++) {
                double target = F[I] / pow(6.0, 7.0 - C) + 0.1;
                if ((F[N_games] * 6 + K) == (long long)target) {
                    Q = Q - 2;
                }
            }
        }
        
        for (I = 0; I <= 13; I++) B[I] = G[I];
        
        if (Q >= D) {
            A = J;
            D = Q;
        }
    }
    
    M = A;
    printf("%c ", (char)(42 + M));
    gosub_200();
}

int main(void) {
    int I;
    gw_randomize();
    
    N_games = 0;
    
    printf("                                  AWARI\n");
    printf("               CREATIVE COMPUTING  MORRISTOWN, NEW JERSEY\n");

L20:
    printf("\n\n");
    E = 0;
    for (I = 0; I <= 12; I++) B[I] = 3;
    C = 0;
    F[N_games] = 0;
    B[13] = 0;
    B[6] = 0;
    
L35:
    gosub_500();
L40:
    printf("YOUR MOVE? ");
    gosub_110();
    
    if (E == 0) goto L80;
    if (M == H) gosub_100();
    if (E == 0) goto L80;
    
    printf("MY MOVE IS ");
    gosub_800();
    
    if (E == 0) goto L80;
    if (M == H) {
        printf(", ");
        gosub_800();
    }
    
    if (E > 0) goto L35;
    
L80:
    printf("\n\nGAME OVER\n");
    D = B[6] - B[13];
    if (D < 0) {
        printf("I WIN BY %d POINTS\n", -D);
        goto L20;
    }
    N_games = N_games + 1;
    if (D == 0) {
        printf("DRAWN GAME\n");
        goto L20;
    }
    printf("YOU WIN BY %d POINTS\n", D);
    goto L20;
    
    return 0;
}
