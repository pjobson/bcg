#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "compat.h"

/* Helper to safely read a string and remove newline */
void read_string(char *buf, int max_len) {
    if (fgets(buf, max_len, stdin) != NULL) {
        size_t len = strlen(buf);
        if (len > 0 && buf[len-1] == '\n') {
            buf[len-1] = '\0';
        }
    } else {
        buf[0] = '\0';
    }
}

/* Helper to convert string to uppercase for easy comparison */
void uppercase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = (char)toupper((unsigned char)str[i]);
    }
}

int main(void) {
    char A_str[256];
    char D_str[256];
    char Z_str[256];
    
    printf("%29sCHIEF\n", "");
    printf("%14sCREATIVE COMPUTING  MORRISTOWN, NEW JERSEY\n", "");
    printf("\n\n\n");
    
    printf("I AM CHIEF NUMBERS FREEK, THE GREAT INDIAN MATH GOD.\n");
    printf("ARE YOU READY TO TAKE THE TEST YOU CALLED ME OUT FOR? ");
    fflush(stdout);
    read_string(A_str, sizeof(A_str));
    uppercase(A_str);
    
    if (strcmp(A_str, "YES") != 0) {
        printf("SHUT UP, PALE FACE WITH WISE TONGUE.\n");
    }
    
    printf(" TAKE A NUMBER AND ADD 3. DIVIDE THIS NUMBER BY 5 AND\n");
    printf("MULTIPLY BY 8. DIVIDE BY 5 AND ADD THE SAME. SUBTRACT 1.\n");
    printf("  WHAT DO YOU HAVE? ");
    fflush(stdout);
    
    float B = 0.0f;
    char buf[256];
    read_string(buf, sizeof(buf));
    sscanf(buf, "%f", &B);
    
    /* C = (B+1-5)*5/8*5-3 */
    float C = (((B + 1.0f - 5.0f) * 5.0f) / 8.0f) * 5.0f - 3.0f;
    
    printf("I BET YOUR NUMBER WAS %g. AM I RIGHT? ", C);
    fflush(stdout);
    read_string(D_str, sizeof(D_str));
    uppercase(D_str);
    
    if (strcmp(D_str, "YES") == 0) {
        goto L_510;
    }
    
    printf("WHAT WAS YOUR ORIGINAL NUMBER? ");
    fflush(stdout);
    
    float K = 0.0f;
    read_string(buf, sizeof(buf));
    sscanf(buf, "%f", &K);
    
    float F = K + 3.0f;
    float G = F / 5.0f;
    float H = G * 8.0f;
    float I = H / 5.0f + 5.0f;
    float J = I - 1.0f;
    
    printf("SO YOU THINK YOU'RE SO SMART, EH?\n");
    printf("NOW WATCH.\n");
    printf("%g PLUS 3 EQUALS %g. THIS DIVIDED BY 5 EQUALS %g;\n", K, F, G);
    printf("THIS TIMES 8 EQUALS %g. IF WE DIVIDE BY 5 AND ADD 5,\n", H);
    printf("WE GET %g, WHICH, MINUS 1, EQUALS %g.\n", I, J);
    
    printf("NOW DO YOU BELIEVE ME? ");
    fflush(stdout);
    read_string(Z_str, sizeof(Z_str));
    uppercase(Z_str);
    
    if (strcmp(Z_str, "YES") == 0) {
        goto L_510;
    }
    
    printf("YOU HAVE MADE ME MAD!!!\n");
    printf("THERE MUST BE A GREAT LIGHTNING BOLT!\n\n\n");
    
    for (int X = 30; X >= 22; X--) {
        /* TAB(X) is roughly X-1 spaces since it's 1-indexed */
        printf("%*sX X\n", X - 1, "");
    }
    printf("%*sX XXX\n", 21 - 1, "");
    printf("%*sX   X\n", 20 - 1, "");
    printf("%*sXX X\n", 19 - 1, "");
    
    for (int Y = 20; Y >= 13; Y--) {
        printf("%*sX X\n", Y - 1, "");
    }
    
    printf("%*sXX\n", 12 - 1, "");
    printf("%*sX\n", 11 - 1, "");
    printf("%*s*\n", 10 - 1, "");
    
    printf("\n#########################\n\n");
    
    printf("I HOPE YOU BELIEVE ME NOW, FOR YOUR SAKE!!\n");
    goto L_520;
    
L_510:
    printf("BYE!!!\n");

L_520:
    return 0;
}
