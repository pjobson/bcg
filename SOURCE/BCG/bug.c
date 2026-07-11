#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "compat.h"

void print_head(void) {
    printf("        HHHHHHH\n");
    printf("        H     H\n");
    printf("        H O O H\n");
    printf("        H     H\n");
    printf("        H  V  H\n");
    printf("        HHHHHHH\n");
}

int main(void) {
    gw_randomize();
    
    printf("%34sBUG\n", "");
    printf("%15sCREATIVE COMPUTING  MORRISTOWN, NEW JERSEY\n", "");
    printf("\n\n\n");
    
    int A=0, B=0, H=0, L=0, N=0, P=0, Q=0, R=0, S=0, T=0, U=0, V=0, Y=0;
    
    printf("THE GAME BUG\n");
    printf("I HOPE YOU ENJOY THIS GAME.\n\n");
    
    printf("DO YOU WANT INSTRUCTIONS? ");
    char Z_str[256];
    if (fgets(Z_str, sizeof(Z_str), stdin)) {
        Z_str[strcspn(Z_str, "\n")] = 0;
    }
    
    if (strcmp(Z_str, "NO") != 0 && strcmp(Z_str, "no") != 0) {
        printf("THE OBJECT OF BUG IS TO FINISH YOUR BUG BEFORE I FINISH\n");
        printf("MINE. EACH NUMBER STANDS FOR A PART OF THE BUG BODY.\n");
        printf("I WILL ROLL THE DIE FOR YOU, TELL YOU WHAT I ROLLED FOR YOU\n");
        printf("WHAT THE NUMBER STANDS FOR, AND IF YOU CAN GET THE PART.\n");
        printf("IF YOU CAN GET THE PART I WILL GIVE IT TO YOU.\n");
        printf("THE SAME WILL HAPPEN ON MY TURN.\n");
        printf("IF THERE IS A CHANGE IN EITHER BUG I WILL GIVE YOU THE\n");
        printf("OPTION OF SEEING THE PICTURES OF THE BUGS.\n");
        printf("THE NUMBERS STAND FOR PARTS AS FOLLOWS:\n");
        printf("NUMBER\tPART\tNUMBER OF PART NEEDED\n");
        printf("1\tBODY\t1\n");
        printf("2\tNECK\t1\n");
        printf("3\tHEAD\t1\n");
        printf("4\tFEELERS\t2\n");
        printf("5\tTAIL\t1\n");
        printf("6\tLEGS\t6\n\n\n");
    }

L300:
    if (Y > 0) goto L2540; 
    
    int Z = (int)(6.0f * gw_rnd() + 1.0f);
    int C = 1;
    printf("YOU ROLLED A %d\n", Z);
    
    if (Z == 1) goto L350;
    if (Z == 2) goto L430;
    if (Z == 3) goto L540;
    if (Z == 4) goto L650;
    if (Z == 5) goto L760;
    if (Z == 6) goto L870;
    
L350:
    printf("1=BODY\n");
    if (B == 1) goto L410;
    printf("YOU NOW HAVE A BODY.\n");
    B = 1; C = 0; goto L970;
L410:
    printf("YOU DO NOT NEED A BODY.\n"); goto L970;

L430:
    printf("2=NECK\n");
    if (N == 1) goto L500;
    if (B == 0) goto L520;
    printf("YOU NOW HAVE A NECK.\n");
    N = 1; C = 0; goto L970;
L500:
    printf("YOU DO NOT NEED A NECK.\n"); goto L970;
L520:
    printf("YOU DO NOT HAVE A BODY.\n"); goto L970;

L540:
    printf("3=HEAD\n");
    if (N == 0) goto L610;
    if (H == 1) goto L630;
    printf("YOU NEEDED A HEAD.\n");
    H = 1; C = 0; goto L970;
L610:
    printf("YOU DO NOT HAVE A NECK.\n"); goto L970;
L630:
    printf("YOU HAVE A HEAD.\n"); goto L970;

L650:
    printf("4=FEELERS\n");
    if (H == 0) goto L740;
    if (A == 2) goto L720;
    printf("I NOW GIVE YOU A FEELER.\n");
    A = A + 1; C = 0; goto L970;
L720:
    printf("YOU HAVE TWO FEELERS ALREADY.\n"); goto L970;
L740:
    printf("YOU DO NOT HAVE A HEAD.\n"); goto L970;

L760:
    printf("5=TAIL\n");
    if (B == 0) goto L830;
    if (T == 1) goto L850;
    printf("I NOW GIVE YOU A TAIL.\n");
    T = T + 1; C = 0; goto L970;
L830:
    printf("YOU DO NOT HAVE A BODY.\n"); goto L970;
L850:
    printf("YOU ALREADY HAVE A TAIL.\n"); goto L970;

L870:
    printf("6=LEG\n");
    if (L == 6) goto L940;
    if (B == 0) goto L960;
    L = L + 1; C = 0;
    printf("YOU NOW HAVE %d LEGS.\n", L); goto L970;
L940:
    printf("YOU HAVE 6 FEET ALREADY.\n"); goto L970;
L960:
    printf("YOU DO NOT HAVE A BODY.\n");

L970:
    int X = (int)(6.0f * gw_rnd() + 1.0f);
    printf("\n");
    gw_sleep(1.0f);
    printf("I ROLLED A %d\n", X);
    
    if (X == 1) goto L1000;
    if (X == 2) goto L1080;
    if (X == 3) goto L1190;
    if (X == 4) goto L1300;
    if (X == 5) goto L1410;
    if (X == 6) goto L1520;
    
L1000:
    printf("1=BODY\n");
    if (P == 1) goto L1060;
    printf("I NOW HAVE A BODY.\n");
    C = 0; P = 1; goto L1630;
L1060:
    printf("I DO NOT NEED A BODY.\n"); goto L1630;

L1080:
    printf("2=NECK\n");
    if (Q == 1) goto L1150;
    if (P == 0) goto L1170;
    printf("I NOW HAVE A NECK.\n");
    Q = 1; C = 0; goto L1630;
L1150:
    printf("I DO NOT NEED A NECK.\n"); goto L1630;
L1170:
    printf("I DO NOT HAVE A BODY.\n"); goto L1630;

L1190:
    printf("3=HEAD\n");
    if (Q == 0) goto L1260;
    if (R == 1) goto L1280;
    printf("I NEEDED A HEAD.\n");
    R = 1; C = 0; goto L1630;
L1260:
    printf("I DO NOT HAVE A NECK.\n"); goto L1630;
L1280:
    printf("I DO NOT NEED A HEAD.\n"); goto L1630;

L1300:
    printf("4=FEELERS\n");
    if (R == 0) goto L1390;
    if (S == 2) goto L1370;
    printf("I GET A FEELER.\n");
    S = S + 1; C = 0; goto L1630;
L1370:
    printf("I HAVE 2 FEELERS ALREADY.\n"); goto L1630;
L1390:
    printf("I DO NOT HAVE A HEAD.\n"); goto L1630;

L1410:
    printf("5=TAIL\n");
    if (P == 0) goto L1480;
    if (U == 1) goto L1500;
    printf("I NOW HAVE A TAIL.\n");
    U = 1; C = 0; goto L1630;
L1480:
    printf("I DO NOT HAVE A BODY.\n"); goto L1630;
L1500:
    printf("I DO NOT NEED A TAIL.\n"); goto L1630;

L1520:
    printf("6=LEGS\n");
    if (V == 6) goto L1590;
    if (P == 0) goto L1610;
    V = V + 1; C = 0;
    printf("I NOW HAVE %d LEGS.\n", V); goto L1630;
L1590:
    printf("I HAVE 6 FEET.\n"); goto L1630;
L1610:
    printf("I DO NOT HAVE A BODY.\n"); goto L1630;

L1630:
    if (A == 2 && T == 1 && L == 6) goto L1650;
    goto L1670;
L1650:
    printf("YOUR BUG IS FINISHED.\n");
    Y = Y + 1;
L1670:
    if (S == 2 && P == 1 && V == 6) {
        goto L1690;
    }
    goto L1710;
L1690:
    printf("MY BUG IS FINISHED.\n");
    Y = Y + 2;
    
L1710:
    if (C == 1) goto L300;
    
    printf("DO YOU WANT THE PICTURES? ");
    if (fgets(Z_str, sizeof(Z_str), stdin)) {
        Z_str[strcspn(Z_str, "\n")] = 0;
    }
    if (strcmp(Z_str, "NO") == 0 || strcmp(Z_str, "no") == 0) goto L300;
    
    printf("*****YOUR BUG*****\n\n\n");
    if (A == 0) goto L1860;
    for (int z = 1; z <= 4; z++) {
        for (int i = 0; i < 10; i++) printf(" ");
        for (int x = 1; x <= A; x++) {
            printf("A ");
        }
        printf("\n");
    }
L1860:
    if (H != 0) print_head();
    if (N != 0) {
        for (int z = 1; z <= 2; z++) printf("          N N\n");
    }
    if (B != 0) {
        printf("     BBBBBBBBBBBB\n");
        for (int z = 1; z <= 2; z++) printf("     B          B\n");
        if (T == 1) {
            printf("TTTTTB          B\n");
        }
        printf("     BBBBBBBBBBBB\n");
    }
    if (L != 0) {
        for (int z = 1; z <= 2; z++) {
            for (int i = 0; i < 5; i++) printf(" ");
            for (int x = 1; x <= L; x++) printf(" L");
            printf("\n");
        }
    }
    for (int z = 1; z <= 4; z++) printf("\n");
    
    printf("*****MY BUG*****\n\n\n\n");
    if (S == 0) goto L2230;
    for (int z = 1; z <= 4; z++) {
        for (int i = 0; i < 10; i++) printf(" ");
        for (int x = 1; x <= S; x++) printf("F ");
        printf("\n");
    }
L2230:
    if (R == 1) print_head();
    if (Q != 0) {
        printf("          N N\n");
        printf("          N N\n");
    }
    if (P != 0) {
        printf("     BBBBBBBBBBBB\n");
        for (int z = 1; z <= 2; z++) printf("     B          B\n");
        if (U == 1) printf("TTTTTB          B\n");
        printf("     BBBBBBBBBBBB\n");
    }
    if (V != 0) {
        for (int z = 1; z <= 2; z++) {
            for (int i = 0; i < 5; i++) printf(" ");
            for (int x = 1; x <= V; x++) printf(" L");
            printf("\n");
        }
    }
    if (Y != 0) goto L2540;
    goto L300;

L2540:
    printf("I HOPE YOU ENJOYED THE GAME, PLAY IT AGAIN SOON!!\n");
    return 0;
}
