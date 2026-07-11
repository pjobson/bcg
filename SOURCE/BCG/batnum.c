// batnum.c
// Translation of the classic BASIC "BATNUM" to strict C17.

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "compat.h"

int N, M, A, B, S, C, P, W, Q;

void get_input_int(int *v) {
    char buf[256];
    if (fgets(buf, sizeof(buf), stdin) != NULL) {
        *v = atoi(buf);
    } else {
        *v = 0;
    }
}

void gosub_600(void) {
    Q = N;
    if (M == 2) Q = Q - 1;
    
    if (M == 1) {
        if (N <= B) {
            W = 1;
            printf("COMPUTER TAKES %d AND WINS.\n", N);
            return;
        }
    } else {
        if (N <= A) {
            W = 1;
            printf("COMPUTER TAKES %d AND LOSES.\n", N);
            return;
        }
    }
    
    P = Q - C * (Q / C);
    if (P < A) P = A;
    if (P > B) P = B;
    
    N = N - P;
    printf("COMPUTER TAKES %d AND LEAVES %d\n", P, N);
    W = 0;
}

void gosub_810(void) {
    printf("\nYOUR MOVE? ");
L820:
    get_input_int(&P);
    if (P == 0) {
        printf("I TOLD YOU NOT TO USE ZERO! COMPUTER WINS BY FORFEIT.\n");
        W = 1;
        return;
    }
    
    if (P >= A && P <= B) goto L940;
    if (P == N) goto L960;
    
L920:
    printf("ILLEGAL MOVE, REENTER IT? ");
    goto L820;

L940:
    N = N - P;
    if (N != 0) goto L1030;

L960:
    if (M == 1) {
        printf("CONGRATULATIONS, YOU WIN.\n");
        W = 1;
        return;
    } else {
        printf("TOUGH LUCK, YOU LOSE.\n");
        W = 1;
        return;
    }

L1030:
    if (N >= 0) {
        W = 0;
        return;
    } else {
        N = N + P;
        goto L920;
    }
}

int main(void) {
    int I;
    char buf[256];
    char *comma;
    
    gw_randomize();
    
    printf("                                 BATNUM\n");
    printf("               CREATIVE COMPUTING  MORRISTOWN, NEW JERSEY\n\n\n\n");
    
    printf("THIS PROGRAM IS A 'BATTLE OF NUMBERS' GAME, WHERE THE\n");
    printf("COMPUTER IS YOUR OPPONENT.\n\n");
    printf("THE GAME STARTS WITH AN ASSUMED PILE OF OBJECTS. YOU\n");
    printf("AND YOUR OPPONENT ALTERNATELY REMOVE OBJECTS FROM THE PILE.\n");
    printf("WINNING IS DEFINED IN ADVANCE AS TAKING THE LAST OBJECT OR\n");
    printf("NOT. YOU CAN ALSO SPECIFY SOME OTHER BEGINNING CONDITIONS.\n");
    printf("DON'T USE ZERO, HOWEVER, IN PLAYING THE GAME.\n");
    printf("ENTER A NEGATIVE NUMBER FOR NEW PILE SIZE TO STOP PLAYING.\n\n");

L330:
    printf("ENTER PILE SIZE? ");
    get_input_int(&N);
    if (N < 1) {
        if (N < 0) return 0; // Extension: negative actually stops playing
        goto L330;
    }

L390:
    printf("ENTER WIN OPTION - 1 TO TAKE LAST, 2 TO AVOID LAST: ");
    get_input_int(&M);
    if (M != 1 && M != 2) goto L390;

L430:
    printf("ENTER MIN AND MAX? ");
    if (fgets(buf, sizeof(buf), stdin) != NULL) {
        comma = strchr(buf, ',');
        if (comma) *comma = ' ';
        if (sscanf(buf, "%d %d", &A, &B) != 2) {
            A = 0; B = 0;
        }
    } else {
        A = 0; B = 0;
    }
    if (A > B || A < 1) goto L430;

L490:
    printf("ENTER START OPTION - 1 COMPUTER FIRST, 2 YOU FIRST? ");
    get_input_int(&S);
    printf("\n\n");
    if (S != 1 && S != 2) goto L490;

    C = A + B;
    
    if (S == 2) goto L570;

L550:
    gosub_600();
    if (W == 1) goto L220;

L570:
    gosub_810();
    if (W == 1) goto L220;
    goto L550;

L220:
    for (I = 1; I <= 10; I++) printf("\n");
    goto L330;

    return 0;
}
