#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <stdbool.h>
#include "compat.h"

int main(void) {
    /* Print header information */
    printf("%33sCHANGE\n", "");
    printf("%15sCREATIVE COMPUTING  MORRISTOWN, NEW JERSEY\n", "");
    printf("\n\n\n");
    printf("I, YOUR FRIENDLY MICROCOMPUTER, WILL DETERMINE\n");
    printf("THE CORRECT CHANGE FOR ITEMS COSTING UP TO $100.\n\n\n");

    /* Infinite loop for the cash register program */
    while (true) {
        float a = 0.0f; /* Cost of item */
        float p = 0.0f; /* Amount of payment */

        /* Prompt for cost of item */
        printf("COST OF ITEM? ");
        fflush(stdout);
        if (scanf("%f", &a) != 1) {
            break; /* Exit if input fails (e.g., EOF) */
        }

        /* Prompt for amount of payment */
        printf("AMOUNT OF PAYMENT? ");
        fflush(stdout);
        if (scanf("%f", &p) != 1) {
            break;
        }

        float c = p - a;
        float m = c;

        /* Check if payment is exact */
        if (fabs(c) < 0.005f) {
            printf("CORRECT AMOUNT, THANK YOU.\n\n\n");
            continue; /* Equivalent to GOTO 400 */
        }

        /* Check if payment is insufficient */
        if (c < 0.0f) {
            printf("SORRY, YOU HAVE SHORT-CHANGED ME $%.2f\n", a - p);
            continue; /* Equivalent to GOTO 10 */
        }

        /* Calculate change */
        printf("YOUR CHANGE, $%.2f\n", c);

        int d = (int)(c / 10.0f);
        if (d != 0) {
            printf("%d TEN DOLLAR BILL(S)\n", d);
        }
        
        c = m - (d * 10);
        int e = (int)(c / 5.0f);
        if (e != 0) {
            printf("%d FIVE DOLLARS BILL(S)\n", e);
        }
        
        c = m - (d * 10 + e * 5);
        int f = (int)c;
        if (f != 0) {
            printf("%d ONE DOLLAR BILL(S)\n", f);
        }
        
        /* Transition to cents */
        c = m - (d * 10 + e * 5 + f);
        c = c * 100.0f;
        float n = c;
        
        int g = (int)(c / 50.0f);
        if (g != 0) {
            printf("%d ONE HALF DOLLAR(S)\n", g);
        }
        
        c = n - (g * 50);
        int h = (int)(c / 25.0f);
        if (h != 0) {
            printf("%d QUARTER(S)\n", h);
        }
        
        c = n - (g * 50 + h * 25);
        int i = (int)(c / 10.0f);
        if (i != 0) {
            printf("%d DIME(S)\n", i);
        }
        
        c = n - (g * 50 + h * 25 + i * 10);
        int j = (int)(c / 5.0f);
        if (j != 0) {
            printf("%d NICKEL(S)\n", j);
        }
        
        c = n - (g * 50 + h * 25 + i * 10 + j * 5);
        
        /* Round to the nearest penny */
        int k = (int)(c + 0.5f);
        if (k != 0) {
            printf("%d PENNY(S)\n", k);
        }
        
        printf("THANK YOU, COME AGAIN.\n\n\n");
    }

    return 0;
}
