#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <stdbool.h>
#include <ctype.h>
#include "compat.h"

int main(void) {
    char input_buf[256];

    printf("%*sLETTER\n", 32, "");
    printf("%*sCREATIVE COMPUTING  MORRISTOWN, NEW JERSEY\n\n\n\n", 14, "");

    printf("LETTER GUESSING GAME\n\n");
    printf("I'LL THINK OF A LETTER OF THE ALPHABET, A TO Z.\n");
    printf("TRY TO GUESS MY LETTER AND I'LL GIVE YOU CLUES\n");
    printf("AS TO HOW CLOSE YOU'RE GETTING TO MY LETTER.\n");

play_again:
    ;
    int L = 65 + (int)(gw_rnd() * 26.0f);
    int G = 0;

    printf("\nO.K., I HAVE A LETTER.  START GUESSING.\n");

guess_loop:
    printf("\nWHAT IS YOUR GUESS? ");
    if (!fgets(input_buf, sizeof(input_buf), stdin)) exit(0);
    
    // Trim newline and get first character
    int A = 0;
    for (int i = 0; input_buf[i]; i++) {
        if (isalpha((unsigned char)input_buf[i])) {
            A = toupper((unsigned char)input_buf[i]);
            break;
        }
    }
    
    if (A == 0) {
        printf("PLEASE ENTER A LETTER.\n");
        goto guess_loop;
    }

    G++;
    printf("\n");

    if (A == L) {
        printf("\nYOU GOT IT IN %d GUESSES!!\n", G);
        if (G <= 5) {
            printf("GOOD JOB !!!!!\n");
            for (int N = 1; N <= 15; N++) {
                printf("\a");
            }
        } else {
            printf("BUT IT SHOULDN'T TAKE MORE THAN 5 GUESSES!\n");
        }
        printf("\nLET'S PLAN AGAIN.....\n");
        goto play_again;
    } else if (A > L) {
        printf("TOO HIGH.  TRY A LOWER LETTER.\n");
        goto guess_loop;
    } else {
        printf("TOO LOW.  TRY A HIGHER LETTER.\n");
        goto guess_loop;
    }

    return 0;
}
