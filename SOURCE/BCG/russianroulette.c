// russianroulette.c
// A C17 translation of the GW-BASIC classic RUSSIAN ROULETTE.
// A simple game of chance using probabilities and loops.

#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include "compat.h"

int main(void) {
    gw_randomize();
    gw_cls();
    
    // Title headers
    printf("                            RUSSIAN ROULETTE\n");
    printf("               CREATIVE COMPUTING  MORRISTOWN, NEW JERSEY\n\n\n\n");
    
    printf("THIS IS A GAME OF >>>>>>>>>>RUSSIAN ROULETTE.\n");

label_10:
    printf("\nHERE IS A REVOLVER.\n");
    
label_20:
    printf("TYPE '1' TO SPIN CHAMBER AND PULL TRIGGER.\n");
    printf("TYPE '2' TO GIVE UP.\n");
    printf("GO? ");
    
    int n = 0; // Number of successful pulls
    
label_30:
    {
        int i = 0;
        if (scanf("%d", &i) != 1) {
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF);
            printf("GO? ");
            goto label_30;
        }
        
        // Player gives up
        if (i == 2) {
            printf("     CHICKEN!!!!!\n");
            goto label_72;
        }
        
        n++;
        // 1/6 chance of dying is approx 0.166667
        // In BASIC: RND > 0.833333
        if (gw_rnd() > 0.833333f) {
            printf("     BANG!!!!!   YOU'RE DEAD!\n");
            printf("CONDOLENCES WILL BE SENT TO YOUR RELATIVES.\n");
label_72:
            printf("\n\n\n");
            printf("...NEXT VICTIM...\n");
            goto label_20;
        }
        
        // Survived 10 rounds
        if (n > 10) {
            printf("YOU WIN!!!!!\n");
            printf("LET SOMEONE ELSE BLOW HIS BRAINS OUT.\n");
            goto label_10;
        }
        
        printf("- CLICK -\n\n");
        printf("GO? ");
        goto label_30;
    }
    
    return 0;
}
