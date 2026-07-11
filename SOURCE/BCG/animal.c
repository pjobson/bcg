// animal.c
// Translation of the classic BASIC "ANIMAL" game to strict C17.

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "compat.h"

char A[200][256];
int num_nodes;

void trim(char *s) {
    size_t len = strlen(s);
    while (len > 0 && (s[len - 1] == '\n' || s[len - 1] == '\r')) {
        s[len - 1] = '\0';
        len--;
    }
}

void get_input(char *buf, int size) {
    if (fgets(buf, size, stdin) != NULL) {
        trim(buf);
    } else {
        buf[0] = '\0';
    }
}

// Subroutine to process a question node and get the user's Yes/No answer.
int ask_question(int k) {
    char reply[256];
    char target[3];
    char *ptr;
    int i;
    int next_k;

    while (1) {
        // Print the question part
        for (i = 2; A[k][i] != '\0'; i++) {
            if (A[k][i] == '\\') {
                break;
            }
            putchar(A[k][i]);
        }
        printf("? ");

        get_input(reply, sizeof(reply));
        if (strlen(reply) > 0) {
            char c = (char)toupper((unsigned char)reply[0]);
            if (c == 'Y' || c == 'N') {
                target[0] = '\\';
                target[1] = c;
                target[2] = '\0';
                
                ptr = strstr(A[k], target);
                if (ptr != NULL) {
                    next_k = atoi(ptr + 2);
                    return next_k;
                }
            }
        }
        // If we reach here, we loop back to reprint the question
        printf("PLEASE ANSWER YES OR NO.\n");
    }
}

int main(void) {
    char input_buf[256];
    char v_str[256];
    char x_str[256];
    char a_char, b_char;
    int k;
    int z1;
    int i, x_count, idx;

    // Load initial data
    num_nodes = 4;
    strcpy(A[1], "\\QDOES IT SWIM\\Y2\\N3\\");
    strcpy(A[2], "\\AFISH");
    strcpy(A[3], "\\ABIRD");

    printf("                                ANIMAL\n");
    printf("               CREATIVE COMPUTING  MORRISTOWN, NEW JERSEY\n\n\n\n");
    printf("PLAY 'GUESS THE ANIMAL'\n\n");
    printf("THINK OF AN ANIMAL AND THE COMPUTER WILL TRY TO GUESS IT.\n\n");

L120:
    printf("ARE YOU THINKING OF AN ANIMAL? ");
    get_input(input_buf, sizeof(input_buf));

    if (strcmp(input_buf, "LIST") == 0 || strcmp(input_buf, "list") == 0) {
        // 600 PRINT:PRINT "ANIMALS I ALREADY KNOW ARE:"
        printf("\nANIMALS I ALREADY KNOW ARE:\n");
        x_count = 0;
        for (i = 1; i < num_nodes; i++) {
            if (strncmp(A[i], "\\A", 2) == 0) {
                // Print animal name
                // Format with tabs (15 spaces)
                // We'll just print it simply with spacing to emulate TAB(15*X)
                printf("%-15s", A[i] + 2);
                x_count++;
                if (x_count == 4) {
                    x_count = 0;
                    printf("\n");
                }
            }
        }
        printf("\n\n");
        goto L120;
    }

    if (strlen(input_buf) == 0 || toupper((unsigned char)input_buf[0]) != 'Y') {
        goto L120;
    }

    k = 1;
L170:
    if (strncmp(A[k], "\\Q", 2) == 0) {
        k = ask_question(k);
        goto L170;
    }

    if (strlen(A[k]) == 0) {
        goto L999;
    }

    // Now A[k] must be an animal (\A)
    printf("IS IT A %s? ", A[k] + 2);
    get_input(input_buf, sizeof(input_buf));
    if (strlen(input_buf) > 0 && toupper((unsigned char)input_buf[0]) == 'Y') {
        printf("WHY NOT TRY ANOTHER ANIMAL?\n");
        goto L120;
    }

    printf("THE ANIMAL YOU WERE THINKING OF WAS A ? ");
    get_input(v_str, sizeof(v_str));

    printf("PLEASE TYPE IN A QUESTION THAT WOULD DISTINGUISH A\n");
    printf("%s FROM A %s\n? ", v_str, A[k] + 2);
    get_input(x_str, sizeof(x_str));

L280:
    printf("FOR A %s THE ANSWER WOULD BE ? ", v_str);
    get_input(input_buf, sizeof(input_buf));
    
    if (strlen(input_buf) == 0) goto L280;
    a_char = (char)toupper((unsigned char)input_buf[0]);
    if (a_char != 'Y' && a_char != 'N') goto L280;

    if (a_char == 'Y') b_char = 'N';
    else b_char = 'Y';

    z1 = num_nodes;
    num_nodes = z1 + 2;

    strcpy(A[z1], A[k]);
    sprintf(A[z1 + 1], "\\A%s", v_str);
    sprintf(A[k], "\\Q%s\\%c%d\\%c%d\\", x_str, a_char, z1 + 1, b_char, z1);

    goto L120;

L999:
    return 0;
}
