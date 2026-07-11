#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "compat.h"

/*
 * ============================================================================
 * WORD - C17 Translation
 * ============================================================================
 * A 5-letter word guessing game (similar to Wordle or Mastermind).
 * We store the vocabulary in a C array of strings.
 * ============================================================================
 */

int main(void) {
    const char *words[] = {
        "DINKY", "SMOKE", "WATER", "GRASS", "TRAIN", "MIGHT", "FIRST",
        "CANDY", "CHAMP", "WOULD", "CLUMP", "DOPEY"
    };
    int num_words = 12;

    gw_randomize();

    printf("                                 WORD\n");
    printf("               CREATIVE COMPUTING  MORRISTOWN, NEW JERSEY\n\n\n\n");

    printf("I AM THINKING OF A WORD -- YOU GUESS IT.  I WILL GIVE YOU\n");
    printf("CLUES TO HELP YOU GET IT.  GOOD LUCK!!\n\n\n");

    while (1) {
        printf("\n\nYOU ARE STARTING A NEW GAME...\n");
        int c = (int)(num_words * gw_rnd());
        const char *s_str = words[c];
        
        int g = 0;
        char a_str[6] = "-----";
        
        while (1) {
            char l_str[256];
            printf("GUESS A FIVE LETTER WORD? ");
            if (scanf("%255s", l_str) != 1) return 0;
            
            for (int i = 0; l_str[i]; i++) {
                l_str[i] = toupper((unsigned char)l_str[i]);
            }
            
            g++;
            
            if (strcmp(s_str, l_str) == 0) {
                printf("YOU HAVE GUESSED THE WORD.  IT TOOK %d GUESSES!\n\n", g);
                break;
            }
            
            if (l_str[0] == '?') {
                printf("THE SECRET WORD IS %s\n\n", s_str);
                break; // Break inner loop to restart
            }
            
            if (strlen(l_str) != 5) {
                printf("YOU MUST GUESS A 5 LETTER WORD.  START AGAIN.\n\n");
                g--;
                continue;
            }
            
            int m = 0;
            char p_str[26] = ""; // To store common letters
            int p_len = 0;
            
            for (int i = 0; i < 5; i++) {
                for (int j = 0; j < 5; j++) {
                    if (s_str[i] == l_str[j]) {
                        p_str[p_len++] = l_str[j];
                        if (i == j) {
                            a_str[j] = l_str[j];
                        }
                        m++;
                    }
                }
            }
            p_str[p_len] = '\0';
            
            printf("THERE WERE %d MATCHES AND THE COMMON LETTERS WERE...%s\n", m, p_str);
            printf("FROM THE EXACT LETTER MATCHES, YOU KNOW................%s\n", a_str);
            
            if (strcmp(a_str, s_str) == 0) {
                printf("YOU HAVE GUESSED THE WORD.  IT TOOK %d GUESSES!\n\n", g);
                break;
            }
            
            if (m <= 1) {
                printf("\nIF YOU GIVE UP, TYPE '?' FOR YOUR NEXT GUESS.\n");
            }
            printf("\n");
        }
        
        char q_str[10];
        printf("WANT TO PLAY AGAIN? ");
        if (scanf("%9s", q_str) != 1) break;
        if (strcmp(q_str, "YES") != 0 && strcmp(q_str, "yes") != 0 && strcmp(q_str, "Y") != 0 && strcmp(q_str, "y") != 0) {
            break;
        }
    }

    return 0;
}
