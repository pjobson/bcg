#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include "compat.h"

int main(void) {
    /* M array holds the number of days in each month.
       Index 0 is 0, Index 1 is January (31), etc. */
    int m[13] = {0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    
    int d = 1; /* 1979 STARTS ON MONDAY (0=SUN, -1=MON, -2=TUES...) */
    int s = 0;
    
    /* Print header */
    printf("%32sCALENDAR\n", "");
    printf("%15sCREATIVE COMPUTING  MORRISTOWN, NEW JERSEY\n", "");
    printf("\n\n\n");
    
    /* Loop 6 times to print newlines */
    for (int i = 1; i <= 6; i++) {
        printf("\n");
    }
    
    /* Loop through each month */
    for (int n = 1; n <= 12; n++) {
        printf("\n\n");
        s = s + m[n - 1];
        
        printf("**%d       ", s); /* TAB(7) roughly maps to 7 spaces after */
        
        for (int i = 1; i <= 18; i++) {
            printf("*");
        }
        
        switch (n) {
            case 1:  printf(" JANUARY "); break;
            case 2:  printf(" FEBRUARY"); break;
            case 3:  printf("  MARCH  "); break;
            case 4:  printf("  APRIL  "); break;
            case 5:  printf("   MAY   "); break;
            case 6:  printf("   JUNE  "); break;
            case 7:  printf("   JULY  "); break;
            case 8:  printf("  AUGUST "); break;
            case 9:  printf("SEPTEMBER"); break;
            case 10: printf(" OCTOBER "); break;
            case 11: printf(" NOVEMBER"); break;
            case 12: printf(" DECEMBER"); break;
        }
        
        for (int i = 1; i <= 18; i++) {
            printf("*");
        }
        
        printf("%d**\n", 365 - s);
        
        printf("     S       M       T       W       T       F       S\n\n");
        
        for (int i = 1; i <= 59; i++) {
            printf("*");
        }
        
        for (int w = 1; w <= 6; w++) {
            printf("\n   "); /* TAB(4) is 3 spaces */
            
            int g;
            int d2 = 0;
            bool month_ended = false;
            
            for (g = 1; g <= 7; g++) {
                d = d + 1;
                d2 = d - s;
                
                if (d2 > m[n]) {
                    month_ended = true;
                    break;
                }
                
                char buf[16] = "";
                if (d2 > 0) {
                    snprintf(buf, sizeof(buf), " %d ", d2);
                }
                
                /* Left justify string in an 8-character field to emulate TAB(4+8*G) */
                printf("%-8s", buf);
            }
            
            if (month_ended) {
                d = d - g;
                break; /* Break out of W loop */
            }
            
            if (d2 == m[n]) {
                break; /* Break out of W loop */
            }
        }
        
        /* 6 newlines between months */
        for (int i = 1; i <= 6; i++) {
            printf("\n");
        }
    }
    
    return 0;
}
