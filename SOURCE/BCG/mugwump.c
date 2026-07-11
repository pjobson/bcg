#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "compat.h"

/*
 * C17 translation of mugwump.bas
 * 
 * In Mugwump, the player tries to find 4 targets on a 10x10 grid by 
 * entering coordinates. The program gives the Euclidean distance 
 * to each unfound target.
 */

int main(void) {
    int p[4][2];
    int t, m, n, i, j;
    double d;
    char line[64];

    gw_randomize();

    printf("                                 MUGWUMP\n");
    printf("               CREATIVE COMPUTING  MORRISTOWN, NEW JERSEY\n\n\n\n");
    
    printf("THE OBJECT OF THIS GAME IS TO FIND FOUR MUGWUMPS\n");
    printf("HIDDEN ON A 10 BY 10 GRID.  HOMEBASE IS POSITION 0,0.\n");
    printf("ANY GUESS YOU MAKE MUST BE TWO NUMBERS WITH EACH\n");
    printf("NUMBER BETWEEN 0 AND 9, INCLUSIVE.  FIRST NUMBER\n");
    printf("IS DISTANCE TO RIGHT OF HOMEBASE AND SECOND NUMBER\n");
    printf("IS DISTANCE ABOVE HOMEBASE.\n\n");
    printf("YOU GET 10 TRIES.  AFTER EACH TRY, I WILL TELL\n");
    printf("YOU HOW FAR YOU ARE FROM EACH MUGWUMP.\n\n");

label_240:
    // Generate new random positions for the 4 Mugwumps
    for (j = 0; j < 2; j++) {
        for (i = 0; i < 4; i++) {
            p[i][j] = (int)(10.0 * gw_rnd());
        }
    }
    
    t = 0;

label_260:
    t++;
    printf("\n\nTURN NO. %d -- WHAT IS YOUR GUESS? ", t);
    
    // Accept input as either comma-separated or space-separated
    if (!fgets(line, sizeof(line), stdin)) return 0;
    if (sscanf(line, "%d,%d", &m, &n) != 2) {
        if (sscanf(line, "%d %d", &m, &n) != 2) return 0;
    }

    for (i = 0; i < 4; i++) {
        if (p[i][0] == -1) continue; // Already found this one
        
        if (p[i][0] == m && p[i][1] == n) {
            p[i][0] = -1; // Mark as found
            printf("YOU HAVE FOUND MUGWUMP %d\n", i + 1);
        } else {
            // Calculate Euclidean distance
            d = sqrt(pow((double)(p[i][0] - m), 2.0) + pow((double)(p[i][1] - n), 2.0));
            // Truncate to one decimal place
            printf("YOU ARE %g UNITS FROM MUGWUMP %d\n", ((double)(int)(d * 10.0)) / 10.0, i + 1);
        }
    }
    
    // Check if all are found
    for (j = 0; j < 4; j++) {
        if (p[j][0] != -1) break;
    }
    
    if (j == 4) {
        printf("\nYOU GOT THEM ALL IN %d TURNS!\n", t);
        goto label_580;
    }
    
    if (t < 10) goto label_260;
    
    printf("\nSORRY, THAT'S 10 TRIES.  HERE IS WHERE THEY'RE HIDING:\n");
    for (i = 0; i < 4; i++) {
        if (p[i][0] != -1) {
            printf("MUGWUMP %d IS AT (%d,%d)\n", i + 1, p[i][0], p[i][1]);
        }
    }

label_580:
    printf("\nTHAT WAS FUN! LET'S PLAY AGAIN.......\n");
    printf("FOUR MORE MUGWUMPS ARE NOW IN HIDING.\n");
    goto label_240;

    return 0;
}
