#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "compat.h"

/*
 * ============================================================================
 * TIC TAC TOE 1 - C17 Translation
 * ============================================================================
 * An extremely simple deterministic Tic-Tac-Toe AI where the computer moves
 * first and always starts in the center (9).
 * The logic is based on absolute responses to the player's moves, mapped on a 
 * 1-8 ring around the center.
 * ============================================================================
 */

/* Modulo function as defined in BASIC: FNM(X) = X - 8*INT((X-1)/8) */
int FNM(int x) {
    int res = x - 8 * ((x - 1) / 8);
    /* In C, integer division truncates towards zero. For positive X this is fine. 
       Since X here will always be positive in normal gameplay, this is safe. */
    if (res <= 0) res += 8;
    return res;
}

int main(void) {
    gw_cls();
    
    printf("                              TIC TAC TOE\n");
    printf("               CREATIVE COMPUTING  MORRISTOWN, NEW JERSEY\n\n\n\n");
    
    printf("THE GAME BOARD IS NUMBERED:\n\n");
    printf("1  2  3\n");
    printf("8  9  4\n");
    printf("7  6  5\n\n");
    
    while (1) {
        printf("\n\n");
        
        int m;
        int a = 9;
        m = a;
        
        printf("COMPUTER MOVES %d\n", m);
        
        printf("YOUR MOVE? ");
        int p;
        if (scanf("%d", &p) != 1) break;
        m = p;
        
        int b = FNM(p + 1);
        m = b;
        
        printf("COMPUTER MOVES %d\n", m);
        
        printf("YOUR MOVE? ");
        int q;
        if (scanf("%d", &q) != 1) break;
        m = q;
        
        if (q == FNM(b + 4)) {
            int c = FNM(b + 2);
            m = c;
            
            printf("COMPUTER MOVES %d\n", m);
            
            printf("YOUR MOVE? ");
            int r;
            if (scanf("%d", &r) != 1) break;
            m = r;
            
            if (r == FNM(c + 4)) {
                if (p % 2 != 0) { // p / 2 <> INT(p / 2)
                    int d = FNM(c + 3);
                    m = d;
                    
                    printf("COMPUTER MOVES %d\n", m);
                    
                    printf("YOUR MOVE? ");
                    int s;
                    if (scanf("%d", &s) != 1) break;
                    m = s;
                    
                    if (s == FNM(d + 4)) {
                        int e = FNM(d + 6);
                        m = e;
                        printf("COMPUTER MOVES %d\n", m);
                        printf("THE GAME IS A DRAW.\n");
                        continue;
                    } else {
                        int e = FNM(d + 4);
                        m = e;
                        printf("COMPUTER MOVES %d\n", m);
                        printf("AND WINS ********\n");
                        continue;
                    }
                } else {
                    int d = FNM(c + 7);
                    m = d;
                    printf("COMPUTER MOVES %d\n", m);
                    printf("AND WINS ********\n");
                    continue;
                }
            } else {
                int d = FNM(c + 4);
                m = d;
                printf("COMPUTER MOVES %d\n", m);
                printf("AND WINS ********\n");
                continue;
            }
        } else {
            int c = FNM(b + 4);
            m = c;
            printf("COMPUTER MOVES %d\n", m);
            printf("AND WINS ********\n");
            continue;
        }
    }

    return 0;
}
