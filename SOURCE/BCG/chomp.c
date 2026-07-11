#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include "compat.h"

int A[11][11];
int R, C;

/* Helper to safely read two integers which might be separated by a comma or space */
bool read_coords(int *r1, int *c1) {
    char buf[256];
    if (!fgets(buf, sizeof(buf), stdin)) {
        return false;
    }
    if (sscanf(buf, "%d,%d", r1, c1) == 2) return true;
    if (sscanf(buf, "%d %d", r1, c1) == 2) return true;
    return false;
}

/* Helper to read a single integer safely */
bool read_int(int *val) {
    char buf[256];
    if (!fgets(buf, sizeof(buf), stdin)) {
        return false;
    }
    if (sscanf(buf, "%d", val) == 1) return true;
    return false;
}

void print_board(void) {
    printf("\n");
    printf("%6s1 2 3 4 5 6 7 8 9\n", "");
    for (int i = 1; i <= R; i++) {
        /* Print row number and align to column 7 */
        printf(" %-5d", i);
        for (int j = 1; j <= C; j++) {
            if (A[i][j] == -1) {
                printf("P ");
            } else if (A[i][j] == 0) {
                break; /* The rest of the row is empty */
            } else {
                printf("* ");
            }
        }
        printf("\n");
    }
    printf("\n");
}

int main(void) {
    printf("%33sCHOMP\n", "");
    printf("%15sCREATIVE COMPUTING  MORRISTOWN, NEW JERSEY\n", "");
    printf("\n\n\n");
    
    printf("THIS IS THE GAME OF CHOMP (SCIENTIFIC AMERICAN, JAN 1973)\n");
    printf("DO YOU WANT THE RULES (1=YES, 0=NO!)? ");
    fflush(stdout);
    
    int rule_flag = 0;
    read_int(&rule_flag);
    
    if (rule_flag != 0) {
        R = 5;
        C = 7;
        printf("CHOMP IS FOR 1 OR MORE PLAYERS (HUMANS ONLY).\n\n");
        printf("HERE'S HOW A BOARD LOOKS (THIS ONE IS 5 BY 7):\n");
        
        for (int i = 1; i <= R; i++) {
            for (int j = 1; j <= C; j++) {
                A[i][j] = 1;
            }
        }
        A[1][1] = -1;
        
        print_board();
        
        printf("THE BOARD IS A BIG COOKIE - R ROWS HIGH AND C COLUMNS\n");
        printf("WIDE. YOU INPUT R AND C AT THE START. IN THE UPPER LEFT\n");
        printf("CORNER OF THE COOKIE IS A POISON SQUARE (P). THE ONE WHO\n");
        printf("CHOMPS THE POISON SQUARE LOSES. TO TAKE A CHOMP, TYPE THE\n");
        printf("ROW AND COLUMN OF ONE OF THE SQUARES ON THE COOKIE.\n");
        printf("ALL OF THE SQUARES BELOW AND TO THE RIGHT OF THAT SQUARE\n");
        printf("(INCLUDING THAT SQUARE, TOO) DISAPPEAR -- CHOMP!!\n");
        printf("NO FAIR CHOMPING SQUARES THAT HAVE ALREADY BEEN CHOMPED,\n");
        printf("OR THAT ARE OUTSIDE THE ORIGINAL DIMENSIONS OF THE COOKIE.\n\n");
    }
    
L_340:
    printf("HERE WE GO...\n");
    
    for (int i = 1; i <= 10; i++) {
        for (int j = 1; j <= 10; j++) {
            A[i][j] = 0;
        }
    }
    
    printf("\nHOW MANY PLAYERS? ");
    fflush(stdout);
    int P = 1;
    read_int(&P);
    
    int I1 = 0;
    
L_420:
    printf("HOW MANY ROWS? ");
    fflush(stdout);
    read_int(&R);
    if (R > 9) {
        printf("TOO MANY ROWS (9 IS MAXIMUM). NOW, \n");
        goto L_420;
    }
    
L_470:
    printf("HOW MANY COLUMNS? ");
    fflush(stdout);
    read_int(&C);
    if (C > 9) {
        printf("TOO MANY COLUMNS (9 IS MAXIMUM). NOW, \n");
        goto L_470;
    }
    
    printf("\n");
    
    for (int i = 1; i <= R; i++) {
        for (int j = 1; j <= C; j++) {
            A[i][j] = 1;
        }
    }
    A[1][1] = -1;
    
    print_board();
    
L_770:
    I1 = I1 + 1;
    int P1 = I1 - (I1 / P) * P;
    if (P1 == 0) {
        P1 = P;
    }
    
L_820:
    printf("PLAYER %d\n", P1);
    printf("COORDINATES OF CHOMP (ROW,COLUMN)? ");
    fflush(stdout);
    
    int R1 = 0, C1 = 0;
    if (!read_coords(&R1, &C1)) {
        return 0; /* Exit on EOF */
    }
    
    if (R1 < 1 || R1 > R || C1 < 1 || C1 > C || A[R1][C1] == 0) {
        printf("NO FAIR. YOU'RE TRYING TO CHOMP ON EMPTY SPACE!\n");
        goto L_820;
    }
    
    if (A[R1][C1] == -1) {
        goto L_1010;
    }
    
    /* Chomp! */
    for (int i = R1; i <= R; i++) {
        for (int j = C1; j <= C; j++) {
            A[i][j] = 0;
        }
    }
    
    print_board();
    goto L_770;

L_1010:
    printf("YOU LOSE, PLAYER %d\n\n", P1);
    printf("AGAIN (1=YES, 0=NO!)? ");
    fflush(stdout);
    
    int again = 0;
    /* In the original BASIC, there was a bug here (used R$ instead of R) */
    if (read_int(&again) && again == 1) {
        goto L_340;
    }
    
    return 0;
}
