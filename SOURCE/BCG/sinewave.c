// sinewave.c
// A C17 translation of the GW-BASIC classic SINE WAVE.
// Demonstrates simple use of the math library.

#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "compat.h"

int main(void) {
    gw_randomize();
    gw_cls();

    // Print headers
    printf("                              SINE WAVE\n");
    printf("               CREATIVE COMPUTING  MORRISTOWN, NEW JERSEY\n\n\n\n\n\n");

    int b = 0;

    // Loop from 0 to 40 with a step of 0.25
    for (double t = 0; t <= 40; t += 0.25) {
        // Calculate the sine wave amplitude offset
        int a = (int)floor(26 + 25 * sin(t));
        
        // Print leading spaces to simulate TAB(A)
        // GW-BASIC TAB is typically 1-indexed, so we print a-1 spaces.
        for (int i = 0; i < a - 1; i++) {
            printf(" ");
        }

        // Alternate text printing
        if (b == 0) {
            printf("CREATIVE\n");
            b = 1;
        } else {
            printf("COMPUTING\n");
            b = 0;
        }
    }

    return 0;
}
