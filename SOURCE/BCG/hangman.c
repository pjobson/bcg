#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "compat.h"

// Hangman
// A C17 translation of the original GW-BASIC program.

void get_string_input(char *buf, size_t size) {
    if (fgets(buf, size, stdin)) {
        buf[strcspn(buf, "\r\n")] = '\0';
    } else {
        buf[0] = '\0';
    }
}

const char *word_list[] = {
    "GUM","SIN","FOR","CRY","LUG","BYE","FLY",
    "UGLY","EACH","FROM","WORK","TALK","WITH","SELF",
    "PIZZA","THING","FEIGN","FIEND","ELBOW","FAULT","DIRTY",
    "BUDGET","SPIRIT","QUAINT","MAIDEN","ESCORT","PICKAX",
    "EXAMPLE","TENSION","QUININE","KIDNEY","REPLICA","SLEEPER",
    "TRIANGLE","KANGAROO","MAHOGANY","SERGEANT","SEQUENCE",
    "MOUSTACHE","DANGEROUS","SCIENTIST","DIFFERENT","QUIESCENT",
    "MAGISTRATE","ERRONEOUSLY","LOUDSPEAKER","PHYTOTOXIC",
    "MATRIMONIAL","PARASYMPATHOMIMETIC","THIGMOTROPISM"
};

void game_loop(void) {
    char P[13][13];
    char D[21];
    char N_arr[27];
    int U[50] = {0};
    int C = 1, N = 50, M = 0, T1 = 0, Q = 0, L = 0, R = 0;
    const char *A;
    char G_str[256], B_str[256], W_str[256];

label_50:
    for (int I = 1; I <= 20; I++) D[I] = '-';
    M = 0;
    for (int I = 1; I <= 26; I++) N_arr[I] = '\0';

    for (int I = 1; I <= 12; I++) {
        for (int J = 1; J <= 12; J++) {
            P[I][J] = ' ';
        }
    }
    for (int I = 1; I <= 12; I++) P[I][1] = 'X';
    for (int I = 1; I <= 7; I++) P[1][I] = 'X';
    P[2][7] = 'X';

    if (C < N) goto label_100;
    printf("YOU DID ALL THE WORDS!!\n");
    return;

label_100:
    Q = (int)(N * gw_rnd());
    if (U[Q] == 1) goto label_100;
    U[Q] = 1;
    C = C + 1;
    T1 = 0;
    A = word_list[Q];
    L = (int)strlen(A);

label_170:
    printf("HERE ARE THE LETTERS YOU USED:\n");
    for (int I = 1; I <= 26; I++) {
        if (N_arr[I] != '\0') {
            printf("%c", N_arr[I]);
            if (I < 26 && N_arr[I+1] != '\0') printf(",");
        }
    }
    printf("\n\n");
    for (int I = 1; I <= L; I++) printf("%c", D[I]);
    printf("\n\n");

label_210:
    printf("WHAT IS YOUR GUESS? ");
    get_string_input(G_str, sizeof(G_str));
    if (strlen(G_str) == 0) goto label_210;
    char G = (char)toupper((unsigned char)G_str[0]);
    R = 0;

    int free_index = 1;
    for (int I = 1; I <= 26; I++) {
        if (N_arr[I] == '\0') {
            free_index = I;
            break;
        }
        if (G == N_arr[I]) {
            printf("YOU GUESSED THAT LETTER BEFORE!\n");
            goto label_170;
        }
    }
    
    N_arr[free_index] = G;
    T1 = T1 + 1;

    for (int I = 1; I <= L; I++) {
        if (A[I-1] == G) {
            D[I] = G;
            R = R + 1;
        }
    }

    if (R == 0) goto label_290;

// label_300:
    for (int I = 1; I <= L; I++) {
        if (D[I] == '-') goto label_320;
    }
    goto label_390;

label_320:
    printf("\n");
    for (int I = 1; I <= L; I++) printf("%c", D[I]);
    printf("\n\n");
    printf("WHAT IS YOUR GUESS FOR THE WORD? ");
    get_string_input(B_str, sizeof(B_str));
    
    // Uppercase B_str
    for (int i = 0; B_str[i]; i++) B_str[i] = (char)toupper((unsigned char)B_str[i]);

    if (strcmp(A, B_str) == 0) goto label_360;

    printf("WRONG.  TRY ANOTHER LETTER.\n\n");
    goto label_170;

label_360:
    printf("RIGHT!!  IT TOOK YOU %d GUESSES!\n", T1);

label_370:
    printf("WANT ANOTHER WORD? ");
    get_string_input(W_str, sizeof(W_str));
    for (int i = 0; W_str[i]; i++) W_str[i] = (char)toupper((unsigned char)W_str[i]);
    if (strcmp(W_str, "YES") == 0) goto label_50;

    printf("\nIT'S BEEN FUN!  BYE FOR NOW.\n");
    return;

label_390:
    printf("YOU FOUND THE WORD!\n");
    goto label_370;

label_290:
    M = M + 1;

// label_400:
    printf("\n\nSORRY, THAT LETTER ISN'T IN THE WORD.\n");
    if (M == 1) { printf("FIRST, WE DRAW A HEAD\n"); }
    else if (M == 2) { printf("NOW WE DRAW A BODY.\n"); }
    else if (M == 3) { printf("NEXT WE DRAW AN ARM.\n"); }
    else if (M == 4) { printf("THIS TIME IT'S THE OTHER ARM.\n"); }
    else if (M == 5) { printf("NOW, LET'S DRAW THE RIGHT LEG.\n"); }
    else if (M == 6) { printf("THIS TIME WE DRAW THE LEFT LEG.\n"); }
    else if (M == 7) { printf("NOW WE PUT UP A HAND.\n"); }
    else if (M == 8) { printf("NEXT THE OTHER HAND.\n"); }
    else if (M == 9) { printf("NOW WE DRAW ONE FOOT\n"); }
    else if (M == 10) { printf("HERE'S THE OTHER FOOT -- YOU'RE HUNG!!\n"); }

    if (M == 1) {
        P[3][6] = '-'; P[3][7] = '-'; P[3][8] = '-'; P[4][5] = '('; P[4][6] = '.';
        P[4][8] = '.'; P[4][9] = ')'; P[5][6] = '-'; P[5][7] = '-'; P[5][8] = '-';
    } else if (M == 2) {
        for (int I = 6; I <= 9; I++) P[I][7] = 'X';
    } else if (M == 3) {
        for (int I = 4; I <= 7; I++) P[I][I-1] = '\\';
    } else if (M == 4) {
        P[4][11] = '/'; P[5][10] = '/'; P[6][9] = '/'; P[7][8] = '/';
    } else if (M == 5) {
        P[10][6] = '/'; P[11][5] = '/';
    } else if (M == 6) {
        P[10][8] = '\\'; P[11][9] = '\\';
    } else if (M == 7) {
        P[3][11] = '\\';
    } else if (M == 8) {
        P[3][3] = '/';
    } else if (M == 9) {
        P[12][10] = '\\'; P[12][11] = '-';
    } else if (M == 10) {
        P[12][3] = '-'; P[12][4] = '/';
    }

// label_580:
    for (int I = 1; I <= 12; I++) {
        for (int J = 1; J <= 12; J++) {
            printf("%c", P[I][J]);
        }
        printf("\n");
    }
    printf("\n\n");
    if (M != 10) goto label_170;

    printf("SORRY, YOU LOSE.  THE WORD WAS %s\n", A);
    printf("YOU MISSED THAT ONE.  DO YOU ");
    goto label_370;
}

int main(void) {
    gw_randomize();

    printf("%*sHANGMAN\n", 32, "");
    printf("%*sCREATIVE COMPUTING  MORRISTOWN, NEW JERSEY\n\n\n\n", 15, "");

    game_loop();
    return 0;
}
