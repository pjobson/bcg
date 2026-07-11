#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>
#include "compat.h"

/*
 * C17 translation of nim.bas
 * 
 * Classic game of NIM. The computer plays optimally using Nim-Sum
 * (XOR addition) algorithm.
 */

int main(void) {
    int A[101], B[101][11], D[3];
    int W, N, I, J, C, H, G;
    int X, Y, Z;
    int E_int, F_int, l;
    char Z_str[256], Q9_str[256];
    
    gw_randomize();

    printf("                                 NIM\n");
    printf("               CREATIVE COMPUTING  MORRISTOWN, NEW JERSEY\n\n\n\n");
    
    printf("THIS IS THE GAME OF NIM.\n");
label_240:
    printf("DO YOU WANT INSTRUCTIONS? ");
    if (fgets(Z_str, sizeof(Z_str), stdin) == NULL) return 0;
    
    // Trim newline and uppercase
    l = (int)strlen(Z_str);
    if (l > 0 && Z_str[l - 1] == '\n') Z_str[l - 1] = '\0';
    for (I = 0; Z_str[I] != '\0'; I++) Z_str[I] = (char)toupper((unsigned char)Z_str[I]);
    
    if (strcmp(Z_str, "NO") == 0) goto label_440;
    if (strcmp(Z_str, "YES") == 0) goto label_310;
    
    printf("PLEASE ANSWER YES OR NO\n");
    goto label_240;

label_310:
    printf("THE GAME IS PLAYED WITH A NUMBER OF PILES OF OBJECTS.\n");
    printf("ANY NUMBER OF OBJECTS ARE REMOVED FROM ONE PILE BY YOU AND\n");
    printf("THE MACHINE ALTERNATELY.  ON YOUR TURN, YOU MAY TAKE\n");
    printf("ALL THE OBJECTS THAT REMAIN IN ANY PILE, BUT YOU MUST\n");
    printf("TAKE AT LEAST ONE OBJECT, AND YOU MAY TAKE OBJECTS FROM\n");
    printf("ONLY ONE PILE ON A SINGLE TURN.  YOU MUST SPECIFY WHETHER\n");
    printf("WINNING IS DEFINED AS TAKING OR NOT TAKING THE LAST OBJECT,\n");
    printf("THE NUMBER OF PILES IN THE GAME, AND HOW MANY OBJECTS ARE\n");
    printf("ORIGINALLY IN EACH PILE.  EACH PILE MAY CONTAIN A\n");
    printf("DIFFERENT NUMBER OF OBJECTS.\n");
    printf("THE MACHINE WILL SHOW ITS MOVE BY LISTING EACH PILE AND THE\n");
    printf("NUMBER OF OBJECTS REMAINING IN THE PILES AFTER  EACH OF ITS\n");
    printf("MOVES.\n");

label_440:
    printf("\n");
label_450:
    printf("ENTER WIN OPTION - 1 TO TAKE LAST, 2 TO AVOID LAST? ");
    if (scanf("%d", &W) != 1) return 0;
    
    if (W == 1) goto label_490;
    if (W != 2) goto label_450;
    
label_490:
    printf("ENTER NUMBER OF PILES? ");
    if (scanf("%d", &N) != 1) return 0;
    
    if (N > 100 || N < 1) goto label_490;
    
    printf("ENTER PILE SIZES\n");
    for (I = 1; I <= N; I++) {
label_560:
        printf("%d? ", I);
        if (scanf("%d", &A[I]) != 1) return 0;
        if (A[I] > 2000 || A[I] < 1) goto label_560;
    }
    
    // Flush newline character left by scanf
    while ((C = getchar()) != '\n' && C != EOF) {}

label_630:
    printf("DO YOU WANT TO MOVE FIRST? ");
    if (fgets(Q9_str, sizeof(Q9_str), stdin) == NULL) return 0;
    
    l = (int)strlen(Q9_str);
    if (l > 0 && Q9_str[l - 1] == '\n') Q9_str[l - 1] = '\0';
    for (I = 0; Q9_str[I] != '\0'; I++) Q9_str[I] = (char)toupper((unsigned char)Q9_str[I]);
    
    if (strcmp(Q9_str, "YES") == 0) goto label_1450;
    if (strcmp(Q9_str, "NO") == 0) goto label_700;
    
    printf("PLEASE ANSWER YES OR NO.\n");
    goto label_630;

label_700:
    if (W == 1) goto label_940;
    C = 0;
    for (I = 1; I <= N; I++) {
        if (A[I] == 0) continue;
        C = C + 1;
        if (C == 3) goto label_840;
        D[C] = I;
    }
    if (C == 2) goto label_920;
    if (A[D[1]] > 1) goto label_820;
    
label_800:
    printf("MACHINE LOSES\n");
    goto label_1640;

label_820:
    printf("MACHINE WINS\n");
    goto label_1640;

label_840:
    C = 0;
    for (I = 1; I <= N; I++) {
        if (A[I] > 1) goto label_940;
        if (A[I] == 0) continue;
        C = C + 1;
    }
    if (C % 2 != 0) goto label_800;
    goto label_940;

label_920:
    if (A[D[1]] == 1) goto label_820;
    if (A[D[2]] == 1) goto label_820;

label_940:
    // Extract binary representation
    for (I = 1; I <= N; I++) {
        E_int = A[I];
        for (J = 0; J <= 10; J++) {
            B[I][J] = E_int % 2;
            E_int = E_int / 2;
        }
    }
    // Nim sum check
    for (J = 10; J >= 0; J--) {
        C = 0;
        H = 0;
        for (I = 1; I <= N; I++) {
            if (B[I][J] == 0) continue;
            C = C + 1;
            if (A[I] <= H) continue;
            H = A[I];
            G = I;
        }
        if (C % 2 != 0) goto label_1190;
    }
    
label_1140:
    E_int = (int)(N * gw_rnd()) + 1;
    if (E_int > N) E_int = N; // safety clamp
    if (A[E_int] == 0) goto label_1140;
    F_int = (int)(A[E_int] * gw_rnd()) + 1;
    A[E_int] = A[E_int] - F_int;
    goto label_1380;

label_1190:
    A[G] = 0;
    for (J = 0; J <= 10; J++) {
        B[G][J] = 0;
        C = 0;
        for (I = 1; I <= N; I++) {
            if (B[I][J] == 0) continue;
            C = C + 1;
        }
        A[G] = A[G] + (C % 2) * (1 << J); // integer powers of 2
    }
    
    if (W == 1) goto label_1380;
    C = 0;
    for (I = 1; I <= N; I++) {
        if (A[I] > 1) goto label_1380;
        if (A[I] == 0) continue;
        C = C + 1;
    }
    if (C % 2 != 0) goto label_1380;
    A[G] = 1 - A[G];

label_1380:
    printf("PILE  SIZE\n");
    for (I = 1; I <= N; I++) {
        printf("%d %d\n", I, A[I]);
    }
    
    if (W == 2) goto label_1450;
    
    // Inline logic for GOSUB 1570 (Check if all zero)
    Z = 1;
    for (I = 1; I <= N; I++) {
        if (A[I] != 0) {
            Z = 0;
            break;
        }
    }
    
    if (Z == 1) goto label_820;

label_1450:
    printf("YOUR MOVE - PILE, NUMBER TO BE REMOVED? ");
    {
        char inbuf[64];
        if (!fgets(inbuf, sizeof(inbuf), stdin)) return 0;
        if (sscanf(inbuf, "%d,%d", &X, &Y) != 2) {
            if (sscanf(inbuf, "%d %d", &X, &Y) != 2) {
                goto label_1450;
            }
        }
    }
    
    if (X > N || X < 1) goto label_1450;
    if (Y > A[X] || Y < 1) goto label_1450;
    
    A[X] = A[X] - Y;
    
    // Inline logic for GOSUB 1570
    Z = 1;
    for (I = 1; I <= N; I++) {
        if (A[I] != 0) {
            Z = 0;
            break;
        }
    }
    
    if (Z == 1) goto label_800;
    goto label_700;

label_1640:
    printf("DO YOU WANT TO PLAY ANOTHER GAME? ");
    if (fgets(Q9_str, sizeof(Q9_str), stdin) == NULL) return 0;
    
    l = (int)strlen(Q9_str);
    if (l > 0 && Q9_str[l - 1] == '\n') Q9_str[l - 1] = '\0';
    for (I = 0; Q9_str[I] != '\0'; I++) Q9_str[I] = (char)toupper((unsigned char)Q9_str[I]);
    
    if (strcmp(Q9_str, "YES") == 0) goto label_440;
    if (strcmp(Q9_str, "NO") == 0) return 0;
    
    printf("PLEASE.  YES OR NO.\n");
    goto label_1640;
}
