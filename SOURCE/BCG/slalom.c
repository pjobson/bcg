// slalom.c
// A C17 translation of the GW-BASIC classic SLALOM.
// Demonstrates array indexing, logic branches, formatted strings, and simulation.

#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include "compat.h"

// DATA statements converted into a C array
int data_vals[] = {14,18,26,29,18,25,28,32,29,20,29,29,25,21,26,29,20,21,20,18,26,25,33,31,22};
int data_idx = 0;

void do_restore(void) { 
    data_idx = 0; 
}

int read_data(void) {
    if (data_idx >= 25) return 0;
    return data_vals[data_idx++];
}

void input_str(char *s) {
    if (!fgets(s, 256, stdin)) exit(0);
    size_t l = strlen(s);
    if (l > 0 && s[l-1] == '\n') s[l-1] = '\0';
}

void flush_input(void) {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF);
}

int main(void) {
    gw_randomize();
    gw_cls();

    double V, A, T, S, S1, O1, Q, M;
    double G[2] = {0}, S_arr[2] = {0}, B_arr[2] = {0};
    int O, B_idx;
    char A_str[256], B_str[256];

    printf("                                 SLALOM\n");
    printf("               CREATIVE COMPUTING  MORRISTOWN, NEW JERSEY\n\n\n\n");

label_310:
    printf("HOW MANY GATES DOES THIS COURSE HAVE (1 TO 25)? ");
    if (scanf("%lf", &V) != 1) { flush_input(); goto label_310; }
    if (V > 25) goto label_360;
    if (V < 1) goto label_390;
    goto label_1440;
label_360:
    printf("25 IS THE LIMIT.\n");
    V = 25;
    goto label_1440;
label_390:
    printf("TRY AGAIN,\n");
    goto label_310;
label_410:
    printf("RATE YOURSELF AS A SKIER, (1=WORST, 3=BEST)? ");
    if (scanf("%lf", &A) != 1) { flush_input(); goto label_410; }
    if (A < 1) goto label_460;
    if (A > 3) goto label_460;
    goto label_480;
label_460:
    printf("THE BOUNDS ARE 1-3\n");
    goto label_410;
label_480:
    printf("THE STARTER COUNTS DOWN...5...4...3...2...1...GO!\n");
    T = 0;
    S = floor(gw_rnd() * (18 - 9) + 9);
    printf("\nYOU'RE OFF!\n");
    
    // Safety restore because BASIC often breaks without it in looped program.
    do_restore();
    
    O = 1;
label_530:
    if (O > V) goto label_680;
    Q = read_data();
label_550:
    printf("\nHERE COMES GATE #%d:\n", O);
    printf("%g M.P.H.\n", S);
    S1 = S;
label_580:
    printf("OPTION? ");
    if (scanf("%lf", &O1) != 1) { flush_input(); goto label_580; }
    if (O1 == 0) goto label_970;
    if (O1 > 8) goto label_1420;
    if (O1 < 1) goto label_1420;

    // GOSUB 990 equivalent
    int opt = (int)O1;
    if (opt == 1) goto label_1130;
    if (opt == 2) goto label_1010;
    if (opt == 3) goto label_1170;
    if (opt == 4) goto label_1080;
    if (opt == 5) goto label_1190;
    if (opt == 6) goto label_1100;
    if (opt == 7) goto label_1150;
    if (opt == 8) goto label_1210;

label_1010:
    S = S + floor(gw_rnd() * (5 - 3) + 3);
    printf("%g M.P.H.\n", S);
label_1030:
    if (S > Q) goto label_1290;
    if (S > Q - 1) goto label_1060;
    goto label_640; // RETURN
label_1060:
    printf("CLOSE ONE!\n");
    goto label_640; // RETURN
label_1080:
    printf("%g M.P.H.\n", S);
    goto label_1030;
label_1100:
    S = S - floor(gw_rnd() * (5 - 3) + 3);
    printf("%g M.P.H.\n", S);
    goto label_1030;
label_1130:
    S = S + floor(gw_rnd() * (10 - 5) + 5);
    goto label_1080;
label_1150:
    S = S - floor(gw_rnd() * (10 - 5) + 5);
    goto label_1110;
label_1110:
    printf("%g M.P.H.\n", S);
    goto label_1030;
label_1170:
    S = S + floor(gw_rnd() * (4 - 1) + 1);
    goto label_1110;
label_1190:
    S = S - floor(gw_rnd() * (4 - 1) + 1);
    goto label_1110;
label_1210:
    printf("***CHEAT\n");
    if (gw_rnd() < 0.7) goto label_1260;
    printf("YOU MADE IT! \n");
    T = T + 1.5;
    goto label_640; // RETURN
label_1260:
    printf("AN OFFICIAL CAUGHT YOU!\n");
    printf("YOU TOOK %g SECONDS.\n", T + gw_rnd());
    goto label_740;
label_1290:
    if (gw_rnd() < ((S - Q) * 0.1) + 0.2) goto label_1320;
    printf("YOU WENT OVER THE MAXIMUM SPEED AND MADE IT!\n"); 
    goto label_640; // RETURN
label_1320:
    printf("YOU WENT OVER THE MAXIMUM SPEED AND ");
    if (gw_rnd() < 0.5) goto label_1370;
    printf("WIPED OUT!\n");
label_1350:
    printf("YOU TOOK %g SECONDS\n", T + gw_rnd());
    goto label_740;
label_1370:
    printf("SNAGGED A FLAG!\n");
    goto label_1350;

label_640:
    if (S < 7) goto label_1390;
    T = T + (Q - S + 1);
    if (S > Q) goto label_1630;
label_670:
    O++; goto label_530;

label_680:
    printf("\nYOU TOOK %g SECONDS.\n", T + gw_rnd());
    M = T;
    M = M / V;
    if (M < 1.5 - (A * 0.1)) goto label_1650;
    if (M < 2.9 - (A * 0.1)) goto label_1680;
    if (M < 4.4 - (A * 0.01)) goto label_1710;
label_740:
    printf("\nDO YOU WANT TO RACE AGAIN? ");
    flush_input(); // After scanf earlier
label_740_input:
    input_str(B_str);
    if (strcmp(B_str, "NO") == 0) goto label_1740;
    if (strcmp(B_str, "YES") == 0) goto label_480;
    printf("PLEASE TYPE 'YES' OR 'NO'\n");
    goto label_740_input;

label_970:
    printf("YOU'VE TAKEN %g SECONDS.\n", T + gw_rnd());
    goto label_580;

label_1390:
    printf("LET'S BE REALISTIC, OK?  LET'S GO BACK AND TRY AGAIN...\n");
    S = S1;
    goto label_550;
label_1420:
    printf("WHAT?\n");
    goto label_580;

label_1440:
    flush_input(); // Clean up newline before string input
    printf("\n");
    printf("TYPE \"INS\" FOR INSTRUCTIONS\n");
    printf("TYPE \"MAX\" FOR APPROXIMATE MAXIMUM SPEEDS\n");
    printf("TYPE \"RUN\" FOR THE BEGINNING OF THE RACE\n");
label_1470:
    printf("COMMAND--");
    input_str(A_str);
    if (strcmp(A_str, "INS") == 0) goto label_820;
    if (strcmp(A_str, "MAX") == 0) goto label_1550;
    if (strcmp(A_str, "RUN") == 0) goto label_410;
    printf("\"%s\" IS AN ILLEGAL COMMAND--RETRY\n", A_str);
    goto label_1470;

label_1550:
    printf("GATE MAX\n");
    printf(" #  M.P.H.\n");
    printf("----------\n");
    do_restore(); 
    for (B_idx = 1; B_idx <= V; B_idx++) {
        Q = read_data();
        printf("%d  %g\n", B_idx, Q);
    }
    goto label_1470;

label_1630:
    T = T + 0.5;
    goto label_670;

label_1650:
    printf("YOU WON A GOLD MEDAL!\n");
    G[1] = G[1] + 1;
    goto label_1730;
label_1680:
    printf("YOU WON A SILVER MEDAL\n");
    S_arr[1] = S_arr[1] + 1;
    goto label_1730;
label_1710:
    printf("YOU WON A BRONZE MEDAL\n");
    B_arr[1] = B_arr[1] + 1;
label_1730:
    goto label_740;

label_1740:
    printf("THANKS FOR THE RACE\n");
    if (G[1] >= 1) printf("GOLD MEDALS:%g\n", G[1]);
    if (S_arr[1] >= 1) printf("SILVER MEDALS:%g\n", S_arr[1]);
    if (B_arr[1] >= 1) printf("BRONZE MEDALS:%g\n", B_arr[1]);
    exit(0);

label_820:
    printf("\n");
    printf("*** SLALOM: THIS IS THE 1976 WINTER OLYMPIC GIANT SLALOM.  YOU ARE\n");
    printf("            THE AMERICAN TEAM'S ONLY HOPE OF A GOLD MEDAL.\n\n");
    printf("     0 -- TYPE THIS IS YOU WANT TO SEE HOW LONG YOU'VE TAKEN.\n");
    printf("     1 -- TYPE THIS IF YOU WANT TO SPEED UP A LOT.\n");
    printf("     2 -- TYPE THIS IF YOU WANT TO SPEED UP A LITTLE.\n");
    printf("     3 -- TYPE THIS IF YOU WANT TO SPEED UP A TEENSY.\n");
    printf("     4 -- TYPE THIS IF YOU WANT TO KEEP GOING THE SAME SPEED.\n");
    printf("     5 -- TYPE THIS IF YOU WANT TO CHECK A TEENSY.\n");
    printf("     6 -- TYPE THIS IF YOU WANT TO CHECK A LITTLE.\n");
    printf("     7 -- TYPE THIS IF YOU WANT TO CHECK A LOT.\n");
    printf("     8 -- TYPE THIS IF YOU WANT TO CHEAT AND TRY TO SKIP A GATE.\n\n");
    printf(" THE PLACE TO USE THESE OPTIONS IS WHEN THE COMPUTER ASKS:\n\n");
    printf("OPTION?\n\n");
    printf("                GOOD LUCK!\n\n");
    goto label_1470;

    return 0;
}
