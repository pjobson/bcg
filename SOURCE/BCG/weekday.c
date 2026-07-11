#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "compat.h"

/*
 * ============================================================================
 * WEEKDAY - C17 Translation
 * ============================================================================
 * Calculates the day of the week for a given date and computes age statistics.
 * The original program's logic and flow are maintained.
 * ============================================================================
 */

int T_arr[13] = {0, 0, 3, 3, 6, 1, 4, 6, 2, 5, 0, 3, 5}; // 1-based index

int fna(int a) { return a / 4; }
int fnb(int a) { return a / 7; }

int main(void) {
    gw_randomize();

    printf("                                WEEKDAY\n");
    printf("               CREATIVE COMPUTING  MORRISTOWN, NEW JERSEY\n\n\n\n");

    printf("WEEKDAY IS A COMPUTER DEMONSTRATION THAT\n");
    printf("GIVES FACTS ABOUT A DATE OF INTEREST TO YOU.\n\n");
    
    printf("ENTER TODAY'S DATE IN THE FORM: 3,24,1979  ");
    int m1, d1, y1;
    if (scanf("%d,%d,%d", &m1, &d1, &y1) != 3) {
        if (scanf("%d %d %d", &m1, &d1, &y1) != 3) {
            return 0;
        }
    }

    printf("ENTER DAY OF BIRTH (OR OTHER DAY OF INTEREST) ");
    int m, d, y;
    if (scanf("%d,%d,%d", &m, &d, &y) != 3) {
        if (scanf("%d %d %d", &m, &d, &y) != 3) {
            return 0;
        }
    }
    printf("\n");

    int i1 = (y - 1500) / 100;
    
    if (y - 1582 < 0) {
        printf("NOT PREPARED TO GIVE DAY OF WEEK PRIOR TO MDLXXXII.\n");
        return 0;
    }

    int a = i1 * 5 + (i1 + 3) / 4;
    int i2 = a - fnb(a) * 7;
    int y2 = y / 100;
    int y3 = y - y2 * 100;
    
    a = y3 / 4 + y3 + d + T_arr[m] + i2;
    int b = (a - fnb(a) * 7) + 1;
    
    if (m <= 2) {
        if (y3 == 0) {
            a = i1 - 1;
            int t1 = a - fna(a) * 4;
            if (t1 == 0) {
                if (b == 0) b = 6;
                else b = b - 1;
            }
        } else {
            int t1 = y - fna(y) * 4;
            if (t1 == 0) {
                if (b == 0) b = 6;
                else b = b - 1;
            }
        }
    }
    
    if (b == 0) b = 7;
    
    long current_val = (y1 * 12 + m1) * 31 + d1;
    long target_val = (y * 12 + m) * 31 + d;
    
    if (current_val < target_val) {
        printf("%d/%d/%d WILL BE A ", m, d, y);
    } else if (current_val == target_val) {
        printf("%d/%d/%d IS A ", m, d, y);
    } else {
        printf("%d/%d/%d WAS A ", m, d, y);
    }
    
    if (b == 1) printf("SUNDAY.\n");
    else if (b == 2) printf("MONDAY.\n");
    else if (b == 3) printf("TUESDAY.\n");
    else if (b == 4) printf("WEDNESDAY.\n");
    else if (b == 5) printf("THURSDAY.\n");
    else if (b == 6) {
        if (d == 13) printf("FRIDAY THE THIRTEENTH---BEWARE!\n");
        else printf("FRIDAY.\n");
    }
    else if (b == 7) printf("SATURDAY.\n");

    if (current_val == target_val) {
        return 0;
    }

    int i5 = y1 - y;
    printf("\n");
    int i6 = m1 - m;
    int i7 = d1 - d;
    
    if (i7 < 0) {
        i6 = i6 - 1;
        i7 = i7 + 30;
    }
    
    if (i6 < 0) {
        i5 = i5 - 1;
        i6 = i6 + 12;
    }
    
    if (i5 < 0) {
        return 0;
    }
    
    if (i7 == 0 && i6 == 0) {
        printf("***HAPPY BIRTHDAY***\n");
    }
    
    printf("         YEARS  MONTHS  DAYS\n");
    printf("         -----  ------  ----\n");
    printf("YOUR AGE (IF BIRTHDATE) %6d %6d %6d\n", i5, i6, i7);
    
    int a8 = (i5 * 365) + (i6 * 30) + i7 + (i6 / 2);
    int k5 = i5;
    int k6 = i6;
    int k7 = i7;
    
    int e = y + 65;
    
    float f = 0.35f;
    printf("YOU HAVE SLEPT         ");
    
    // Inline GOSUB 1370
    int k1 = (int)(f * a8);
    int p_i5 = k1 / 365;
    k1 = k1 - (p_i5 * 365);
    int p_i6 = k1 / 30;
    int p_i7 = k1 - (p_i6 * 30);
    k5 -= p_i5; k6 -= p_i6; k7 -= p_i7;
    if (k7 < 0) { k7 += 30; k6 -= 1; }
    if (k6 <= 0 && (k6 < 0 || k5 > 0)) { k6 += 12; k5 -= 1; } // slight logic adjustment to avoid infinite bugs
    printf("%6d %6d %6d\n", p_i5, p_i6, p_i7);
    
    f = 0.17f;
    printf("YOU HAVE EATEN         ");
    k1 = (int)(f * a8);
    p_i5 = k1 / 365;
    k1 = k1 - (p_i5 * 365);
    p_i6 = k1 / 30;
    p_i7 = k1 - (p_i6 * 30);
    k5 -= p_i5; k6 -= p_i6; k7 -= p_i7;
    if (k7 < 0) { k7 += 30; k6 -= 1; }
    if (k6 <= 0 && (k6 < 0 || k5 > 0)) { k6 += 12; k5 -= 1; }
    printf("%6d %6d %6d\n", p_i5, p_i6, p_i7);
    
    f = 0.23f;
    if (k5 > 9) printf("YOU HAVE WORKED/PLAYED ");
    else if (k5 > 3) printf("YOU HAVE PLAYED/STUDIED");
    else printf("YOU HAVE PLAYED        ");
    
    k1 = (int)(f * a8);
    p_i5 = k1 / 365;
    k1 = k1 - (p_i5 * 365);
    p_i6 = k1 / 30;
    p_i7 = k1 - (p_i6 * 30);
    k5 -= p_i5; k6 -= p_i6; k7 -= p_i7;
    if (k7 < 0) { k7 += 30; k6 -= 1; }
    if (k6 <= 0 && (k6 < 0 || k5 > 0)) { k6 += 12; k5 -= 1; }
    printf("%6d %6d %6d\n", p_i5, p_i6, p_i7);
    
    if (k6 == 12) {
        k5 += 1;
        k6 = 0;
    }
    
    printf("YOU HAVE RELAXED       %6d %6d %6d\n\n", k5, k6, k7);
    printf("                ***  YOU MAY RETIRE IN %d  ***\n\n", e);

    return 0;
}
