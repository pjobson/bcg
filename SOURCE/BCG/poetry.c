#include <stdio.h>
#include <stdlib.h>
#include "compat.h"

/*
 * POETRY
 *
 * This program generates infinite random poetry based on fragments
 * from Edgar Allan Poe's "The Raven".
 *
 * C17 translation notes:
 * - Uses `goto` with labels to accurately and cleanly model the
 *   various `ON ... GOTO` computed branches from the original BASIC.
 * - Adds a check for `gw_inkey()` to let the user cleanly escape
 *   the infinite generation loop by pressing 'Q' or ESC.
 */

int main(void) {
    gw_randomize();

    printf("                              POETRY\n");
    printf("               CREATIVE COMPUTING  MORRISTOWN, NEW JERSEY\n\n\n\n");

    // Initialize state variables
    int i = 0, j = 0, k = 0, u = 0;

    // We emulate the global BASIC execution flow within an infinite loop
    while (1) {
        // Check for user exit (since original program loops forever)
        int key = gw_inkey();
        if (key == 27 || key == 'q' || key == 'Q') {
            break;
        }

        // The main branching based on J (corresponds to line 240)
    do_j:
        switch(j) {
            case 1: goto do_90;
            case 2: goto do_110;
            case 3: goto do_120;
            case 4: goto do_130;
            case 5: goto do_250;
            default: goto do_90; // When J=0 initially, it falls through to 90
        }

    do_90:
        switch(i) {
            case 1: printf("MIDNIGHT DREARY"); break;
            case 2: printf("FIERY EYES"); break;
            case 3: printf("BIRD OR FIEND"); break;
            case 4: printf("THING OF EVIL"); break;
            case 5: printf("PROPHET"); break;
            default: printf("MIDNIGHT DREARY"); break; // I=0 fallthrough
        }
        goto do_210;

    do_110:
        switch(i) {
            case 1: printf("BEGUILING ME"); u = 2; break;
            case 2: printf("THRILLED ME"); break;
            case 3: printf("STILL SITTING...."); goto do_212;
            case 4: printf("NEVER FLITTING"); u = 2; break;
            case 5: printf("BURNED"); break;
            default: break;
        }
        goto do_210;

    do_120:
        switch(i) {
            case 1: printf("AND MY SOUL"); break;
            case 2: printf("DARKNESS THERE"); break;
            case 3: printf("SHALL BE LIFTED"); break;
            case 4: printf("QUOTH THE RAVEN"); break;
            case 5: 
                if (u == 0) goto do_210;
                printf("SIGN OF PARTING"); 
                break;
            default: break;
        }
        goto do_210;

    do_130:
        switch(i) {
            case 1: printf("NOTHING MORE"); break;
            case 2: printf("YET AGAIN"); break;
            case 3: printf("SLOWLY CREEPING"); break;
            case 4: printf("...EVERMORE"); break;
            case 5: printf("NEVERMORE"); break;
            default: break;
        }
        goto do_210;

    do_250:
        j = 0;
        printf("\n");
        if (k > 20) {
            printf("\n");
            u = 0;
            k = 0;
            goto do_110;
        } else {
            goto do_215;
        }

    do_210:
        if (u == 0 || gw_rnd() > 0.19) {
            goto do_212;
        }
        printf(",");
        u = 2;

    do_212:
        if (gw_rnd() > 0.65) {
            printf("\n");
            u = 0;
        } else {
            printf(" ");
            u = u + 1;
        }

    do_215:
        // Compute new I based on formula INT(INT(10*RND(1))/2)+1
        // giving values from 1 to 5
        i = (int)((int)(10.0 * gw_rnd()) / 2.0) + 1;
        j = j + 1;
        k = k + 1;

        if (u > 0 || (j % 2) != 0) {
            // No action
        } else {
            printf("     ");
        }

        goto do_j;
    }

    return 0;
}
