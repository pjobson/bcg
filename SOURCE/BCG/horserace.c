#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <ctype.h>
#include "compat.h"

void trim_newline(char *str) {
    size_t len = strlen(str);
    if (len > 0 && str[len - 1] == '\n') str[len - 1] = '\0';
    if (len > 1 && str[len - 2] == '\r') str[len - 2] = '\0';
}

void get_input(const char* prompt, char* buffer, size_t size) {
    printf("%s", prompt);
    if (!fgets(buffer, (int)size, stdin)) {
        buffer[0] = '\0';
    }
    trim_newline(buffer);
}

int main(void) {
    char input_buf[256];
    char W_str[11][256];
    int C;
    float D[9];
    float R;
    const char *V_str[9] = {
        "", "JOE MAW", "L.B.J.", "MR.WASHBURN", "MISS KAREN",
        "JOLLY", "HORSE", "JELLY DO NOT", "MIDNIGHT"
    };
    int Q[11];
    float P[11];
    int S[9];
    int M[9];
    int Y[9];

    printf("%*sHORSERACE\n", 31, "");
    printf("%*sCREATIVE COMPUTING  MORRISTOWN, NEW JERSEY\n\n\n\n", 15, "");

ask_directions:
    get_input("DO YOU WANT DIRECTIONS? ", input_buf, sizeof(input_buf));
    for (int i = 0; input_buf[i]; i++) input_buf[i] = (char)toupper((unsigned char)input_buf[i]);

    if (strcmp(input_buf, "NO") != 0 && strcmp(input_buf, "YES") != 0) {
        goto ask_directions;
    }

    if (strcmp(input_buf, "NO") != 0) {
        printf("UP TO 10 MAY PLAY.  A TABLE OF ODDS WILL BE PRINTED.  YOU\n");
        printf("MAY BET ANY + AMOUNT UNDER 100000 ON ONE HORSE.\n");
        printf("DURING THE RACE, A HORSE WILL BE SHOWN BY ITS\n");
        printf("NUMBER.  THE HORSES RACE DOWN THE PAPER!\n\n");
    }

ask_players:
    get_input("HOW MANY WANT TO BET? ", input_buf, sizeof(input_buf));
    C = atoi(input_buf);
    if (C < 1 || C > 10) goto ask_players;

    printf("WHEN ? APPEARS,TYPE NAME\n");
    for (int A = 1; A <= C; A++) {
        get_input("? ", W_str[A], sizeof(W_str[A]));
    }

next_race:
    printf("\nHORSE               NUMBER              ODDS\n\n");

    for (int I = 1; I <= 8; I++) S[I] = 0;
    S[0] = 0;
    M[0] = 0; // for the M(I-1) logic

    R = 0;
    for (int A = 1; A <= 8; A++) {
        D[A] = (float)((int)(10.0 * gw_rnd()) + 1);
    }
    for (int A = 1; A <= 8; A++) {
        R += D[A];
    }

    for (int N = 1; N <= 8; N++) {
        printf("%-19s %-19d %.2f :1\n", V_str[N], N, R / D[N]);
    }
    printf("--------------------------------------------------\n");
    printf("PLACE YOUR BETS...HORSE # THEN AMOUNT\n");

    for (int J = 1; J <= C; J++) {
    ask_bet:
        printf("%s? ", W_str[J]);
        if (!fgets(input_buf, sizeof(input_buf), stdin)) exit(0);
        if (sscanf(input_buf, "%d %f", &Q[J], &P[J]) != 2) {
            printf("  INVALID INPUT!\n");
            goto ask_bet;
        }
        if (P[J] < 1 || P[J] >= 100000) {
            printf("  YOU CAN'T DO THAT!\n");
            goto ask_bet;
        }
    }
    printf("\n");

race_loop:
    printf("1 2 3 4 5 6 7 8\n");
    printf("XXXXSTARTXXXX\n");

    for (int I = 1; I <= 8; I++) {
        M[I] = I;
        Y[M[I]] = (int)(100.0 * gw_rnd()) + 1;
        
        if (Y[M[I]] < 10) {
            Y[M[I]] = 1;
        } else {
            int S_val = (int)(R / D[I] + 0.5);
            if (Y[M[I]] < S_val + 17) Y[M[I]] = 2;
            else if (Y[M[I]] < S_val + 37) Y[M[I]] = 3;
            else if (Y[M[I]] < S_val + 57) Y[M[I]] = 4;
            else if (Y[M[I]] < 77 + S_val) Y[M[I]] = 5;
            else if (Y[M[I]] < S_val + 92) Y[M[I]] = 6;
            else Y[M[I]] = 7;
        }
    }

    for (int I = 1; I <= 8; I++) {
        S[M[I]] = S[M[I]] + Y[M[I]];
    }

    for (int L = 1; L <= 8; L++) {
        for (int I = 1; I <= 8 - L; I++) {
            if (S[M[I]] > S[M[I + 1]]) {
                int H = M[I];
                M[I] = M[I + 1];
                M[I + 1] = H;
            }
        }
    }

    int T = S[M[8]];
    for (int I = 1; I <= 8; I++) {
        int B = S[M[I]] - S[M[I - 1]];
        if (B != 0) {
            for (int A = 1; A <= B; A++) {
                printf("\n");
                if (S[M[I]] > 27) goto finish_line;
            }
        }
        printf("%d", M[I]);
    }

    for (int A = 1; A <= 28 - T; A++) {
        printf("\n");
    }

finish_line:
    printf("XXXXFINISHXXXX\n\n\n");
    printf("---------------------------------------------\n\n");

    if (T < 28) goto race_loop;

    printf("THE RACE RESULTS ARE:\n");
    int Z9 = 1;
    for (int I = 8; I >= 1; I--) {
        int F = M[I];
        printf("\n%d PLACE HORSE NO. %d AT %.2f:1\n", Z9, F, R / D[F]);
        Z9++;
    }

    for (int J = 1; J <= C; J++) {
        if (Q[J] == M[8]) {
            int N = Q[J];
            printf("\n%s WINS $%.2f\n", W_str[J], (R / D[N]) * P[J]);
        }
    }

    get_input("DO YOU WANT TO BET ON THE NEXT RACE ? YES OR NO? ", input_buf, sizeof(input_buf));
    for (int i = 0; input_buf[i]; i++) input_buf[i] = (char)toupper((unsigned char)input_buf[i]);
    if (strcmp(input_buf, "YES") == 0) {
        goto next_race;
    }

    return 0;
}
