#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "compat.h"

// Guess
// A C17 translation of the original GW-BASIC program.

int get_input(void) {
    char buf[256];
    if (fgets(buf, sizeof(buf), stdin)) {
        return (int)strtol(buf, NULL, 10);
    }
    return 0;
}

void print_newlines(void) {
    for (int H = 1; H <= 5; H++) {
        printf("\n");
    }
}

void game_loop(void) {
    int L = 0, L1 = 0, G = 0, M = 0, N = 0;

label_1:
    printf("%*sGUESS\n", 33, "");
    printf("%*sCREATIVE COMPUTING  MORRISTOWN, NEW JERSEY\n\n\n\n", 15, "");
    printf("THIS IS A NUMBER GUESSING GAME. I'LL THINK\n");
    printf("OF A NUMBER BETWEEN 1 AND ANY LIMIT YOU WANT.\n");
    printf("THEN YOU HAVE TO GUESS WHAT IT IS.\n\n");
    printf("WHAT LIMIT DO YOU WANT? ");
    L = get_input();
    printf("\n");
    
    // Guard against negative/zero limit
    if (L <= 0) L = 1;
    L1 = (int)(log((double)L) / log(2.0)) + 1;

label_12:
    printf("I'M THINKING OF A NUMBER BETWEEN 1 AND %d\n", L);
    G = 1;
    printf("NOW YOU TRY TO GUESS WHAT IT IS.\n");
    M = (int)(L * gw_rnd() + 1.0f);

label_20:
    N = get_input();
    if (N > 0) goto label_25;
    // Input 0 or invalid triggers restart
    print_newlines();
    goto label_1;

label_25:
    if (N == M) goto label_50;
    G = G + 1;
    if (N > M) goto label_40;
    printf("TOO LOW. TRY A BIGGER ANSWER.\n");
    goto label_20;

label_40:
    printf("TOO HIGH. TRY A SMALLER ANSWER.\n");
    goto label_20;

label_50:
    printf("THAT'S IT! YOU GOT IT IN %d TRIES.\n", G);
    if (G < L1) goto label_58;
    if (G == L1) goto label_60;
    printf("YOU SHOULD HAVE BEEN ABLE TO GET IT IN ONLY %d\n", L1);
    goto label_65;

label_58:
    printf("VERY ");

label_60:
    printf("GOOD.\n");

label_65:
    print_newlines();
    goto label_12;
}

int main(void) {
    gw_randomize();
    game_loop();
    return 0;
}
