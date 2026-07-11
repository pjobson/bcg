#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "compat.h"

/*
 * ROCKET
 *
 * A classic Lunar Lander simulation game where you must carefully manage
 * thrust and fuel to achieve a safe landing velocity.
 *
 * C17 translation notes:
 * - Uses <math.h> for sqrt() and fabs().
 * - Floating point variables accurately track the descent trajectory.
 * - Simple text-based plotting is handled using custom spacing loops to
 *   emulate the GW-BASIC TAB() function.
 */

void clear_input(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

void print_tab(int spaces) {
    for (int i = 0; i < spaces; i++) {
        putchar(' ');
    }
}

int main(void) {
    gw_randomize();
    
    printf("                              ROCKET\n");
    printf("               CREATIVE COMPUTING  MORRISTOWN, NEW JERSEY\n\n\n\n");
    
    printf("LUNAR LANDING SIMULATION\n");
    printf("----- ------- ----------\n\n");
    
    printf("DO YOU WANT INSTRUCTIONS (YES OR NO)? ");
    char a_str[256];
    if (fgets(a_str, sizeof(a_str), stdin)) {
        a_str[strcspn(a_str, "\r\n")] = '\0';
        if (strcmp(a_str, "NO") != 0 && strcmp(a_str, "no") != 0) {
            printf("\nYOU ARE LANDING ON THE MOON AND AND HAVE TAKEN OVER MANUAL\n");
            printf("CONTROL 1000 FEET ABOVE A GOOD LANDING SPOT. YOU HAVE A DOWN-\n");
            printf("WARD VELOCITY OF 50 FEET/SEC. 150 UNITS OF FUEL REMAIN.\n\n");
            printf("HERE ARE THE RULES THAT GOVERN YOUR APOLLO SPACE-CRAFT:\n\n");
            printf("(1) AFTER EACH SECOND THE HEIGHT, VELOCITY, AND REMAINING FUEL\n");
            printf("    WILL BE REPORTED VIA DIGBY YOUR ON-BOARD COMPUTER.\n");
            printf("(2) AFTER THE REPORT A '?' WILL APPEAR. ENTER THE NUMBER\n");
            printf("    OF UNITS OF FUEL YOU WISH TO BURN DURING THE NEXT\n");
            printf("    SECOND. EACH UNIT OF FUEL WILL SLOW YOUR DESCENT BY\n");
            printf("    1 FOOT/SEC.\n");
            printf("(3) THE MAXIMUM THRUST OF YOUR ENGINE IS 30 FEET/SEC/SEC\n");
            printf("    OR 30 UNITS OF FUEL PER SECOND.\n");
            printf("(4) WHEN YOU CONTACT THE LUNAR SURFACE. YOUR DESCENT ENGINE\n");
            printf("    WILL AUTOMATICALLY SHUT DOWN AND YOU WILL BE GIVEN A\n");
            printf("    REPORT OF YOUR LANDING SPEED AND REMAINING FUEL.\n");
            printf("(5) IF YOU RUN OUT OF FUEL THE '?' WILL NO LONGER APPEAR\n");
            printf("    BUT YOUR SECOND BY SECOND REPORT WILL CONTINUE UNTIL\n");
            printf("    YOU CONTACT THE LUNAR SURFACE.\n\n");
        }
    }

restart_mission:
    printf("BEGINNING LANDING PROCEDURE..........\n\n");
    printf("G O O D  L U C K ! ! !\n\n\n");
    printf("SEC  FEET      SPEED     FUEL     PLOT OF DISTANCE\n\n");
    
    double t = 0;
    double h = 1000;
    double v = 50;
    double f = 150;
    double v1 = 0;
    int b = 0;
    
    while (1) {
        if (f > 0) {
            printf("%-4.0f  %-9.2f %-9.2f %-8.2f I", t, h, v, f);
            int tab_amount = (int)(h / 15.0);
            if (tab_amount > 0) {
                print_tab(tab_amount);
            }
            printf("*\n");
            
        ask_burn:
            printf("? ");
            if (scanf("%d", &b) != 1) {
                clear_input();
                goto ask_burn;
            }
            if (b < 0) {
                b = 0;
            }
            if (b > 30) b = 30;
            if (b > f) b = (int)f;
        } else {
            // Out of fuel logic
            if (b != 0) {
                printf("**** OUT OF FUEL ****\n");
                b = 0;
            }
            printf("%-4.0f  %-9.2f %-9.2f %-8.2f I", t, h, v, f);
            int tab_amount = (int)(h / 12.0);
            if (tab_amount > 0) {
                print_tab(tab_amount);
            }
            printf("*\n");
        }
        
        // Physics update
        v1 = v - b + 5;
        f = f - b;
        h = h - 0.5 * (v + v1);
        
        // Check collision with lunar surface
        if (h <= 0) {
            break;
        }
        
        t = t + 1;
        v = v1;
    }
    
    printf("***** CONTACT *****\n");
    h = h + 0.5 * (v1 + v); // Restore height to before collision
    double d = 0;
    
    // Sub-second touchdown timing using quadratic formula
    if (b == 5) {
        d = h / v;
    } else {
        d = (-v + sqrt(v * v + h * (10 - 2 * b))) / (5 - b);
    }
    
    v1 = v + (5 - b) * d;
    
    printf("TOUCHDOWN AT %.2f SECONDS.\n", t + d);
    printf("LANDING VELOCITY= %.2f FEET/SEC.\n", v1);
    printf("%.0f UNITS OF FUEL REMAINING.\n", f);
    
    if (v1 == 0) {
        printf("CONGRATULATIONS! A PERFECT LANDING!!\n");
        printf("YOUR LICENSE WILL BE RENEWED.......LATER.\n");
    } else if (fabs(v1) < 2) {
        printf("A SAFE LANDING.\n");
    } else {
        printf("***** SORRY, BUT YOU BLEW IT!!!!\n");
        printf("APPROPRIATE CONDOLENCES WILL BE SENT TO YOUR NEXT OF KIN.\n");
    }
    
    printf("\n\n\n");
    
    clear_input(); // Clear input buffer from any extraneous text
    printf("ANOTHER MISSION? ");
    if (fgets(a_str, sizeof(a_str), stdin)) {
        a_str[strcspn(a_str, "\r\n")] = '\0';
        if (strcmp(a_str, "YES") == 0 || strcmp(a_str, "yes") == 0) {
            goto restart_mission;
        }
    }
    
    printf("\nCONTROL OUT.\n\n");
    
    return 0;
}
