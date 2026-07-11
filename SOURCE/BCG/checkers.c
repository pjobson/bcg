#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <stdbool.h>
#include <string.h>
#include "compat.h"

/* Global state for GOSUBs */
int S[8][8];
int R[5];
int G = -1;
int Q = 0;
int X, Y, A, B, U, V, C;
int Z, T;
int E, H, A1, B1;
int I_var;

/* GOSUB 910: Move Evaluation */
void GOSUB_910(void) {
    if (V == 0 && S[X][Y] == -1) Q = Q + 2;
    if (abs(Y - V) == 2) Q = Q + 5;
    if (Y == 7) Q = Q - 2;
    if (U == 0 || U == 7) Q = Q + 1;
    
    for (C = -1; C <= 1; C += 2) {
        if (U + C < 0 || U + C > 7 || V + G < 0) continue;
        if (S[U + C][V + G] < 0) {
            Q = Q + 1;
            continue;
        }
        if (U - C < 0 || U - C > 7 || V - G > 7) continue;
        if (S[U + C][V + G] > 0 && (S[U - C][V - G] == 0 || (U - C == X && V - G == Y))) {
            Q = Q - 2;
        }
    }
    
    if (Q > R[0]) {
        R[0] = Q;
        R[1] = X;
        R[2] = Y;
        R[3] = U;
        R[4] = V;
    }
    Q = 0;
}

/* GOSUB 650: Try Move */
void GOSUB_650(void) {
    U = X + A;
    V = Y + B;
    if (U < 0 || U > 7 || V < 0 || V > 7) return;
    if (S[U][V] == 0) {
        GOSUB_910();
        return;
    }
    if (S[U][V] < 0) return;
    
    U = U + A;
    V = V + B;
    if (U < 0 || V < 0 || U > 7 || V > 7) return;
    if (S[U][V] == 0) {
        GOSUB_910();
    }
}

/* GOSUB 1370: Try Double Jump */
void GOSUB_1370(void) {
    U = X + A;
    V = Y + B;
    if (U < 0 || U > 7 || V < 0 || V > 7) return;
    if (S[U][V] == 0 && S[X + A / 2][Y + B / 2] > 0) {
        GOSUB_910();
    }
}

int main(void) {
    char buf[256];
    
    printf("%32sCHECKERS\n", "");
    printf("%15sCREATIVE COMPUTING  MORRISTOWN, NEW JERSEY\n", "");
    printf("\n\n\n");
    printf("THIS IS THE GAME OF CHECKERS.  THE COMPUTER IS X,\n");
    printf("AND YOU ARE O.  THE COMPUTER WILL MOVE FIRST.\n");
    printf("SQUARES ARE REFERRED TO BY A COORDINATE SYSTEM.\n");
    printf("(0,0) IS THE LOWER LEFT CORNER\n");
    printf("(0,7) IS THE UPPER LEFT CORNER\n");
    printf("(7,0) IS THE LOWER RIGHT CORNER\n");
    printf("(7,7) IS THE UPPER RIGHT CORNER\n");
    printf("THE COMPUTER WILL TYPE '+TO' WHEN YOU HAVE ANOTHER\n");
    printf("JUMP.  TYPE TWO NEGATIVE NUMBERS IF YOU CANNOT JUMP.\n");
    printf("\n\n\n");
    
    R[0] = -99;
    
    int data[] = {1,0,1,0,0,0,-1,0, 0,1,0,0,0,-1,0,-1, 15};
    int data_idx = 0;
    
    /* Initialize Board */
    for (X = 0; X <= 7; X++) {
        for (Y = 0; Y <= 7; Y++) {
            int J = data[data_idx++];
            if (J == 15) {
                data_idx = 0;
                J = data[data_idx++];
            }
            S[X][Y] = J;
        }
    }
    
    goto L_230;

L_230:
    for (X = 0; X <= 7; X++) {
        for (Y = 0; Y <= 7; Y++) {
            if (S[X][Y] > -1) continue;
            
            if (S[X][Y] == -1) {
                for (A = -1; A <= 1; A += 2) {
                    B = G;
                    GOSUB_650();
                }
            }
            if (S[X][Y] == -2) {
                for (A = -1; A <= 1; A += 2) {
                    for (B = -1; B <= 1; B += 2) {
                        GOSUB_650();
                    }
                }
            }
        }
    }
    
    if (R[0] == -99) goto L_1880;
    
    printf("\nFROM %d %d TO %d %d ", R[1], R[2], R[3], R[4]);
    R[0] = -99;
    
L_1240:
    /* Note: Bug in original BASIC code! If it moves to row 0, it becomes a king 
       but skips clearing the old piece, meaning it effectively clones itself! */
    if (R[4] == 0) {
        S[R[3]][R[4]] = -2;
        goto L_1420;
    }
    
    S[R[3]][R[4]] = S[R[1]][R[2]];
    S[R[1]][R[2]] = 0;
    
    if (abs(R[1] - R[3]) != 2) goto L_1420;
    
    S[(R[1] + R[3]) / 2][(R[2] + R[4]) / 2] = 0;
    X = R[3];
    Y = R[4];
    
    if (S[X][Y] == -1) {
        B = -2;
        for (A = -2; A <= 2; A += 4) {
            GOSUB_1370();
        }
    } else if (S[X][Y] == -2) {
        for (A = -2; A <= 2; A += 4) {
            for (B = -2; B <= 2; B += 4) {
                GOSUB_1370();
            }
        }
    }
    
    if (R[0] != -99) {
        printf("TO %d %d ", R[3], R[4]);
        R[0] = -99;
        goto L_1240;
    }
    
L_1420:
    printf("\n\n\n");
    for (Y = 7; Y >= 0; Y--) {
        for (X = 0; X <= 7; X++) {
            if (S[X][Y] == 0) printf("%-5s", ".");
            else if (S[X][Y] == 1) printf("%-5s", "O");
            else if (S[X][Y] == -1) printf("%-5s", "X");
            else if (S[X][Y] == -2) printf("%-5s", "X*");
            else if (S[X][Y] == 2) printf("%-5s", "O*");
        }
        printf(" \n\n");
    }
    printf("\n");
    
    Z = 0;
    T = 0;
    for (int l = 0; l <= 7; l++) {
        for (int m = 0; m <= 7; m++) {
            if (S[l][m] == 1 || S[l][m] == 2) Z = 1;
            if (S[l][m] == -1 || S[l][m] == -2) T = 1;
        }
    }
    
    if (Z != 1) goto L_1885;
    if (T != 1) goto L_1880;
    
    Z = 0;
    T = 0;
    
L_1590:
    printf("FROM? ");
    fflush(stdout);
    if (!fgets(buf, sizeof(buf), stdin)) return 0;
    if (sscanf(buf, "%d,%d", &E, &H) != 2) {
        if (sscanf(buf, "%d %d", &E, &H) != 2) goto L_1590;
    }
    X = E;
    Y = H;
    if (S[X][Y] <= 0) goto L_1590;
    
L_1670:
    printf("TO? ");
    fflush(stdout);
    if (!fgets(buf, sizeof(buf), stdin)) return 0;
    if (sscanf(buf, "%d,%d", &A, &B) != 2) {
        if (sscanf(buf, "%d %d", &A, &B) != 2) goto L_1670;
    }
    X = A;
    Y = B;
    if (S[X][Y] == 0 && abs(A - E) <= 2 && abs(A - E) == abs(B - H)) {
        goto L_1700;
    }
    printf("\aInvalid move.\n");
    goto L_1670;
    
L_1700:
    I_var = 46;
    
L_1750:
    S[A][B] = S[E][H];
    S[E][H] = 0;
    if (abs(E - A) != 2) goto L_1810;
    
    S[(E + A) / 2][(H + B) / 2] = 0;
    
L_1802:
    printf("+TO? ");
    fflush(stdout);
    if (!fgets(buf, sizeof(buf), stdin)) return 0;
    if (sscanf(buf, "%d,%d", &A1, &B1) != 2) {
        if (sscanf(buf, "%d %d", &A1, &B1) != 2) goto L_1802;
    }
    if (A1 < 0) goto L_1810;
    if (S[A1][B1] != 0 || abs(A1 - A) != 2 || abs(B1 - B) != 2) goto L_1802;
    
    E = A;
    H = B;
    A = A1;
    B = B1;
    I_var += 15;
    goto L_1750;
    
L_1810:
    if (B == 7) S[A][B] = 2;
    goto L_230;

L_1880:
    printf("\nYOU WIN.\n");
    return 0;

L_1885:
    printf("\nI WIN.\n");
    return 0;
}
