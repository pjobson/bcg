#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include "compat.h"

/*
 * C17 translation of nicomachus.bas
 * 
 * Uses the Chinese Remainder Theorem to deduce a number chosen by the player 
 * between 1 and 100 based on its remainders when divided by 3, 5, and 7.
 */

int main(void) {
    int a, b, c, d;
    char a_str[256];
    int i, l;
    int ch;

    printf("                                 NICOMA\n");
    printf("               CREATIVE COMPUTING  MORRISTOWN, NEW JERSEY\n\n\n\n");
    printf("BOOMERANG PUZZLE FROM ARITHMETICA OF NICOMACHUS -- A.D. 90!\n");

label_20:
    printf("\nPLEASE THINK OF A NUMBER BETWEEN 1 AND 100.\n");
    
    printf("YOUR NUMBER DIVIDED BY 3 HAS A REMAINDER OF? ");
    if (scanf("%d", &a) != 1) return 0;
    
    printf("YOUR NUMBER DIVIDED BY 5 HAS A REMAINDER OF? ");
    if (scanf("%d", &b) != 1) return 0;
    
    printf("YOUR NUMBER DIVIDED BY 7 HAS A REMAINDER OF? ");
    if (scanf("%d", &c) != 1) return 0;
    
    printf("\nLET ME THINK A MOMENT...\n\n");
    
    // Replace the BASIC busy loop delay with gw_sleep
    gw_sleep(1.0f);
    
    // Chinese Remainder Theorem coefficients for 3, 5, 7
    d = 70 * a + 21 * b + 15 * c;
    
label_110:
    if (d <= 105) goto label_140;
    d = d - 105; // Equivalent to d = d % 105, but preserved logic
    goto label_110;
    
label_140:
    // Flush the newline left in the buffer by scanf
    while ((ch = getchar()) != '\n' && ch != EOF) {}

label_160:
    printf("YOUR NUMBER WAS %d, RIGHT? ", d);
    
    if (fgets(a_str, sizeof(a_str), stdin) == NULL) return 0;
    
    // Trim newline
    l = (int)strlen(a_str);
    if (l > 0 && a_str[l - 1] == '\n') {
        a_str[l - 1] = '\0';
    }
    
    // Convert string to uppercase for easy comparison
    for (i = 0; a_str[i] != '\0'; i++) {
        a_str[i] = (char)toupper((unsigned char)a_str[i]);
    }
    
    printf("\n");
    
    if (strcmp(a_str, "YES") == 0) goto label_220;
    if (strcmp(a_str, "NO") == 0) goto label_240;
    
    printf("EH?  I DON'T UNDERSTAND '%s'  TRY 'YES' OR 'NO'.\n", a_str);
    goto label_160;

label_220:
    printf("HOW ABOUT THAT!!\n");
    goto label_250;

label_240:
    printf("I FEEL YOUR ARITHMETIC IS IN ERROR.\n");

label_250:
    printf("\nLET'S TRY ANOTHER.\n");
    goto label_20;

    return 0;
}
