#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "compat.h"

/*
 * ============================================================================
 * TARGET - C17 Translation
 * ============================================================================
 * A 3D target shooting game.
 * Uses <math.h> for sin, cos, and sqrt functions.
 * In C, we replace the GOTO loop with standard 'while' loops.
 * ============================================================================
 */

int main(void) {
    gw_randomize();

    printf("                                 TARGET\n");
    printf("               CREATIVE COMPUTING  MORRISTOWN, NEW JERSEY\n\n\n\n");

    double r1 = 57.296; // conversion factor radians to degrees (approx)
    double p = 3.14159;

    printf("YOU ARE THE WEAPONS OFFICER ON THE STARSHIP ENTERPRISE\n");
    printf("AND THIS IS A TEST TO SEE HOW ACCURATE A SHOT YOU\n");
    printf("ARE IN A THREE-DIMENSIONAL RANGE.  YOU WILL BE TOLD\n");
    printf("THE RADIAN OFFSET FOR THE X AND Z AXES, THE LOCATION\n");
    printf("OF THE TARGET IN THREE DIMENSIONAL RECTANGULAR COORDINATES,\n");
    printf("THE APPROXIMATE NUMBER OF DEGREES FROM THE X AND Z\n");
    printf("AXES, AND THE APPROXIMATE DISTANCE TO THE TARGET.\n");
    printf("YOU WILL THEN PROCEEED TO SHOOT AT THE TARGET UNTIL IT IS\n");
    printf("DESTROYED!\n\nGOOD LUCK!!\n\n\n");

    while (1) {
        int shot_count = 1;
        double a = gw_rnd() * 2 * p;
        double b = gw_rnd() * 2 * p;
        
        printf("RADIANS FROM X AXIS = %g   FROM Z AXIS = %g\n", a, b);
        
        double p1 = 100000 * gw_rnd() + gw_rnd();
        double x = sin(b) * cos(a) * p1;
        double y = sin(b) * sin(a) * p1;
        double z = cos(b) * p1;

        printf("TARGET SIGHTED: APPROXIMATE COORDINATES:  X=%g  Y=%g  Z=%g\n", x, y, z);
        
        while (1) {
            shot_count++;
            double p3;
            // The logic refines the estimated distance on subsequent shots
            if (shot_count == 2) {
                p3 = (int)(p1 * 0.05) * 20;
            } else if (shot_count == 3) {
                p3 = (int)(p1 * 0.1) * 10;
            } else if (shot_count == 4) {
                p3 = (int)(p1 * 0.5) * 2;
            } else if (shot_count == 5) {
                p3 = (int)(p1);
            } else {
                p3 = p1; // Exact distance after 5th shot
            }
            
            printf("     ESTIMATED DISTANCE: %g\n\n", p3);
            printf("INPUT ANGLE DEVIATION FROM X, DEVIATION FROM Z, DISTANCE? ");
            
            double a1, b1, p2;
            if (scanf("%lf,%lf,%lf", &a1, &b1, &p2) != 3) {
                // If comma separated fails, try space separated
                scanf("%lf %lf", &b1, &p2); 
            }
            
            printf("\n");
            
            if (p2 < 20) {
                printf("YOU BLEW YOURSELF UP!!\n");
                break;
            }
            
            a1 = a1 / r1; // convert back to radians
            b1 = b1 / r1;
            
            printf("RADIANS FROM X AXIS = %g  FROM Z AXIS = %g\n", a1, b1);
            
            double x1 = p2 * sin(b1) * cos(a1);
            double y1 = p2 * sin(b1) * sin(a1);
            double z1 = p2 * cos(b1);
            
            double d = sqrt(pow(x1 - x, 2) + pow(y1 - y, 2) + pow(z1 - z, 2));
            
            if (d <= 20) {
                printf("\n * * * HIT * * *   TARGET IS NON-FUNCTIONAL\n\n");
                printf("DISTANCE OF EXPLOSION FROM TARGET WAS %g KILOMETERS.\n", d);
                printf("\nMISSION ACCOMPLISHED IN %d SHOTS.\n", shot_count - 1);
                break;
            }
            
            double x2 = x1 - x;
            double y2 = y1 - y;
            double z2 = z1 - z;
            
            if (x2 >= 0) {
                printf("SHOT IN FRONT OF TARGET %g KILOMETERS.\n", x2);
            } else {
                printf("SHOT BEHIND TARGET %g KILOMETERS.\n", -x2);
            }
            
            if (y2 >= 0) {
                printf("SHOT TO LEFT OF TARGET %g KILOMETERS.\n", y2);
            } else {
                printf("SHOT TO RIGHT OF TARGET %g KILOMETERS.\n", -y2);
            }
            
            if (z2 >= 0) {
                printf("SHOT ABOVE TARGET %g KILOMETERS.\n", z2);
            } else {
                printf("SHOT BELOW TARGET %g KILOMETERS.\n", -z2);
            }
            
            printf("APPROX POSITION OF EXPLOSION:  X=%g   Y=%g   Z=%g\n", x1, y1, z1);
            printf("     DISTANCE FROM TARGET = %g\n\n\n\n", d);
        }
        
        printf("\n\n\n\n\nNEXT TARGET...\n\n");
    }

    return 0;
}
