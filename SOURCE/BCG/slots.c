// slots.c
// A C17 translation of the GW-BASIC classic SLOTS.
// It simulates a slot machine using random numbers and string outputs.

#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include "compat.h"

void flush_input(void) {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF);
}

void input_str(char *s) {
    if (!fgets(s, 256, stdin)) exit(0);
    size_t l = strlen(s);
    if (l > 0 && s[l-1] == '\n') s[l-1] = '\0';
}

int main(void) {
    gw_randomize();
    gw_cls();

    double P = 0, M = 0;
    int X = 0, Y = 0, Z = 0;
    char A_str[256] = {0};

    // Print headers
    printf("                              SLOTS\n");
    printf("               CREATIVE COMPUTING  MORRISTOWN, NEW JERSEY\n\n\n\n");
    
    printf("YOU ARE IN THE H&M CASINO,IN FRONT OF ONE OF OUR\n");
    printf("ONE-ARM BANDITS. BET FROM $1 TO $100.\n");
    printf("TO PULL THE ARM, PUNCH THE RETURN KEY AFTER MAKING YOUR BET.\n");
    P = 0;

label_160:
    printf("\nYOUR BET? ");
    if (scanf("%lf", &M) != 1) { flush_input(); goto label_160; }
    if (M > 100) goto label_860;
    if (M < 1) goto label_880;
    M = floor(M);
    
    // GOSUB 1270: Print 10 bells
    for (int Q4 = 1; Q4 <= 10; Q4++) printf("\a");
    
    printf("\n");
    X = (int)(6.0 * gw_rnd() + 1.0);
    Y = (int)(6.0 * gw_rnd() + 1.0);
    Z = (int)(6.0 * gw_rnd() + 1.0);
    printf("\n");

label_270:
    if (X == 1) { printf("BAR"); for (int i=0; i<5; i++) printf("\a"); goto label_330; }
    if (X == 2) { printf("BELL"); for (int i=0; i<5; i++) printf("\a"); goto label_330; }
    if (X == 3) { printf("ORANGE"); for (int i=0; i<5; i++) printf("\a"); goto label_330; }
    if (X == 4) { printf("LEMON"); for (int i=0; i<5; i++) printf("\a"); goto label_330; }
    if (X == 5) { printf("PLUM"); for (int i=0; i<5; i++) printf("\a"); goto label_330; }
    if (X == 6) { printf("CHERRY"); for (int i=0; i<5; i++) printf("\a"); goto label_330; }

label_330:
    if (Y == 1) { printf(" BAR"); for (int i=0; i<5; i++) printf("\a"); goto label_390; }
    if (Y == 2) { printf(" BELL"); for (int i=0; i<5; i++) printf("\a"); goto label_390; }
    if (Y == 3) { printf(" ORANGE"); for (int i=0; i<5; i++) printf("\a"); goto label_390; }
    if (Y == 4) { printf(" LEMON"); for (int i=0; i<5; i++) printf("\a"); goto label_390; }
    if (Y == 5) { printf(" PLUM"); for (int i=0; i<5; i++) printf("\a"); goto label_390; }
    if (Y == 6) { printf(" CHERRY"); for (int i=0; i<5; i++) printf("\a"); goto label_390; }

label_390:
    if (Z == 1) { printf(" BAR\n"); goto label_450; }
    if (Z == 2) { printf(" BELL\n"); goto label_450; }
    if (Z == 3) { printf(" ORANGE\n"); goto label_450; }
    if (Z == 4) { printf(" LEMON\n"); goto label_450; }
    if (Z == 5) { printf(" PLUM\n"); goto label_450; }
    if (Z == 6) { printf(" CHERRY\n"); goto label_450; }

label_450:
    if (X == Y) goto label_600;
    if (X == Z) goto label_630;
    if (Y == Z) goto label_650;
label_480:
    printf("\nYOU LOST.\n");
    P = P - M;
label_510:
    printf("YOUR STANDINGS ARE $%g\n", P);
label_520:
    printf("AGAIN? ");
    flush_input(); // Clear the input buffer from previous scanf
label_520_retry:
    input_str(A_str);
    if (strcmp(A_str, "Y") == 0) goto label_160;
    printf("\n");
    if (P < 0) goto label_670;
    if (P == 0) goto label_690;
    if (P > 0) goto label_710;
    goto label_1350;

label_600:
    if (Y == Z) goto label_730;
    if (Y == 1) goto label_820;
    goto label_1341;
label_630:
    if (Z == 1) goto label_820;
    // Follows GW-BASIC flow line 640 GOTO 470 -> 480
    goto label_480; 
label_650:
    if (Z == 1) goto label_820;
    goto label_1341;
label_670:
    printf("PAY UP!  PLEASE LEAVE YOUR MONEY ON THE TERMINAL.\n");
    goto label_1350;
label_690:
    printf("HEY, YOU BROKE EVEN.\n");
    goto label_1350;
label_710:
    printf("COLLECT YOUR WINNINGS FROM THE H&M CASHIER.\n");
    goto label_1350;
label_730:
    if (Z == 1) goto label_780;
    printf("\n\n**TOP DOLLAR**\n");
    printf("YOU WON!\n");
    P = (((10.0 * M) + M) + P);
    goto label_510;
label_780:
    printf("\n\n***JACKPOT***\n");
    printf("YOU WON!\n");
    P = (((100.0 * M) + M) + P);
    goto label_510;
label_820:
    printf("\n\n*DOUBLE BAR*\n");
    printf("YOU WON!\n");
    P = (((5.0 * M) + M) + P);
    goto label_510;
label_860:
    printf("HOUSE LIMITS ARE $100\n");
    goto label_160;
label_880:
    printf("MINIMUM BET IS $1\n");
    goto label_160;

label_1341:
    printf("\n\nDOUBLE!!\n");
    printf("YOU WON!\n");
    P = (((2.0 * M) + M) + P);
    goto label_510;

label_1350:
    return 0;
}
