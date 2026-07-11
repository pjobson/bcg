#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include "compat.h"

int A[26][72];

void trim_newline(char *str) {
    size_t len = strlen(str);
    if (len > 0 && str[len - 1] == '\n') str[len - 1] = '\0';
    if (len > 1 && str[len - 2] == '\r') str[len - 2] = '\0';
}

int main(void) {
    char input_buf[256];
    char B_str[26][256];

    printf("%*sLIFE\n", 33, "");
    printf("%*sCREATIVE COMPUTING  MORRISTOWN, NEW JERSEY\n\n\n\n", 14, "");

    printf("ENTER YOUR PATTERN:\n");

    int X1 = 1, Y1 = 1, X2 = 24, Y2 = 70;
    memset(A, 0, sizeof(A));

    int C = 1;
    while (C <= 24) {
        if (!fgets(input_buf, sizeof(input_buf), stdin)) break;
        trim_newline(input_buf);

        if (strcmp(input_buf, "DONE") == 0) {
            strcpy(B_str[C], "");
            break;
        }

        if (input_buf[0] == '.') {
            input_buf[0] = ' '; // replace . with space
        }
        
        strcpy(B_str[C], input_buf);
        C++;
    }

    C = C - 1;
    int L = 0;
    for (int X = 1; X <= C; X++) {
        int len = (int)strlen(B_str[X]);
        if (len > L) L = len;
    }

    X1 = 11 - C / 2;
    Y1 = 33 - L / 2;
    int P = 0;

    for (int X = 1; X <= C; X++) {
        int len = (int)strlen(B_str[X]);
        for (int Y = 1; Y <= len; Y++) {
            if (B_str[X][Y - 1] != ' ') {
                if (X1 + X >= 1 && X1 + X <= 24 && Y1 + Y >= 1 && Y1 + Y <= 70) {
                    A[X1 + X][Y1 + Y] = 1;
                    P++;
                }
            }
        }
    }

    int G = 0;
    int I9 = 0;

    while (true) {
        printf("\n\n\n");
        printf("GENERATION: %d  POPULATION: %d", G, P);
        if (I9) printf("  INVALID!");
        
        int X3 = 24, Y3 = 70, X4 = 1, Y4 = 1;
        P = 0;
        G++;

        for (int X = 1; X < X1; X++) printf("\n");

        for (int X = X1; X <= X2; X++) {
            printf("\n");
            int printed_col = 1;
            for (int Y = Y1; Y <= Y2; Y++) {
                if (A[X][Y] == 2) {
                    A[X][Y] = 0;
                    continue;
                }
                if (A[X][Y] == 3) {
                    A[X][Y] = 1;
                } else if (A[X][Y] != 1) {
                    continue;
                }
                
                while (printed_col < Y) {
                    printf(" ");
                    printed_col++;
                }
                printf("*");
                printed_col++;

                if (X < X3) X3 = X;
                if (X > X4) X4 = X;
                if (Y < Y3) Y3 = Y;
                if (Y > Y4) Y4 = Y;
            }
        }

        for (int X = X2 + 1; X <= 24; X++) printf("\n");

        X1 = X3; X2 = X4; Y1 = Y3; Y2 = Y4;
        I9 = 0;
        if (X1 < 3) { X1 = 3; I9 = -1; }
        if (X2 > 22) { X2 = 22; I9 = -1; }
        if (Y1 < 3) { Y1 = 3; I9 = -1; }
        if (Y2 > 68) { Y2 = 68; I9 = -1; }
        P = 0;

        for (int X = X1 - 1; X <= X2 + 1; X++) {
            for (int Y = Y1 - 1; Y <= Y2 + 1; Y++) {
                int C_neighbors = 0;
                for (int I = X - 1; I <= X + 1; I++) {
                    for (int J = Y - 1; J <= Y + 1; J++) {
                        if (A[I][J] == 1 || A[I][J] == 2) C_neighbors++;
                    }
                }
                
                if (A[X][Y] != 0) {
                    if (C_neighbors < 3 || C_neighbors > 4) {
                        A[X][Y] = 2; // will die
                    } else {
                        P++;
                    }
                } else {
                    if (C_neighbors == 3) {
                        A[X][Y] = 3; // will live
                        P++;
                    }
                }
            }
        }

        X1 = X1 - 1; Y1 = Y1 - 1; X2 = X2 + 1; Y2 = Y2 + 1;
    }

    return 0;
}
