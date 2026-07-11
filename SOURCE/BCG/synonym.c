#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "compat.h"

/*
 * ============================================================================
 * SYNONYM - C17 Translation
 * ============================================================================
 * A synonym vocabulary drill.
 * In C, we replace BASIC's DATA/READ with an array of structures.
 * Strings in C are arrays of characters, and we use strcmp() to compare them.
 * We must strip trailing newlines from fgets() for user input.
 * ============================================================================
 */

/* The word groups from the original DATA statements */
#define NUM_GROUPS 10

typedef struct {
    int count;
    const char *words[10];
} WordGroup;

WordGroup data[NUM_GROUPS] = {
    {5, {"FIRST", "START", "BEGINNING", "ONSET", "INITIAL"}},
    {5, {"SIMILAR", "ALIKE", "SAME", "LIKE", "RESEMBLING"}},
    {5, {"MODEL", "PATTERN", "PROTOTYPE", "STANDARD", "CRITERION"}},
    {5, {"SMALL", "INSIGNIFICANT", "LITTLE", "TINY", "MINUTE"}},
    {6, {"STOP", "HALT", "STAY", "ARREST", "CHECK", "STANDSTILL"}},
    {6, {"HOUSE", "DWELLING", "RESIDENCE", "DOMICILE", "LODGING", "HABITATION"}},
    {7, {"PIT", "HOLE", "HOLLOW", "WELL", "GULF", "CHASM", "ABYSS"}},
    {7, {"PUSH", "SHOVE", "THRUST", "PROD", "POKE", "BUTT", "PRESS"}},
    {6, {"RED", "ROUGE", "SCARLET", "CRIMSON", "FLAME", "RUBY"}},
    {7, {"PAIN", "SUFFERING", "HURT", "MISERY", "DISTRESS", "ACHE", "DISCOMFORT"}}
};

const char *responses[] = {
    "RIGHT",
    "CORRECT",
    "FINE",
    "GOOD!",
    "CHECK"
};

/* Helper to convert string to uppercase */
void str_to_upper(char *str) {
    while (*str) {
        *str = toupper((unsigned char)*str);
        str++;
    }
}

int main(void) {
    int c = 0;
    int r_flags[NUM_GROUPS] = {0};
    int n = NUM_GROUPS;

    gw_randomize();

    printf("                                 SYNONYM\n");
    printf("               CREATIVE COMPUTING  MORRISTOWN, NEW JERSEY\n\n\n\n");
    
    printf("A SYNONYM OF A WORD MEANS ANOTHER WORD IN THE ENGLISH\n");
    printf("LANGUAGE WHICH HAS THE SAME OR VERY NEARLY THE SAME MEANING.\n");
    printf("I CHOOSE A WORD -- YOU TYPE A SYNONYM.\n");
    printf("IF YOU CAN'T THINK OF A SYNONYM, TYPE THE WORD 'HELP'\n");
    printf("AND I WILL TELL YOU A SYNONYM.\n\n");

    while (c < n) {
        int n1;
        /* Find an unused group */
        do {
            n1 = (int)(gw_rnd() * n);
        } while (r_flags[n1] == 1);
        
        r_flags[n1] = 1;
        c++;
        
        WordGroup *group = &data[n1];
        int n2 = group->count;
        int l_array[10];
        
        int j;
        for (j = 0; j < n2; j++) {
            l_array[j] = j;
        }
        int l_count = n2;
        
        int g = 0; // We always ask for synonym of the first word (index 0)
        
        /* Remove the target word from the unseen list */
        l_array[0] = l_array[l_count - 1];
        l_count--;
        
        while (1) {
            printf("\n     WHAT IS A SYNONYM OF %s ? ", group->words[g]);
            char input[256];
            if (fgets(input, sizeof(input), stdin) == NULL) {
                break;
            }
            
            /* Remove newline */
            input[strcspn(input, "\r\n")] = '\0';
            str_to_upper(input);
            
            if (strcmp(input, "HELP") == 0) {
                if (l_count > 0) {
                    int g1 = (int)(gw_rnd() * l_count);
                    int chosen_idx = l_array[g1];
                    printf("**** A SYNONYM OF %s IS %s.\n", group->words[g], group->words[chosen_idx]);
                    /* Remove from list */
                    l_array[g1] = l_array[l_count - 1];
                    l_count--;
                } else {
                    printf("**** I HAVE NO MORE SYNONYMS FOR %s.\n", group->words[g]);
                }
                continue;
            }
            
            /* Check if input matches any synonym (other than itself) */
            int found = 0, k;
            for (k = 1; k < n2; k++) {
                if (strcmp(input, group->words[k]) == 0) {
                    found = 1;
                    break;
                }
            }
            
            if (found) {
                int r_idx = (int)(gw_rnd() * 5);
                printf("%s\n", responses[r_idx]);
                break; // Break the inner loop, move to next word
            } else {
                printf("     TRY AGAIN.\n");
            }
        }
    }

    printf("\nSYNONYM DRILL COMPLETED.\n");
    return 0;
}
