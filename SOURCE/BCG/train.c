#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "compat.h"

/*
 * ============================================================================
 * TRAIN - C17 Translation
 * ============================================================================
 * A simple math word problem generator about time, speed, and distance.
 * Replaces the BASIC GOTO logic with a while loop.
 * ============================================================================
 */

int main(void) {
    gw_randomize();

    printf("                                 TRAIN\n");
    printf("               CREATIVE COMPUTING  MORRISTOWN, NEW JERSEY\n\n\n\n");
    printf("TIME - SPEED DISTANCE EXERCISE\n\n");

    while (1) {
        int c = (int)(25 * gw_rnd()) + 40;
        int d = (int)(15 * gw_rnd()) + 5;
        int t = (int)(19 * gw_rnd()) + 20;

        printf(" A CAR TRAVELING %d MPH CAN MAKE A CERTAIN TRIP IN\n", c);
        printf("%d HOURS LESS THAN A TRAIN TRAVELING AT %d MPH.\n", d, t);
        printf("HOW LONG DOES THE TRIP TAKE BY CAR? ");

        float a;
        if (scanf("%f", &a) != 1) {
            break;
        }

        float v = (float)(d * t) / (c - t);
        
        int e = (int)(fabs((v - a) * 100.0f / a) + 0.5f);

        if (e <= 5) {
            printf("GOOD! ANSWER WITHIN %d PERCENT.\n", e);
        } else {
            printf("SORRY.  YOU WERE OFF BY %d PERCENT.\n", e);
        }

        printf("CORRECT ANSWER IS %g HOURS.\n\n", v);
        
        char a_str[10];
        printf("ANOTHER PROBLEM (YES OR NO)? ");
        if (scanf("%9s", a_str) != 1) break;
        printf("\n");

        if (strcmp(a_str, "YES") != 0 && strcmp(a_str, "yes") != 0 && strcmp(a_str, "Y") != 0 && strcmp(a_str, "y") != 0) {
            break;
        }
    }

    return 0;
}
