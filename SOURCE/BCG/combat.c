#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "compat.h"

int main(void) {
    printf("%32sCOMBAT\n", "");
    printf("%14sCREATIVE COMPUTING  MORRISTOWN, NEW JERSEY\n", "");
    printf("\n\n\n");
    printf("I AM AT WAR WITH YOU.\nWE HAVE 72000 SOLDIERS APIECE.\n\n");
    
    double A, B, C;
    double D, E, F_var;
    
L_5:
    printf("DISTRIBUTE YOUR FORCES.\n");
    printf("%-15s%-15s\n", "ME", "YOU");
    printf("%-15s%-15d ", "ARMY", 30000);
    fflush(stdout);
    if (scanf("%lf", &A) != 1) return 0;
    
    printf("%-15s%-15d ", "NAVY", 20000);
    fflush(stdout);
    if (scanf("%lf", &B) != 1) return 0;
    
    printf("%-15s%-15d ", "A. F.", 22000);
    fflush(stdout);
    if (scanf("%lf", &C) != 1) return 0;
    
    if (A + B + C > 72000) goto L_5;
    
    D = 30000;
    E = 20000;
    F_var = 22000;
    
    printf("YOU ATTACK FIRST. TYPE (1) FOR ARMY; (2) FOR NAVY;\n");
    printf("AND (3) FOR AIR FORCE.\n");
    fflush(stdout);
    
    int Y;
    if (scanf("%d", &Y) != 1) return 0;
    
L_20:
    printf("HOW MANY MEN? ");
    fflush(stdout);
    double X;
    if (scanf("%lf", &X) != 1) return 0;
    
    if (X < 0) goto L_20;
    
    if (Y == 1) goto L_100;
    if (Y == 2) goto L_200;
    if (Y == 3) goto L_300;
    
    /* Fallback if Y is invalid */
    return 0;
    
L_100:
    if (X > A) goto L_20;
    if (X < A / 3.0) goto L_120;
    if (X < 2.0 * A / 3.0) goto L_150;
    goto L_270;
    
L_120:
    printf("YOU LOST %g MEN FROM YOUR ARMY.\n", X);
    A = floor(A - X);
    goto L_500;
    
L_150:
    printf("YOU LOST %g MEN, BUT I LOST %g\n", floor(X / 3.0), floor(2.0 * D / 3.0));
    A = floor(A - X / 3.0);
    D = 0;
    goto L_500;
    
L_200:
    if (X > B) goto L_20;
    if (X < E / 3.0) goto L_230;
    if (X < 2.0 * E / 3.0) goto L_250;
    goto L_270;
    
L_230:
    printf("YOUR ATTACK WAS STOPPED!\n");
    B = floor(B - X);
    goto L_500;
    
L_250:
    printf("YOU DESTROYED %g OF MY ARMY.\n", floor(2.0 * E / 3.0));
    E = floor(E / 3.0);
    goto L_500;
    
L_270:
    printf("YOU SUNK ONE OF MY PATROL BOATS, BUT I WIPED OUT TWO\n");
    printf("OF YOUR AIR FORCE BASES AND 3 ARMY BASES.\n");
    A = floor(A / 3.0);
    C = floor(C / 3.0);
    E = floor(2.0 * E / 3.0);
    goto L_500;
    
L_300:
    if (X > C) goto L_20;
    if (X < C / 3.0) goto L_350;
    if (X < 2.0 * C / 3.0) goto L_370;
    goto L_380;
    
L_350:
    printf("YOUR ATTACK WAS WIPED OUT.\n");
    C = floor(C - X);
    goto L_500;
    
L_370:
    printf("WE HAD A DOGFIGHT. YOU WON - AND FINISHED YOUR MISSION.\n");
    D = floor(2.0 * D / 3.0);
    E = floor(E / 3.0);
    F_var = floor(F_var / 3.0);
    goto L_500;
    
L_380:
    printf("YOU WIPED OUT ONE OF MY ARMY PATROLS, BUT I DESTROYED\n");
    printf("TWO NAVY BASES AND BOMBED THREE ARMY BASES.\n");
    A = floor(A / 4.0);
    B = floor(B / 3.0);
    D = floor(2.0 * D / 3.0);
    
L_500:
    printf("\n");
    printf("%-15s%-15s\n", "YOU", "ME");
    printf("ARMY           %-14g %g\n", A, D);
    printf("NAVY           %-14g %g\n", B, E);
    printf("A. F.          %-14g %g\n", C, F_var);
    
    printf("WHAT IS YOUR NEXT MOVE?\n");
    printf("ARMY=1  NAVY=2  AIR FORCE=3\n");
    fflush(stdout);
    
    int G;
    if (scanf("%d", &G) != 1) return 0;
    
L_1030:
    printf("HOW MANY MEN? ");
    fflush(stdout);
    double T;
    if (scanf("%lf", &T) != 1) return 0;
    if (T < 0) goto L_1030;
    
    if (G == 1) goto L_1600;
    if (G == 2) goto L_1700;
    if (G == 3) goto L_1800;
    
    return 0;
    
L_1600:
    if (T > A) goto L_1030;
    if (T < D / 2.0) goto L_1630;
    printf("YOU DESTROYED MY ARMY!\n");
    D = 0;
    goto L_2000;
    
L_1630:
    printf("I WIPED OUT YOUR ATTACK!\n");
    A = A - T;
    goto L_2000;
    
L_1700:
    if (T > B) goto L_1030;
    if (T < E / 2.0) goto L_1750;
    goto L_1770;
    
L_1750:
    printf("I SUNK TWO OF YOUR BATTLESHIPS, AND MY AIR FORCE\n");
    printf("WIPED OUT YOUR UNGAURDED CAPITOL.\n");
    A = A / 4.0;
    B = B / 2.0;
    goto L_2000;
    
L_1770:
    printf("YOUR NAVY SHOT DOWN THREE OF MY XIII PLANES,\n");
    printf("AND SUNK THREE BATTLESHIPS.\n");
    F_var = 2.0 * F_var / 3.0;
    E = E / 2.0;
    goto L_2000;
    
L_1800:
    if (T > C) goto L_1030;
    if (T > F_var / 2.0) goto L_1830;
    goto L_1850;
    
L_1830:
    printf("MY NAVY AND AIR FORCE IN A COMBINED ATTACK LEFT\n");
    printf("YOUR COUNTRY IN SHAMBLES.\n");
    A = A / 3.0;
    B = B / 3.0;
    C = C / 3.0;
    goto L_2000;
    
L_1850:
    printf("ONE OF YOUR PLANES CRASHED INTO MY HOUSE. I AM DEAD.\n");
    printf("MY COUNTRY FELL APART.\n");
    goto L_2010;
    
L_2000:
    printf("\nFROM THE RESULTS OF BOTH OF YOUR ATTACKS,\n");
    if (A + B + C > 1.5 * (D + E + F_var)) goto L_2010;
    if (A + B + C < (2.0 / 3.0) * (D + E + F_var)) goto L_2015;
    
    printf("THE TREATY OF PARIS CONCLUDED THAT WE TAKE OUR\n");
    printf("RESPECTIVE COUNTRIES AND LIVE IN PEACE.\n");
    goto L_2020;
    
L_2010:
    printf("YOU WON, OH! SHUCKS!!!!\n");
    goto L_2020;
    
L_2015:
    printf("YOU LOST-I CONQUERED YOUR COUNTRY.  IT SERVES YOU\n");
    printf("RIGHT FOR PLAYING THIS STUPID GAME!!!\n");
    
L_2020:
    return 0;
}
