#include <stdio.h>
#include <stdlib.h>
#include "compat.h"

int main(void) {
    gw_randomize();
    printf("%33sBOMBARDMENT\n", "");
    printf("%15sCREATIVE COMPUTING  MORRISTOWN, NEW JERSEY\n", "");
    printf("\n\n\n");
    
    printf("YOU ARE ON A BATTLEFIELD WITH 4 PLATOONS AND YOU\n");
    printf("HAVE 25 OUTPOSTS AVAILABLE WHERE THEY MAY BE PLACED.\n");
    printf("YOU CAN ONLY PLACE ONE PLATOON AT ANY ONE OUTPOST.\n");
    printf("THE COMPUTER DOES THE SAME WITH ITS FOUR PLATOONS.\n\n");
    printf("THE OBJECT OF THE GAME IS TO FIRE MISSLES AT THE\n");
    printf("OUTPOSTS OF THE COMPUTER.  IT WILL DO THE SAME TO YOU.\n");
    printf("THE ONE WHO DESTROYS ALL FOUR OF THE ENEMY'S PLATOONS\n");
    printf("FIRST IS THE WINNER.\n\n");
    printf("GOOD LUCK... AND TELL US WHERE YOU WANT THE BODIES SENT!\n\n");
    printf("TEAR OFF MATRIX AND USE IT TO CHECK OFF THE NUMBERS.\n");
    for (int R = 1; R <= 5; R++) {
        printf("\n");
    }
    int M_arr[101] = {0};
    for (int R = 1; R <= 5; R++) {
        int I = (R - 1) * 5 + 1;
        printf("%d\t%d\t%d\t%d\t%d\n", I, I + 1, I + 2, I + 3, I + 4);
    }
    for (int R = 1; R <= 10; R++) {
        printf("\n");
    }
    
    int C, D, E, F;
L380:
    C = (int)(gw_rnd() * 25) + 1;
L390:
    D = (int)(gw_rnd() * 25) + 1;
L400:
    E = (int)(gw_rnd() * 25) + 1;
L410:
    F = (int)(gw_rnd() * 25) + 1;
    
    if (C == D) goto L390;
    if (C == E) goto L400;
    if (C == F) goto L410;
    if (D == E) goto L400;
    if (D == F) goto L410;
    if (E == F) goto L410;
    
    int G, H, K, L;
    printf("WHAT ARE YOUR FOUR POSITIONS?");
    char input[256];
    if (fgets(input, sizeof(input), stdin)) {
        sscanf(input, "%d,%d,%d,%d", &G, &H, &K, &L);
    }
    printf("\n");
    
    int Q = 0; // computer destroyed
    int Z = 0; // user destroyed
    int P = 0;
    int X = 0;
    int M = 0;
    int Y = 0;

L500:
    printf("WHERE DO YOU WISH TO FIRE YOUR MISSLE?");
    if (fgets(input, sizeof(input), stdin)) {
        sscanf(input, "%d", &Y);
    }
    if (Y == C || Y == D || Y == E || Y == F) {
        goto L710;
    }
    
L630:
    printf("HA, HA YOU MISSED. MY TURN NOW:\n\n\n");

L570:
    M = (int)(gw_rnd() * 25) + 1;
L1160:
    P = P + 1;
    int N = P - 1;
    for (int T = 1; T <= N; T++) {
        if (M == M_arr[T]) {
            P = P - 1; // Backtrack P since it increments before retry in basic
            goto L570;
        }
    }
    X = M;
    M_arr[P] = M;
    
L580:
    if (X == G || X == H || X == L || X == K) {
        goto L920;
    }
    
L670:
    printf("I MISSED YOU, YOU DIRTY RAT. I PICKED %d. YOUR TURN:\n\n\n", M);
    goto L500;
    
L710:
    Q = Q + 1;
    if (Q == 4) goto L890;
    printf("YOU GOT ONE OF MY OUTPOSTS!\n");
    if (Q == 1) printf("ONE DOWN, THREE TO GO.\n");
    else if (Q == 2) printf("TWO DOWN, TWO TO GO.\n");
    else if (Q == 3) printf("THREE DOWN, ONE TO GO.\n");
    printf("\n\n");
    goto L570;
    
L890:
    printf("YOU GOT ME, I'M GOING FAST. BUT I'LL GET YOU WHEN\n");
    printf("MY TRANSISTO&S RECUP%%RA*E!\n");
    goto L1235;
    
L920:
    Z = Z + 1;
    if (Z == 4) goto L1110;
    printf("I GOT YOU. IT WON'T BE LONG NOW. POST %d WAS HIT.\n", X);
    if (Z == 1) printf("YOU HAVE ONLY THREE OUTPOSTS LEFT.\n");
    else if (Z == 2) printf("YOU HAVE ONLY TWO OUTPOSTS LEFT.\n");
    else if (Z == 3) printf("YOU HAVE ONLY ONE OUTPOST LEFT.\n");
    printf("\n\n");
    goto L500;
    
L1110:
    printf("YOU'RE DEAD. YOUR LAST OUTPOST WAS AT %d. HA, HA, HA.\n", X);
    printf("BETTER LUCK NEXT TIME.\n");
    
L1235:
    return 0;
}
