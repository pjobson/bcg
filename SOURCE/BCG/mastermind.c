#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "compat.h"

/*
 * C17 translation of mastermind.bas
 * 
 * Mastermind II
 * Human vs Computer play. Features a custom solver algorithm where the
 * computer finds combinations consistent with your feedback.
 */

int C9, P9, R9;
int P;
int H_score = 0, C_score = 0;

int *Q;
int S_hist[11][2]; // 1-based, up to 10 moves
char S_str[11][16];
char *A_str;
char *G_str;
int *I_arr;
char *H_str;

char L_str[] = "BWRGOYPT";
const char *colors[] = {"BLACK","WHITE","RED","GREEN","ORANGE","YELLOW","PURPLE","TAN"};

int B, W;

// Subroutine 3000: Initialize Q(1-P9) to zeros
void sub_3000(void) {
    int s;
    for (s = 1; s <= P9; s++) {
        Q[s] = 0;
    }
}

// Subroutine 3500: Increment Q(1-P9) (Base-C9 counter)
void sub_3500(void) {
    int s, q;
    if (Q[1] == 0) {
        for (s = 1; s <= P9; s++) Q[s] = 1;
        return;
    }
    q = 1;
label_3540:
    Q[q]++;
    if (Q[q] <= C9) return;
    Q[q] = 1;
    q++;
    goto label_3540;
}

// Subroutine 4000: Convert Q(1-P9) to A$(1-P9)
void sub_4000(void) {
    int s;
    for (s = 1; s <= P9; s++) {
        A_str[s] = L_str[Q[s] - 1];
    }
}

// Subroutine 6000: Convert Q(1-P9) to H$(1-P9)
void sub_6000(void) {
    int s;
    for (s = 1; s <= P9; s++) {
        H_str[s] = L_str[Q[s] - 1];
    }
}

// Subroutine 6500: Copy H$ into G$
void sub_6500(void) {
    int s;
    for (s = 1; s <= P9; s++) {
        G_str[s] = H_str[s];
    }
}

// Subroutine 4500: Get number of Blacks (B) and Whites (W)
void sub_4500(void) {
    int s, t, f;
    B = 0; 
    W = 0; 
    f = 0;
    for (s = 1; s <= P9; s++) {
        if (G_str[s] == A_str[s]) {
            B++;
            G_str[s] = (char)f;
            A_str[s] = (char)(f + 1);
            f += 2;
        } else {
            for (t = 1; t <= P9; t++) {
                if (G_str[s] == A_str[t]) {
                    if (G_str[t] != A_str[t]) {
                        W++;
                        A_str[t] = (char)f;
                        G_str[s] = (char)(f + 1);
                        f += 2;
                        break;
                    }
                }
            }
        }
    }
}

int main(void) {
    char line[256];
    char x_str[256];
    int x, y, r, m, a, g;
    int b1, w1;
    
    gw_randomize();

    printf("                              MASTERMIND\n");
    printf("               CREATIVE COMPUTING  MORRISTOWN, NEW JERSEY\n\n\n\n");
    
label_80:
    while (1) {
        printf("NUMBER OF COLORS? ");
        if (!fgets(line, sizeof(line), stdin)) return 0;
        if (sscanf(line, "%d", &C9) == 1) {
            if (C9 > 8) {
                printf("NO MORE THAN 8, PLEASE!\n");
            } else {
                break;
            }
        }
    }
    printf("NUMBER OF POSITIONS? ");
    if (!fgets(line, sizeof(line), stdin)) return 0;
    sscanf(line, "%d", &P9);

    printf("NUMBER OF ROUNDS? ");
    if (!fgets(line, sizeof(line), stdin)) return 0;
    sscanf(line, "%d", &R9);
    
    P = 1;
    for (x = 0; x < P9; x++) P *= C9;
    printf("TOTAL POSSIBILITIES = %d\n", P);
    
    H_score = 0; 
    C_score = 0;
    
    // Allocate arrays 1-based size
    Q = (int*)malloc((P9 + 1) * sizeof(int));
    A_str = (char*)malloc((P9 + 1) * sizeof(char));
    G_str = (char*)malloc((P9 + 1) * sizeof(char));
    H_str = (char*)malloc((P9 + 1) * sizeof(char));
    I_arr = (int*)malloc((P + 1) * sizeof(int));
    
    if (!Q || !A_str || !G_str || !H_str || !I_arr) {
        printf("OUT OF MEMORY\n");
        return 1;
    }
    
    printf("\n\nCOLOR     LETTER\n");
    printf("=====     ======\n");
    for (x = 1; x <= C9; x++) {
        int len;
        printf("%s", colors[x-1]);
        len = (int)strlen(colors[x-1]);
        for (y = len; y < 12; y++) printf(" ");
        printf("%c\n", L_str[x-1]);
    }
    printf("\n");
    
    for (r = 1; r <= R9; r++) {
        printf("\nROUND NUMBER %d ----\n\n", r);
        printf("GUESS MY COMBINATION.\n\n");
        
        a = (int)(P * gw_rnd()) + 1;
        sub_3000();
        for (x = 1; x <= a; x++) sub_3500();
        
        for (m = 1; m <= 10; m++) {
label_380:
            printf("MOVE # %d GUESS ? ", m);
            if (!fgets(line, sizeof(line), stdin)) return 0;
            // Trim newline
            if (strlen(line) > 0 && line[strlen(line)-1] == '\n') line[strlen(line)-1] = '\0';
            strcpy(x_str, line);
            
            if (strcmp(x_str, "BOARD") == 0) {
                printf("\nBOARD\n");
                printf("MOVE     GUESS          BLACK     WHITE\n");
                for (y = 1; y <= m - 1; y++) {
                    printf("%-8d %-14s %-9d %d\n", y, S_str[y], S_hist[y][0], S_hist[y][1]);
                }
                printf("\n");
                goto label_380;
            }
            if (strcmp(x_str, "QUIT") == 0) {
                printf("QUITTER!  MY COMBINATION WAS: ");
                sub_4000();
                for (x = 1; x <= P9; x++) printf("%c", A_str[x]);
                printf("\nGOOD BYE\n");
                return 0;
            }
            if ((int)strlen(x_str) != P9) {
                printf("BAD NUMBER OF POSITIONS.\n");
                goto label_380;
            }
            
            // Unpack X$ into G$(1-P9)
            for (x = 1; x <= P9; x++) {
                int found = 0;
                for (y = 1; y <= C9; y++) {
                    if (x_str[x-1] == L_str[y-1]) { found = 1; break; }
                }
                if (!found) {
                    printf("'%c' IS UNRECOGNIZED.\n", x_str[x-1]);
                    goto label_380;
                }
                G_str[x] = x_str[x-1];
            }
            
            sub_4000();
            sub_4500();
            
            if (B == P9) goto label_630;
            printf("YOU HAVE %d BLACKS AND %d WHITES.\n", B, W);
            strcpy(S_str[m], x_str);
            S_hist[m][0] = B;
            S_hist[m][1] = W;
        }
        printf("YOU RAN OUT OF MOVES!  THAT'S ALL YOU GET!\n");
        sub_4000();
        printf("THE ACTUAL COMBINATION WAS: ");
        for (x = 1; x <= P9; x++) printf("%c", A_str[x]);
        printf("\n");
        goto label_640;
        
label_630:
        printf("YOU GUESSED IT IN %d MOVES!\n", m);
label_640:
        H_score += m;
        printf("SCORE:\n     COMPUTER %d\n     HUMAN    %d\n\n", C_score, H_score);
        
label_660:
        for (x = 1; x <= P; x++) I_arr[x] = 1;
        printf("NOW I GUESS.  THINK OF A COMBINATION.\n");
        printf("HIT RETURN WHEN READY: ");
        if (fgets(line, sizeof(line), stdin)) {}
        
        for (m = 1; m <= 10; m++) {
            sub_3000();
            g = (int)(P * gw_rnd()) + 1;
            
            if (I_arr[g] == 1) goto label_890;
            
            for (x = g; x <= P; x++) {
                if (I_arr[x] == 1) goto label_880;
            }
            for (x = 1; x <= g; x++) {
                if (I_arr[x] == 1) goto label_880;
            }
            printf("YOU HAVE GIVEN ME INCONSISTENT INFORMATION.\n");
            printf("TRY AGAIN, AND THIS TIME PLEASE BE MORE CAREFUL.\n");
            goto label_660;
label_880:
            g = x;
label_890:
            for (x = 1; x <= g; x++) sub_3500();
            sub_6000();
            printf("MY GUESS IS: ");
            for (x = 1; x <= P9; x++) printf("%c", H_str[x]);
            
            {
                int parsed = 0;
                while (!parsed) {
                    printf("  BLACKS, WHITES ? ");
                    if (!fgets(line, sizeof(line), stdin)) return 0;
                    if (sscanf(line, "%d,%d", &b1, &w1) == 2) parsed = 1;
                    else if (sscanf(line, "%d %d", &b1, &w1) == 2) parsed = 1;
                }
            }
            
            if (b1 == P9) goto label_1120;
            
            sub_3000();
            for (x = 1; x <= P; x++) {
                sub_3500();
                if (I_arr[x] == 0) continue;
                sub_6500();
                sub_4000();
                sub_4500();
                if (b1 != B || w1 != W) I_arr[x] = 0;
            }
        }
        printf("I USED UP ALL MY MOVES!\n");
        printf("I GUESS MY CPU IS JUST HAVING AN OFF DAY.\n");
        goto label_1130;
label_1120:
        printf("I GOT IT IN %d MOVES!\n", m);
label_1130:
        C_score += m;
        printf("SCORE:\n     COMPUTER %d\n     HUMAN    %d\n\n", C_score, H_score);
    }
    
    printf("GAME OVER\n");
    printf("FINAL SCORE:\n");
    printf("     COMPUTER %d\n     HUMAN    %d\n\n", C_score, H_score);
    
    free(Q);
    free(A_str);
    free(G_str);
    free(H_str);
    free(I_arr);
    
    return 0;
}
