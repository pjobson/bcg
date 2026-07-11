#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include "compat.h"

int N[7][7];
int K_rules[19];
int A_offset[17];
int X_arr[3], Y_arr[3];
int M2 = 0, M3 = 0;

void get_input(const char* prompt, char* buffer, size_t size) {
    printf("%s", prompt);
    if (!fgets(buffer, (int)size, stdin)) {
        buffer[0] = '\0';
    }
    size_t len = strlen(buffer);
    if (len > 0 && buffer[len - 1] == '\n') buffer[len - 1] = '\0';
    if (len > 1 && buffer[len - 2] == '\r') buffer[len - 2] = '\0';
}

void print_board_and_apply_rules(void) {
    M2 = 0;
    M3 = 0;
    for (int J = 0; J <= 6; J++) {
        printf("\n");
        for (int K = 0; K <= 6; K++) {
            if (J != 0 && J != 6 && K != 0 && K != 6) {
                // Apply rules
                if (N[J][K] < 3) {
                    N[J][K] = 0;
                    printf("   ");
                } else {
                    bool matched = false;
                    for (int O1 = 1; O1 <= 18; O1++) {
                        if (N[J][K] == K_rules[O1]) {
                            if (O1 <= 9) {
                                N[J][K] = 100;
                                M2++;
                                printf(" * ");
                            } else {
                                N[J][K] = 1000;
                                M3++;
                                printf(" # ");
                            }
                            matched = true;
                            break;
                        }
                    }
                    if (!matched) {
                        N[J][K] = 0;
                        printf("   ");
                    }
                }
            } else {
                // Print borders
                if (J == 0) {
                    if (K == 6) printf("0");
                    else printf("%d", K);
                } else if (J == 6) {
                    if (K == 0) printf("0");
                    else if (K == 6) printf("0");
                    else printf("%d", K);
                } else {
                    if (K == 0) printf("%d", J);
                    else if (K == 6) printf("%d", J);
                }
            }
        }
    }
    printf("\n");
}

void add_neighbors(void) {
    for (int J = 1; J <= 5; J++) {
        for (int K = 1; K <= 5; K++) {
            if (N[J][K] > 99) {
                int B = 1;
                if (N[J][K] > 999) B = 10;
                for (int O1 = 1; O1 <= 15; O1 += 2) {
                    int nJ = J + A_offset[O1];
                    int nK = K + A_offset[O1 + 1];
                    if (nJ >= 1 && nJ <= 5 && nK >= 1 && nK <= 5) {
                        N[nJ][nK] += B;
                    }
                }
            }
        }
    }
}

bool get_coords(int B) {
    char input_buf[256];
ask_input:
    printf("X,Y\nXXXXXX\r$$$$$$\r&&&&&&\r");
    get_input("", input_buf, sizeof(input_buf));
    
    for (int i = 0; input_buf[i]; i++) {
        if (input_buf[i] == ',') input_buf[i] = ' ';
    }
    
    if (sscanf(input_buf, "%d %d", &Y_arr[B], &X_arr[B]) != 2) {
        printf("ILLEGAL COORDS. RETYPE\n");
        goto ask_input;
    }
    
    if (X_arr[B] <= 0 || X_arr[B] > 5 || Y_arr[B] <= 0 || Y_arr[B] > 5) {
        printf("ILLEGAL COORDS. RETYPE\n");
        goto ask_input;
    }
    if (N[X_arr[B]][Y_arr[B]] != 0) {
        printf("ILLEGAL COORDS. RETYPE\n");
        goto ask_input;
    }
    
    if (B == 2) {
        if (X_arr[1] == X_arr[2] && Y_arr[1] == Y_arr[2]) {
            printf("SAME COORD.  SET TO 0\n");
            return false;
        }
    }
    return true;
}

int main(void) {
    // Initialize rules and offsets
    int temp_K[] = {0, 3, 102, 103, 120, 130, 121, 112, 111, 12, 21, 30, 1020, 1030, 1011, 1021, 1003, 1002, 1012};
    for (int i = 1; i <= 18; i++) K_rules[i] = temp_K[i];
    
    int temp_A[] = {0, -1, 0, 1, 0, 0, -1, 0, 1, -1, -1, 1, -1, -1, 1, 1, 1};
    for (int i = 1; i <= 16; i++) A_offset[i] = temp_A[i];

    printf("%*sLIFE2\n", 32, "");
    printf("%*sCREATIVE COMPUTING  MORRISTOWN, NEW JERSEY\n\n\n\n", 14, "");
    printf("          U.B. LIFE GAME\n");

    memset(N, 0, sizeof(N));

    for (int B = 1; B <= 2; B++) {
        int P1 = (B == 1) ? 3 : 30;
        printf("\nPLAYER %d - 3 LIVE PIECES.\n", B);
        for (int K1 = 1; K1 <= 3; K1++) {
            while (!get_coords(B)) {
                // If same coord during initial placement, should not happen as we place sequentially
            }
            N[X_arr[B]][Y_arr[B]] = P1;
        }
    }

game_loop:
    print_board_and_apply_rules();

    if (M2 == 0 && M3 == 0) {
        printf("\nA DRAW\n");
        goto game_end;
    } else if (M3 == 0) {
        printf("\nPLAYER 1 IS THE WINNER\n");
        goto game_end;
    } else if (M2 == 0) {
        printf("\nPLAYER 2 IS THE WINNER\n");
        goto game_end;
    }

    add_neighbors();

    while (true) {
        printf("\n\nPLAYER 1\n");
        get_coords(1);
        printf("\n\nPLAYER 2\n");
        if (!get_coords(2)) {
            // Collision
            continue;
        }
        break;
    }

    // Set pieces to 3 and 30 so they survive the next rule evaluation
    N[X_arr[1]][Y_arr[1]] = 3;
    N[X_arr[2]][Y_arr[2]] = 30;

    goto game_loop;

game_end:
    return 0;
}
