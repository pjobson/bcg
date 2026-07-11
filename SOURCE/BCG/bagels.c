// bagels.c
// Translation of the classic BASIC "BAGELS" to strict C17.

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "compat.h"

int A[4];
int B[4];

void get_input_string(char *buf, int size) {
    if (fgets(buf, size, stdin) != NULL) {
        size_t len = strlen(buf);
        while (len > 0 && (buf[len - 1] == '\n' || buf[len - 1] == '\r')) {
            buf[len - 1] = '\0';
            len--;
        }
    } else {
        buf[0] = '\0';
    }
}

int main(void) {
    int Y, T, I, J;
    int C, D;
    char A_str[256];
    
    gw_randomize();
    
    printf("                                 BAGELS\n");
    printf("               CREATIVE COMPUTING  MORRISTOWN, NEW JERSEY\n\n\n");
    
    Y = 0;
    T = 255;
    
    printf("\n\n\n");
    printf("WOULD YOU LIKE THE RULES (YES OR NO)? ");
    get_input_string(A_str, sizeof(A_str));
    if (strlen(A_str) > 0 && toupper((unsigned char)A_str[0]) == 'N') {
        goto L150;
    }
    
    printf("\nI AM THINKING OF A THREE-DIGIT NUMBER.  TRY TO GUESS\n");
    printf("MY NUMBER AND I WILL GIVE YOU CLUES AS FOLLOWS:\n");
    printf("   PICO   - ONE DIGIT CORRECT BUT IN THE WRONG POSITION\n");
    printf("   FERMI  - ONE DIGIT CORRECT AND IN THE RIGHT POSITION\n");
    printf("   BAGELS - NO DIGITS CORRECT\n");

L150:
    for (I = 1; I <= 3; I++) {
L160:
        A[I] = (int)(10.0f * gw_rnd());
        if (I - 1 == 0) continue;
        for (J = 1; J <= I - 1; J++) {
            if (A[I] == A[J]) goto L160;
        }
    }
    
    printf("\nO.K.  I HAVE A NUMBER IN MIND.\n");
    
    for (I = 1; I <= 20; I++) {
L230:
        printf("GUESS # %d ? ", I);
        get_input_string(A_str, sizeof(A_str));
        
        if (strlen(A_str) != 3) {
            printf("TRY GUESSING A THREE-DIGIT NUMBER.\n");
            goto L230;
        }
        
        for (J = 1; J <= 3; J++) {
            int a1 = A_str[J - 1];
            if (a1 < 48 || a1 > 57) {
                printf("WHAT?\n");
                goto L230;
            }
            B[J] = a1 - 48;
        }
        
        if (B[1] == B[2] || B[2] == B[3] || B[3] == B[1]) {
            printf("OH, I FORGOT TO TELL YOU THAT THE NUMBER I HAVE IN MIND\n");
            printf("HAS NO TWO DIGITS THE SAME.\n");
            goto L230;
        }
        
        C = 0;
        D = 0;
        
        for (J = 1; J <= 2; J++) {
            if (A[J] == B[J + 1]) C++;
            if (A[J + 1] == B[J]) C++;
        }
        if (A[1] == B[3]) C++;
        if (A[3] == B[1]) C++;
        
        for (J = 1; J <= 3; J++) {
            if (A[J] == B[J]) D++;
        }
        
        if (D == 3) {
            printf("YOU GOT IT!!!\n\n");
            Y = Y + 1;
            goto L700;
        }
        
        if (C > 0) {
            for (J = 1; J <= C; J++) printf("PICO ");
        }
        if (D > 0) {
            for (J = 1; J <= D; J++) printf("FERMI ");
        }
        if (C == 0 && D == 0) {
            printf("BAGELS");
        }
        printf("\n");
    }
    
    printf("OH WELL.\n");
    printf("THAT'S TWNETY GUESSES.  MY NUMBER WAS %d\n", 100 * A[1] + 10 * A[2] + A[3]);

L700:
    printf("PLAY AGAIN (YES OR NO)? ");
    get_input_string(A_str, sizeof(A_str));
    if (strlen(A_str) > 0 && toupper((unsigned char)A_str[0]) == 'Y') {
        goto L150;
    }
    
    if (Y > 0) {
        printf("\nA %d POINT BAGELS BUFF!!\n", Y);
    }
    printf("HOPE YOU HAD FUN.  BYE.\n");
    
    return 0;
}
