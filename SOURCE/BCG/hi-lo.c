#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "compat.h"

// Hi Lo
// A C17 translation of the original GW-BASIC program.

int get_input(void) {
    char buf[256];
    if (fgets(buf, sizeof(buf), stdin)) {
        return (int)strtol(buf, NULL, 10);
    }
    return 0;
}

void get_string_input(char *buf, size_t size) {
    if (fgets(buf, size, stdin)) {
        buf[strcspn(buf, "\r\n")] = '\0';
    } else {
        buf[0] = '\0';
    }
}

void game_loop(void) {
    int R = 0, B = 0, Y = 0, A = 0;
    char A_str[256];

    printf("THIS IS THE GAME OF HI LO.\n\n");
    printf("YOU WILL HAVE 6 TRIES TO GUESS THE AMOUNT OF MONEY IN THE\n");
    printf("HI LO JACKPOT, WHICH IS BETWEEN 1 AND 100 DOLLARS.  IF YOU\n");
    printf("GUESS THE AMOUNT, YOU WIN ALL THE MONEY IN THE JACKPOT!\n");
    printf("THEN YOU GET ANOTHER CHANCE TO WIN MORE MONEY.  HOWEVER,\n");
    printf("IF YOU DO NOT GUESS THE AMOUNT, THE GAME ENDS.\n\n");

// label_160:
    R = 0;

label_170:
    B = 0;
    printf("\n");
    Y = (int)(100.0f * gw_rnd());

label_200:
    printf("YOUR GUESS? ");
    A = get_input();
    B = B + 1;

    if (A == Y) goto label_300;
    if (A > Y) goto label_270;

    printf("YOUR GUESS IS TOO LOW.\n");
    goto label_280;

label_270:
    printf("YOUR GUESS IS TOO HIGH.\n");

label_280:
    printf("\n");
    if (B < 6) goto label_200;

    printf("YOU BLEW IT...TOO BAD...THE NUMBER WAS %d\n", Y);
    R = 0;
    goto label_350;

label_300:
    printf("GOT IT!!!!!!!!!!   YOU WIN %d DOLLARS.\n", Y);
    R = R + Y;
    printf("YOUR TOTAL WINNINGS ARE NOW %d DOLLARS.\n", R);

label_350:
    printf("\nPLAY AGAIN (YES OR NO)? ");
    get_string_input(A_str, sizeof(A_str));
    if (strcmp(A_str, "YES") == 0 || strcmp(A_str, "yes") == 0) goto label_170;

    printf("\nSO LONG.  HOPE YOU ENJOYED YOURSELF!!!\n");
}

int main(void) {
    gw_randomize();

    printf("%*sHI LO\n", 34, "");
    printf("%*sCREATIVE COMPUTING  MORRISTOWN, NEW JERSEY\n\n\n\n", 15, "");

    game_loop();
    return 0;
}
