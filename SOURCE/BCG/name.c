#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include "compat.h"

/*
 * C17 translation of name.bas
 * 
 * Asks for the user's name, prints it backwards, and then sorts the letters
 * alphabetically using a direct translation of the original insertion sort.
 */

int main(void) {
    char a[256];
    char b[256];
    char d[256];
    int l, i, j;
    char t;

    printf("                                  NAME\n");
    printf("               CREATIVE COMPUTING  MORRISTOWN, NEW JERSEY\n\n\n\n");
    
    printf("HELLO.\n");
    printf("MY NAME IS CREATIVE COMPUTER.\n");
    printf("WHAT'S YOUR NAME (FIRST AND LAST)? ");
    
    if (fgets(a, sizeof(a), stdin) == NULL) return 0;
    
    // Trim the trailing newline
    l = (int)strlen(a);
    if (l > 0 && a[l - 1] == '\n') {
        a[l - 1] = '\0';
        l--;
    }
    
    printf("\nTHANK YOU, ");
    
    // Convert to 1-based index matching the BASIC code
    for (i = 1; i <= l; i++) {
        b[i] = a[i - 1]; 
    }
    
    // Print backwards
    for (i = l; i >= 1; i--) {
        printf("%c", b[i]);
    }
    printf(".\n");
    
    printf("OOPS!  I GUESS I GOT IT BACKWARDS.  A SMART\n");
    printf("COMPUTER LIKE ME SHOULDN'T MAKE A MISTAKE LIKE THAT!\n\n");
    printf("BUT I JUST NOTICED YOUR LETTERS ARE OUT OF ORDER.\n");
    printf("LET'S PUT THEM IN ORDER LIKE THIS: ");
    
    // Insertion sort based directly on the original BASIC GOTO flow
    for (j = 2; j <= l; j++) {
        i = j - 1;
        t = b[j];
label_110:
        if (t > b[i]) goto label_130;
        b[i + 1] = b[i];
        i = i - 1;
        if (i > 0) goto label_110;
label_130:
        b[i + 1] = t;
    }
    
    for (i = 1; i <= l; i++) {
        printf("%c", b[i]);
    }
    printf("\n\n");
    
    printf("DON'T YOU LIKE THAT BETTER? ");
    if (fgets(d, sizeof(d), stdin) != NULL) {
        // Trim newline and uppercase response for comparison
        int dl = (int)strlen(d);
        if (dl > 0 && d[dl - 1] == '\n') {
            d[dl - 1] = '\0';
        }
        for (i = 0; d[i] != '\0'; i++) {
            d[i] = (char)toupper((unsigned char)d[i]);
        }
    } else {
        strcpy(d, "");
    }
    
    if (strcmp(d, "YES") == 0) {
        printf("\nI KNEW YOU'D AGREE!!\n");
    } else {
        printf("\nI'M SORRY YOU DON'T LIKE IT THAT WAY.\n");
    }
    
    printf("\nI REALLY ENJOYED MEETING YOU %s.\n", a);
    printf("HAVE A NICE DAY!\n");

    return 0;
}
