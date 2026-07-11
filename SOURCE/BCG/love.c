#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "compat.h"

/*
 * C17 translation of love.bas
 * 
 * This program draws an ASCII-art version of Robert Indiana's LOVE statue 
 * using a run-length encoded DATA array. 
 * The DATA array contains alternating lengths of text and spaces.
 */

int main(void) {
    char msg[128];
    char t[256];
    size_t len;

    // Run-length encoding data from BASIC's DATA statements.
    // The sequence toggles between number of characters to print and number of spaces.
    int data[] = {
        60,
        1,12,26,9,12,
        3,8,24,17,8,
        4,6,23,21,6,
        4,6,22,12,5,6,5,
        4,6,21,11,8,6,4,
        4,6,21,10,10,5,4,
        4,6,21,9,11,5,4,
        4,6,21,8,11,6,4,
        4,6,21,7,11,7,4,
        4,6,21,6,11,8,4,
        4,6,19,1,1,5,11,9,4,
        4,6,19,1,1,5,10,10,4,
        4,6,18,2,1,6,8,11,4,
        4,6,17,3,1,7,5,13,4,
        4,6,15,5,2,23,5,
        1,29,5,17,8,
        1,29,9,9,12,
        1,13,5,40,1,
        1,13,5,40,1,
        4,6,13,3,10,6,12,5,1,
        5,6,11,3,11,6,14,3,1,
        5,6,11,3,11,6,15,2,1,
        6,6,9,3,12,6,16,1,1,
        6,6,9,3,12,6,7,1,10,
        7,6,7,3,13,6,6,2,10,
        7,6,7,3,13,14,10,
        8,6,5,3,14,6,6,2,10,
        8,6,5,3,14,6,7,1,10,
        9,6,3,3,15,6,16,1,1,
        9,6,3,3,15,6,15,2,1,
        10,6,1,3,16,6,14,3,1,
        10,10,16,6,12,5,1,
        11,8,13,27,1,
        11,8,13,27,1,
        60
    };

    int data_idx = 0;
    int c = 0; // Line counter
    int i;
    int a1; // Current horizontal position on the line
    int p;  // Print flag: 1 means text, 0 means space
    int a;

    printf("                                 LOVE\n");
    printf("               CREATIVE COMPUTING  MORRISTOWN, NEW JERSEY\n\n\n\n");
    printf("A TRIBUTE TO THE GREAT AMERICAN ARTIST, ROBERT INDIANA.\n");
    printf("HIS GREATEST WORK WILL BE REPRODUCED WITH A MESSAGE OF\n");
    printf("YOUR CHOICE UP TO 60 CHARACTERS.  IF YOU CAN'T THINK OF\n");
    printf("A MESSAGE, SIMPLE TYPE THE WORD 'LOVE'\n\n");
    
    printf("YOUR MESSAGE, PLEASE? ");
    if (fgets(msg, sizeof(msg), stdin) != NULL) {
        // Strip the trailing newline character, if present
        len = strlen(msg);
        if (len > 0 && msg[len - 1] == '\n') {
            msg[len - 1] = '\0';
            len--;
        }
    } else {
        strcpy(msg, "LOVE");
        len = 4;
    }
    
    // Default to 'LOVE' if the user just pressed enter
    if (len == 0) {
        strcpy(msg, "LOVE");
        len = 4;
    }
    
    // Repeat the message enough times to cover a 120-character line width
    for (i = 0; i < 120; i++) {
        t[i] = msg[i % len];
    }
    
    // 10 blank lines before drawing
    for (i = 0; i < 10; i++) {
        printf("\n");
    }
    
    // Loop through drawing 36 lines
    while (c < 36) {
        a1 = 1; 
        p = 1;  
        
        while (a1 <= 60 && data_idx < (int)(sizeof(data) / sizeof(data[0]))) {
            a = data[data_idx++];
            a1 += a;
            
            if (p == 1) {
                // Print `a` characters of text
                for (i = a1 - a; i <= a1 - 1; i++) {
                    // We map the 1-based index `i` to the 0-based array `t`
                    putchar(t[i - 1]);
                }
                p = 0; // Next iteration will print spaces
            } else {
                // Print `a` spaces
                for (i = 0; i < a; i++) {
                    putchar(' ');
                }
                p = 1; // Next iteration will print text
            }
        }
        printf("\n");
        c++;
    }
    
    // 10 blank lines at the end
    for (i = 0; i < 10; i++) {
        printf("\n");
    }
    
    return 0;
}
