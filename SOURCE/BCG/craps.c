#include <stdio.h>
#include <stdlib.h>
#include "compat.h"

int main(void) {
    /* Print intro header */
    printf("%32sCRAPS\n", "");
    printf("%14sCREATIVE COMPUTING  MORRISTOWN, NEW JERSEY\n", "");
    printf("\n\n\n");
    
    float R = 0.0f;
    printf("2,3,12 ARE LOSERS; 4,5,6,8,9,10 ARE POINTS; 7,11 ARE NATURAL WINNERS.\n");
    
    int T = 1;
    printf("PICK A NUMBER AND INPUT TO ROLL DICE? ");
    fflush(stdout);
    
    int Z = 0;
    if (scanf("%d", &Z) != 1) return 0;
    
    /* Seed pseudo-random via mimicking the original BASIC loop */
    gw_randomize();
L_24:
    gw_rnd();
    T = T + 1;
    if (T <= Z) goto L_24;
    
L_27:
    printf("INPUT THE AMOUNT OF YOUR WAGER.? ");
    fflush(stdout);
    float F = 0.0f;
    if (scanf("%f", &F) != 1) return 0;
    
    printf("I WILL NOW THROW THE DICE\n");
    
    int E, S, X, H, Q, O;
    
L_40:
    E = (int)(7.0f * gw_rnd());
    S = (int)(7.0f * gw_rnd());
    X = E + S;
    
    if (X == 7) goto L_180;
    if (X == 11) goto L_180;
    if (X == 1) goto L_40;
    if (X == 2) goto L_195;
    if (X == 0) goto L_40;
    
    /* Line 70 (IF X=2 THEN 200) is unreachable due to line 62 but preserved in spirit */
    if (X == 2) goto L_200;
    if (X == 3) goto L_200;
    if (X == 12) goto L_200;
    
    if (X == 5) goto L_220;
    if (X == 6) goto L_220;
    if (X == 8) goto L_220;
    if (X == 9) goto L_220;
    if (X == 10) goto L_220;
    if (X == 4) goto L_220;
    
    /* Fallback if X is none of the above (should not happen) */
    goto L_220;
    
L_180:
    printf("%d - NATURAL....A WINNER!!!!\n", X);
    printf("%d PAYS EVEN MONEY, YOU WIN %g DOLLARS\n", X, F);
    goto L_210;
    
L_195:
    printf("%d - SNAKE EYES....YOU LOSE.\n", X);
    printf("YOU LOSE %g DOLLARS.\n", F);
    F = 0.0f - F;
    goto L_210;
    
L_200:
    printf("%d - CRAPS...YOU LOSE.\n", X);
    printf("YOU LOSE %g DOLLARS.\n", F);
    F = 0.0f - F;
    
L_210:
    R = R + F;
    goto L_320;
    
L_220:
    printf("%d IS THE POINT. I WILL ROLL AGAIN\n", X);
L_230:
    H = (int)(7.0f * gw_rnd());
    Q = (int)(7.0f * gw_rnd());
    O = H + Q;
    
    if (O == 1) goto L_230;
    if (O == 7) goto L_290;
    if (O == 0) goto L_230;
    if (O == X) goto L_310;
    
    printf("%d - NO POINT. I WILL ROLL AGAIN\n", O);
    goto L_230;
    
L_290:
    printf("%d - CRAPS. YOU LOSE.\n", O);
    printf("YOU LOSE $%g\n", F);
    F = 0.0f - F;
    goto L_210;
    
L_310:
    printf("%d - A WINNER.........CONGRATS!!!!!!!!\n", X);
    printf("%d AT 2 TO 1 ODDS PAYS YOU...LET ME SEE...%g DOLLARS\n", X, 2.0f * F);
    F = 2.0f * F;
    goto L_210;
    
L_320:
    printf(" IF YOU WANT TO PLAY AGAIN PRINT 5 IF NOT PRINT 2? ");
    fflush(stdout);
    int M = 0;
    if (scanf("%d", &M) != 1) return 0;
    
    if (R < 0) goto L_334;
    if (R > 0) goto L_336;
    if (R == 0) goto L_338;
    
L_334:
    printf("YOU ARE NOW UNDER $%g\n", -R);
    goto L_340;
    
L_336:
    printf("YOU ARE NOW AHEAD $%g\n", R);
    goto L_340;
    
L_338:
    printf("YOU ARE NOW EVEN AT 0\n");
    
L_340:
    if (M == 5) goto L_27;
    
    if (R < 0) goto L_350;
    if (R > 0) goto L_353;
    if (R == 0) goto L_355;
    
L_350:
    printf("TOO BAD, YOU ARE IN THE HOLE. COME AGAIN.\n");
    goto L_360;
    
L_353:
    printf("CONGRATULATIONS---YOU CAME OUT A WINNER. COME AGAIN!\n");
    goto L_360;
    
L_355:
    printf("CONGRATULATIONS---YOU CAME OUT EVEN, NOT BAD FOR AN AMATEUR\n");
    
L_360:
    return 0;
}
