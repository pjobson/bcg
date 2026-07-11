#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include "compat.h"

void print_tab(int *current_col, int target_col) {
    /* GW-BASIC's TAB(X) moves the cursor to column X (0-indexed internally, though documented as 1-indexed in some variants) 
       If we are already past target_col, it usually does nothing or prints a newline. We'll just pad spaces. */
    while (*current_col < target_col) {
        printf(" ");
        (*current_col)++;
    }
}

int main(void) {
    gw_randomize();

    float R_in = 0.0f;
    int R = 0;
    int Q = 0;
    char A_str[] = "CC";
    int L, X, Y, Z, N, M, A, C_var;
    int current_col;

    printf("%33sDIAMOND\n", "");
    printf("%15sCREATIVE COMPUTING  MORRISTOWN, NEW JERSEY\n", "");
    printf("\n\n\n");

    printf("FOR A PRETTY DIAMOND PATTERN,\n");
    printf("TYPE IN AN ODD NUMBER BETWEEN 5 AND 21? ");
    scanf("%f", &R_in);
    printf("\n");

    R = (int)R_in;
    Q = 60 / R;

    for (L = 1; L <= Q; L++) {
        X = 1;
        Y = R;
        Z = 2;

line_20:
        for (N = X; (Z > 0) ? (N <= Y) : (N >= Y); N += Z) {
            current_col = 0; /* reset column at start of line */
            
            print_tab(&current_col, (R - N) / 2);

            for (M = 1; M <= Q; M++) {
                C_var = 1;
                for (A = 1; A <= N; A++) {
                    if (C_var > (int)strlen(A_str)) {
                        printf("!");
                        current_col++;
                    } else {
                        printf("%c", A_str[C_var - 1]);
                        current_col++;
                        C_var++;
                    }
                }

                if (M == Q) {
                    break;
                }

                print_tab(&current_col, R * M + (R - N) / 2);
            }
            
            printf("\n");
        }

        if (X == 1) {
            X = R - 2;
            Y = 1;
            Z = -2;
            goto line_20;
        }
    }

    return 0;
}
