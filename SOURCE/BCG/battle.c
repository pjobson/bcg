// battle.c
// Translation of the classic BASIC "BATTLE" to strict C17.

#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "compat.h"

int F[7][7], H_arr[7][7], A[5], B[5], C_arr[7], L[4];

void get_input_coords(int *x, int *y) {
    char buf[256];
    if (fgets(buf, sizeof(buf), stdin) != NULL) {
        if (sscanf(buf, "%d,%d", x, y) != 2) {
            if (sscanf(buf, "%d %d", x, y) != 2) {
                *x = 0; *y = 0;
            }
        }
    } else {
        *x = 0; *y = 0;
    }
}

int main(void) {
    int X, Y, I, J, N, K, D, M, Z, Z1, Z2, R, S_val, H_val;
    int a_val, b_val;

    int c_idx;

    gw_randomize();

    printf("                                 BATTLE\n");
    printf("               CREATIVE COMPUTING  MORRISTOWN, NEW JERSEY\n\n");

L50:
    for (X = 1; X <= 6; X++) {
        for (Y = 1; Y <= 6; Y++) {
            F[X][Y] = 0;
        }
    }

    for (I = 1; I <= 3; I++) {
        N = 4 - I;
        for (J = 1; J <= 2; J++) {
L90:
            Z = 0; Z1 = 0; Z2 = 0;
            a_val = (int)(6.0f * gw_rnd()) + 1;
            b_val = (int)(6.0f * gw_rnd()) + 1;
            D = (int)(4.0f * gw_rnd()) + 1;
            if (F[a_val][b_val] > 0) goto L90;
            M = 0;
            if (D == 1) goto L150;
            if (D == 2) goto L340;
            if (D == 3) goto L550;
            if (D == 4) goto L740;

L150:
            B[1] = b_val;
            B[2] = 7; B[3] = 7;
            for (K = 1; K <= N; K++) {
                if (M > 1) goto L240;
                if (B[K] == 6) goto L230;
                if (F[a_val][B[K] + 1] > 0) goto L230;
                B[K + 1] = B[K] + 1;
                goto L280;
L230:
                M = 2;
L240:
                if (B[1] < B[2] && B[1] < B[3]) Z = B[1];
                if (B[2] < B[1] && B[2] < B[3]) Z = B[2];
                if (B[3] < B[1] && B[3] < B[2]) Z = B[3];
                if (Z == 1) goto L90;
                if (F[a_val][Z - 1] > 0) goto L90;
                B[K + 1] = Z - 1;
L280:;
            }
            F[a_val][b_val] = 9 - 2 * I - J;
            for (K = 1; K <= N; K++) {
                F[a_val][B[K + 1]] = F[a_val][b_val];
            }
            goto L990;

L340:
            A[1] = a_val;
            B[1] = b_val;
            A[2] = 0; A[3] = 0; B[2] = 0; B[3] = 0;
            for (K = 1; K <= N; K++) {
                if (M > 1) goto L460;
                if (A[K] == 1 || B[K] == 1) goto L450;
                if (F[A[K] - 1][B[K] - 1] > 0) goto L450;
                if (F[A[K] - 1][B[K]] > 0 && F[A[K] - 1][B[K]] == F[A[K]][B[K] - 1]) goto L450;
                A[K + 1] = A[K] - 1;
                B[K + 1] = B[K] - 1;
                goto L530;
L450:
                M = 2;
L460:
                if (A[1] > A[2] && A[1] > A[3]) Z1 = A[1];
                if (A[2] > A[1] && A[2] > A[3]) Z1 = A[2];
                if (A[3] > A[1] && A[3] > A[2]) Z1 = A[3];
                
                if (B[1] > B[2] && B[1] > B[3]) Z2 = B[1];
                if (B[2] > B[1] && B[2] > B[3]) Z2 = B[2];
                if (B[3] > B[1] && B[3] > B[2]) Z2 = B[3];
                
                if (Z1 == 6 || Z2 == 6) goto L90;
                if (F[Z1 + 1][Z2 + 1] > 0) goto L90;
                if (F[Z1][Z2 + 1] > 0 && F[Z1][Z2 + 1] == F[Z1 + 1][Z2]) goto L90;
                A[K + 1] = Z1 + 1;
                B[K + 1] = Z2 + 1;
L530:;
            }
            goto L950;

L550:
            A[1] = a_val;
            A[2] = 7; A[3] = 7;
            for (K = 1; K <= N; K++) {
                if (M > 1) goto L640;
                if (A[K] == 6) goto L630;
                if (F[A[K] + 1][b_val] > 0) goto L630;
                A[K + 1] = A[K] + 1;
                goto L680;
L630:
                M = 2;
L640:
                if (A[1] < A[2] && A[1] < A[3]) Z = A[1];
                if (A[2] < A[1] && A[2] < A[3]) Z = A[2];
                if (A[3] < A[1] && A[3] < A[2]) Z = A[3];
                if (Z == 1) goto L90;
                if (F[Z - 1][b_val] > 0) goto L90;
                A[K + 1] = Z - 1;
L680:;
            }
            F[a_val][b_val] = 9 - 2 * I - J;
            for (K = 1; K <= N; K++) {
                F[A[K + 1]][b_val] = F[a_val][b_val];
            }
            goto L990;

L740:
            A[1] = a_val;
            B[1] = b_val;
            A[2] = 7; A[3] = 7;
            B[2] = 0; B[3] = 0;
            for (K = 1; K <= N; K++) {
                if (M > 1) goto L870;
                if (A[K] == 6 || B[K] == 1) goto L860;
                if (F[A[K] + 1][B[K] - 1] > 0) goto L860;
                if (F[A[K] + 1][B[K]] > 0 && F[A[K] + 1][B[K]] == F[A[K]][B[K] - 1]) goto L860;
                A[K + 1] = A[K] + 1;
                B[K + 1] = B[K] - 1;
                goto L940;
L860:
                M = 2;
L870:
                if (A[1] < A[2] && A[1] < A[3]) Z1 = A[1];
                if (A[2] < A[1] && A[2] < A[3]) Z1 = A[2];
                if (A[3] < A[1] && A[3] < A[2]) Z1 = A[3];
                
                if (B[1] > B[2] && B[1] > B[3]) Z2 = B[1];
                if (B[2] > B[1] && B[2] > B[3]) Z2 = B[2];
                if (B[3] > B[1] && B[3] > B[2]) Z2 = B[3];
                
                if (Z1 == 1 || Z2 == 6) goto L90;
                if (F[Z1 - 1][Z2 + 1] > 0) goto L90;
                if (F[Z1][Z2 + 1] > 0 && F[Z1][Z2 + 1] == F[Z1 - 1][Z2]) goto L90;
                A[K + 1] = Z1 - 1;
                B[K + 1] = Z2 + 1;
L940:;
            }

L950:
            F[a_val][b_val] = 9 - 2 * I - J;
            for (K = 1; K <= N; K++) {
                F[A[K + 1]][B[K + 1]] = F[a_val][b_val];
            }

L990:;
        }
    }

    printf("\nTHE FOLLOWING CODE OF THE BAD GUYS' FLEET DISPOSITION\n");
    printf("HAS BEEN CAPTURED BUT NOT DECODED:\n\n");

    for (I = 1; I <= 6; I++) {
        for (J = 1; J <= 6; J++) {
            H_arr[I][J] = F[J][I];
        }
    }

    for (I = 1; I <= 6; I++) {
        for (J = 1; J <= 6; J++) {
            printf("%d ", H_arr[I][J]);
        }
        printf("\n");
    }

    printf("\nDE-CODE IT AND USE IT IF YOU CAN\n");
    printf("BUT KEEP THE DE-CODING METHOD A SECRET.\n\n");

    for (I = 1; I <= 6; I++) {
        for (J = 1; J <= 6; J++) {
            H_arr[I][J] = 0;
        }
    }

    for (I = 1; I <= 3; I++) {
        L[I] = 0;
    }

    C_arr[1] = 2; C_arr[2] = 2;
    C_arr[3] = 1; C_arr[4] = 1;
    C_arr[5] = 0; C_arr[6] = 0;
    
    S_val = 0; H_val = 0;

    printf("START GAME\n");

L1180:
    printf("? ");
    get_input_coords(&X, &Y);
    if (X < 1 || X > 6) goto L1210;
    if (Y < 1 || Y > 6) goto L1210;
    goto L1230;

L1210:
    printf("INVALID INPUT.  TRY AGAIN.\n");
    goto L1180;

L1230:
    R = 7 - Y;
    c_idx = X;
    
    if (F[R][c_idx] > 0) goto L1290;
    S_val = S_val + 1;
    printf("SPLASH!  TRY AGAIN.\n");
    goto L1180;

L1290:
    if (C_arr[F[R][c_idx]] >= 4) goto L1340;
    printf("THERE USED TO BE A SHIP AT THAT POINT, BUT YOU SUNK IT.\n");
    printf("SPLASH!  TRY AGAIN.\n");
    S_val = S_val + 1;
    goto L1180;

L1340:
    if (H_arr[R][c_idx] > 0) goto L1420;
    H_val = H_val + 1;
    H_arr[R][c_idx] = F[R][c_idx];
    printf("A DIRECT HIT ON SHIP NUMBER %d\n", F[R][c_idx]);
    C_arr[F[R][c_idx]] = C_arr[F[R][c_idx]] + 1;
    
    if (C_arr[F[R][c_idx]] >= 4) goto L1470;
    printf("TRY AGAIN.\n");
    goto L1180;

L1420:
    printf("YOU ALREADY PUT A HOLE IN SHIP NUMBER %d AT THAT POINT.\n", F[R][c_idx]);
    printf("SPLASH!  TRY AGAIN.\n");
    S_val = S_val + 1;
    goto L1180;

L1470:
    L[((int)(F[R][c_idx] - 1) / 2) + 1] = L[((int)(F[R][c_idx] - 1) / 2) + 1] + 1;
    printf("AND YOU SUNK IT.  HURRAH FOR THE GOOD GUYS.\n");
    printf("SO FAR, THE BAD GUYS HAVE LOST\n");
    printf("%d DESTROYER(S), %d CRUISER(S), AND ", L[1], L[2]);
    printf("%d AIRCRAFT CARRIER(S).\n", L[3]);
    printf("YOUR CURRENT SPLASH/HIT RATIO IS %f\n", (float)S_val / (float)H_val);
    
    if ((L[1] + L[2] + L[3]) < 6) goto L1180;

    printf("\nYOU HAVE TOTALLY WIPED OUT THE BAD GUYS' FLEET\n");
    printf("WITH A FINAL SPLASH/HIT RATIO OF %f\n", (float)S_val / (float)H_val);
    
    if (((float)S_val / (float)H_val) > 0.0f) goto L1590;
    printf("CONGRATULATIONS -- A DIRECT HIT EVERY TIME.\n");

L1590:
    printf("\n****************************\n\n");
    goto L50;

    return 0;
}
