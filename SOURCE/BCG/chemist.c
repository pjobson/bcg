#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <stdbool.h>
#include "compat.h"

int main(void) {
    /* Set up random seed */
    gw_randomize();

    /* Print header */
    printf("%33sCHEMIST\n", "");
    printf("%15sCREATIVE COMPUTING  MORRISTOWN, NEW JERSEY\n", "");
    printf("\n\n\n");
    printf("THE FICTITIOUS CHEMICAL KRYPTOCYANIC ACID CAN ONLY BE\n");
    printf("DILUTED BY THE RATIO OF 7 PARTS WATER TO 3 PARTS ACID.\n");
    printf("IF ANY OTHER RATIO IS ATTEMPTED, THE ACID BECOMES UNSTABLE\n");
    printf("AND SOON EXPLODES.  GIVEN THE AMOUNT OF ACID, YOU MUST\n");
    printf("DECIDE HOW MUCH WATER TO ADD FOR DILUTION.  IF YOU MISS\n");
    printf("YOU FACE THE CONSEQUENCES.\n\n");

    int lives_used = 0;

    while (true) {
        /* Generate random amount of acid between 0 and 49 */
        int a = (int)(gw_rnd() * 50);
        float w = 7.0f * a / 3.0f;
        float r = 0.0f;

        printf("%d LITERS OF KRYPTOCYANIC ACID.  HOW MUCH WATER? ", a);
        fflush(stdout);

        /* Read user input */
        char buf[256];
        if (!fgets(buf, sizeof(buf), stdin)) {
            break; /* Exit on EOF */
        }
        
        if (sscanf(buf, "%f", &r) != 1) {
            r = 0.0f; /* Default to 0 if input is invalid */
        }

        /* Calculate difference */
        float d = fabsf(w - r);

        /* Check if difference is greater than 5% of correct amount */
        if (d > w / 20.0f) {
            printf(" SIZZLE!  YOU HAVE JUST BEEN DESALINATED INTO A BLOB\n");
            printf(" OF QUIVERING PROTOPLASM!\n");
            
            lives_used++;
            
            if (lives_used == 9) {
                printf(" YOUR 9 LIVES ARE USED, BUT YOU WILL BE LONG REMEMBERED FOR\n");
                printf(" YOUR CONTRIBUTIONS TO THE FIELD OF COMIC BOOK CHEMISTRY.\n");
                break;
            } else {
                printf(" HOWEVER, YOU MAY TRY AGAIN WITH ANOTHER LIFE.\n\n");
            }
        } else {
            printf(" GOOD JOB! YOU MAY BREATHE NOW, BUT DON'T INHALE THE FUMES!\n\n");
        }
    }

    return 0;
}
