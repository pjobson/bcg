// stars.c
// A C17 translation of the GW-BASIC classic STARS.
// A simple number guessing game with visual proximity feedback.

#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include <ctype.h>
#include "compat.h"

void flush_input(void) {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF);
}

void input_str(char *s) {
    if (!fgets(s, 256, stdin)) exit(0);
    size_t l = strlen(s);
    if (l > 0 && s[l-1] == '\n') s[l-1] = '\0';
}

int main(void) {
    gw_randomize();
    gw_cls();

    int a = 100;
    int m = 7;
    char a_str[256];

    printf("                                  STARS\n");
    printf("               CREATIVE COMPUTING  MORRISTOWN, NEW JERSEY\n\n\n\n");
    
    printf("DO YOU WANT INSTRUCTIONS? ");
    input_str(a_str);
    if (toupper((unsigned char)a_str[0]) != 'N') {
        printf("I AM THINKING OF A WHOLE NUMBER FROM 1 TO %d\n", a);
        printf("TRY TO GUESS MY NUMBER.  AFTER YOU GUESS, I\n");
        printf("WILL TYPE ONE OR MORE STARS (*).  THE MORE\n");
        printf("STARS I TYPE, THE CLOSER YOU ARE TO MY NUMBER.\n");
        printf("ONE STAR (*) MEANS FAR AWAY, SEVEN STARS (*******)\n");
        printf("MEANS REALLY CLOSE!  YOU GET %d GUESSES.\n", m);
    }

label_280:
    printf("\n\n");
    int x = (int)(a * gw_rnd() + 1);
    printf("OK, I AM THINKING OF A NUMBER, START GUESSING.\n");
    
    for (int k = 1; k <= m; k++) {
        printf("\nYOUR GUESS? ");
        int g = 0;
        if (scanf("%d", &g) != 1) { 
            flush_input(); 
            k--; 
            continue; 
        }
        
        if (g == x) {
            printf("\n");
            for (int n = 1; n <= 79; n++) printf("*");
            printf("\n\nYOU GOT IT IN %d GUESSES!!!  LET'S PLAY AGAIN...\n", k);
            flush_input(); // Clear newline
            goto label_280;
        }
        
        int d = abs(g - x);
        
        // This mirrors the fall-through printing of stars in lines 380-510
        if (d >= 64) { printf("*\n"); }
        else if (d >= 32) { printf("**\n"); }
        else if (d >= 16) { printf("***\n"); }
        else if (d >= 8) { printf("****\n"); }
        else if (d >= 4) { printf("*****\n"); }
        else if (d >= 2) { printf("******\n"); }
        else { printf("*******\n"); }
    }

    printf("\nSORRY, THAT'S %d GUESSES. THE NUMBER WAS %d\n", m, x);
    flush_input(); // Clear newline
    goto label_280;

    return 0;
}
