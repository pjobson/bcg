#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "compat.h"

/*
 * PIZZA
 *
 * A simple coordinate mapping game where the player runs a pizza delivery
 * service. The player must provide the correct (x, y) coordinates for a
 * house identified by a letter on a 4x4 grid.
 *
 * C17 translation notes:
 * - String arrays map to array of `const char *`.
 * - The `INPUT A(1),A(2)` in BASIC naturally expects a comma. We parse this
 *   using `fgets` + `sscanf("%d,%d")`, with a fallback to space-separated
 *   in case the user forgets the comma.
 * - Out-of-bounds checks are added since C will not automatically catch
 *   array overflows if the user enters coordinates like 9,9.
 */

int main(void) {
    // Initialize the pseudo-random number generator
    gw_randomize();

    const char *s_str[16] = {"A","B","C","D","E","F","G","H",
                             "I","J","K","L","M","N","O","P"};
    const char *m_str[4]  = {"1","2","3","4"};

    printf("                                 PIZZA\n");
    printf("               CREATIVE COMPUTING  MORRISTOWN, NEW JERSEY\n\n\n\n");

    printf("PIZZA DELIVERY GAME\n\n");
    printf("WHAT IS YOUR FIRST NAME? ");
    
    char n_str[256];
    if (!fgets(n_str, sizeof(n_str), stdin)) {
        return 0;
    }
    // Remove trailing newline character
    n_str[strcspn(n_str, "\r\n")] = '\0';

    printf("\nHI, %s.  IN THIS GAME YOU ARE TO TAKE ORDERS\n", n_str);
    printf("FOR PIZZAS.  THEN YOU ARE TO TELL A DELIVERY BOY\n");
    printf("WHERE TO DELIVER THE ORDERED PIZZAS.\n\n\n");

    printf("MAP OF THE CITY OF HYATTSVILLE\n\n");
    printf(" -----1-----2-----3-----4-----\n");
    
    int k = 3; // Corresponds to K=4 in BASIC (0-indexed here)
    for (int i = 1; i <= 4; i++) {
        printf("-\n-\n-\n-\n");
        printf("%s", m_str[k]);
        
        // Calculate the base index for the letters on this row
        int s1 = 16 - 4 * i; 
        printf("     %s     %s     %s     %s     %s\n",
               s_str[s1], s_str[s1+1], s_str[s1+2], s_str[s1+3], m_str[k]);
        k--;
    }
    printf("-\n-\n-\n-\n");
    printf(" -----1-----2-----3-----4-----\n\n");

    printf("THE OUTPUT IS A MAP OF THE HOMES WHERE\n");
    printf("YOU ARE TO SEND PIZZAS.\n\n");
    printf("YOUR JOB IS TO GIVE A TRUCK DRIVER\n");
    printf("THE LOCATION OR COORDINATES OF THE\n");
    printf("HOME ORDERING THE PIZZA.\n\n");

ask_directions:
    printf("DO YOU NEED MORE DIRECTIONS? ");
    char a_str[256];
    if (!fgets(a_str, sizeof(a_str), stdin)) {
        return 0;
    }
    a_str[strcspn(a_str, "\r\n")] = '\0';

    if (strcmp(a_str, "YES") == 0) {
        printf("\nSOMEBODY WILL ASK FOR A PIZZA TO BE\n");
        printf("DELIVERED.  THEN A DELIVERY BOY WILL\n");
        printf("ASK YOU FOR THE LOCATION.\n");
        printf("     EXAMPLE:\n");
        printf("THIS IS J.  PLEASE SEND A PIZZA.\n");
        printf("DRIVER TO %s.  WHERE DOES J LIVE?\n", n_str);
        printf("YOUR ANSWER WOULD BE 2,3\n\n");
        
        printf("UNDERSTAND? ");
        if (!fgets(a_str, sizeof(a_str), stdin)) {
            return 0;
        }
        a_str[strcspn(a_str, "\r\n")] = '\0';
        if (strcmp(a_str, "YES") == 0) {
            printf("GOOD.  YOU ARE NOW READY TO START TAKING ORDERS.\n\n");
            printf("GOOD LUCK!!\n\n");
        } else {
            printf("THIS JOB IS DEFINITELY TOO DIFFICULT FOR YOU. THANKS ANYWAY\n");
            return 0;
        }
    } else if (strcmp(a_str, "NO") == 0) {
        // Proceed to game
    } else {
        printf("'YES' OR 'NO' PLEASE, NOW THEN,\n");
        goto ask_directions;
    }

restart_game:
    for (int i = 1; i <= 5; i++) {
        // Select a random home (0 to 15)
        int s = (int)(gw_rnd() * 16);
        
        printf("\nHELLO %s'S PIZZA.  THIS IS %s.  PLEASE SEND A PIZZA.\n", n_str, s_str[s]);
        
    ask_location:
        printf("  DRIVER TO %s:  WHERE DOES %s LIVE? ", n_str, s_str[s]);
        
        int a1 = 0, a2 = 0;
        char input_buf[256];
        if (fgets(input_buf, sizeof(input_buf), stdin)) {
            // Expect comma-separated values like "2,3", but tolerate spaces "2 3"
            if (sscanf(input_buf, "%d,%d", &a1, &a2) != 2) {
                if (sscanf(input_buf, "%d %d", &a1, &a2) != 2) {
                    goto ask_location;
                }
            }
        } else {
            return 0; // EOF encountered
        }
        
        // Bounds checking to prevent out-of-bounds array access
        if (a1 < 1 || a1 > 4 || a2 < 1 || a2 > 4) {
            printf("INVALID COORDINATES. (Must be 1-4)\n");
            goto ask_location;
        }
        
        // Convert (x, y) into flat index
        int t = (a1 - 1) + (a2 - 1) * 4;
        
        if (t != s) {
            printf("THIS IS %s.  I DID NOT ORDER A PIZZA.\n", s_str[t]);
            printf("I LIVE AT %d,%d\n", a1, a2);
            goto ask_location;
        }
        
        printf("HELLO %s.  THIS IS %s, THANKS FOR THE PIZZA.\n", n_str, s_str[s]);
    }

    printf("\nDO YOU WANT TO DELIVER MORE PIZZAS? ");
    if (fgets(a_str, sizeof(a_str), stdin)) {
        a_str[strcspn(a_str, "\r\n")] = '\0';
        if (strcmp(a_str, "YES") == 0) {
            goto restart_game;
        }
    }

    printf("\nO.K. %s, SEE YOU LATER!\n\n", n_str);

    return 0;
}
