#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "compat.h"

// Hammurabi
// A C17 translation of the original GW-BASIC program.

int get_input(void) {
    char buf[256];
    if (fgets(buf, sizeof(buf), stdin)) {
        return (int)strtol(buf, NULL, 10);
    }
    return 0;
}

void print_no_grain(int S) {
    printf("HAMURABI:  THINK AGAIN.  YOU HAVE ONLY\n");
    printf("%d BUSHELS OF GRAIN.  NOW THEN,\n", S);
}

void print_no_acres(int A) {
    printf("HAMURABI:  THINK AGAIN.  YOU OWN ONLY %d ACRES.  NOW THEN,\n", A);
}

int get_rand_C(void) {
    return (int)(gw_rnd() * 5.0f) + 1;
}

void game_loop(void) {
    int D1 = 0, P1 = 0;
    int Z = 0, P = 95, S = 2800, H = 3000, E = H - S;
    int Y = 3, A = H / Y, I = 5, Q = 1;
    int D = 0, C = 0, L = 0, N = 0;

    printf("TRY YOUR HAND AT GOVERNING ANCIENT SUMERIA\n");
    printf("FOR A TEN-YEAR TERM OF OFFICE.\n\n");

label_210:
    D = 0;

label_215:
    Z = Z + 1;
    printf("\n\n\nHAMURABI:  I BEG TO REPORT TO YOU,\n");
    printf("IN YEAR %d, %d PEOPLE STARVED, %d CAME TO THE CITY,\n", Z, D, I);
    P = P + I;

    if (Q > 0) goto label_230;

// label_228:
    P = P / 2;
    printf("A HORRIBLE PLAGUE STRUCK!  HALF THE PEOPLE DIED.\n");

label_230:
    printf("POPULATION IS NOW %d\n", P);
    printf("THE CITY NOW OWNS %d ACRES.\n", A);
    printf("YOU HARVESTED %d BUSHELS PER ACRE.\n", Y);
    printf("THE RATS ATE %d BUSHELS.\n", E);
    printf("YOU NOW HAVE %d BUSHELS IN STORE.\n\n", S);

    if (Z == 11) goto label_860;

// label_310:
    C = (int)(10.0f * gw_rnd());
    Y = C + 17;
    printf("LAND IS TRADING AT %d BUSHELS PER ACRE.\n", Y);

label_320:
    printf("HOW MANY ACRES DO YOU WISH TO BUY? ");
    Q = get_input();
    if (Q < 0) goto label_850;
    if (Y * Q <= S) goto label_330;
    print_no_grain(S);
    goto label_320;

label_330:
    if (Q == 0) goto label_340;
    A = A + Q;
    S = S - Y * Q;
    C = 0;
    goto label_400;

label_340:
    printf("HOW MANY ACRES DO YOU WISH TO SELL? ");
    Q = get_input();
    if (Q < 0) goto label_850;
    if (Q < A) goto label_350;
    print_no_acres(A);
    goto label_340;

label_350:
    A = A - Q;
    S = S + Y * Q;
    C = 0;

label_400:
    printf("\n");

label_410:
    printf("HOW MANY BUSHELS DO YOU WISH TO FEED YOUR PEOPLE? ");
    Q = get_input();
    if (Q < 0) goto label_850;
    if (Q <= S) goto label_430;
    print_no_grain(S);
    goto label_410;

label_430:
    S = S - Q;
    C = 1;
    printf("\n");

label_440:
    printf("HOW MANY ACRES DO YOU WISH TO PLANT WITH SEED? ");
    D = get_input();
    if (D == 0) goto label_511;
    if (D < 0) goto label_850;
    if (D <= A) goto label_450;
    print_no_acres(A);
    goto label_440;

label_450:
    if (D / 2 <= S) goto label_455;
    print_no_grain(S);
    goto label_440;

label_455:
    if (D < 10 * P) goto label_510;
    printf("BUT YOU HAVE ONLY %d PEOPLE TO TEND THE FIELDS!  NOW THEN,\n", P);
    goto label_440;

label_510:
    S = S - (D / 2);

label_511:
    C = get_rand_C();
    Y = C;
    H = D * Y;
    E = 0;
    C = get_rand_C();

    if (C / 2 != (C + 1) / 2) goto label_530; // Equivalent to checking if C is odd? No, original: IF INT(C/2)<>C/2. Wait, INT(C/2) is integer division. If C is int, C/2 != C/2.0. So checking if C is odd.
    // In C, `if (C % 2 != 0)` means C is odd.
    // Original: `IF INT(C/2)<>C/2 THEN 530`. Since C is integer, C/2 is integer. So this in BASIC means `C / 2.0 != INT(C / 2.0)`. So if C is odd, goto 530.
    // If C is even, Rats are running wild.
    if (C % 2 != 0) goto label_530;

    E = S / C;

label_530:
    S = S - E + H;
    C = get_rand_C();
    I = (int)((float)C * (20.0f * A + S) / P / 100.0f + 1.0f);
    C = Q / 20;
    Q = (int)(10.0f * (2.0f * gw_rnd() - 0.3f));

    if (P < C) goto label_210;

    D = P - C;
    if (D > 0.45f * P) goto label_560;

    P1 = ((Z - 1) * P1 + D * 100 / P) / Z;
    P = C;
    D1 = D1 + D;
    goto label_215;

label_560:
    printf("\nYOU STARVED %d PEOPLE IN ONE YEAR!!!\n", D);
    printf("DUE TO THIS EXTREME MISMANAGEMENT YOU HAVE NOT ONLY\n");
    printf("BEEN IMPEACHED AND THROWN OUT OF OFFICE BUT YOU HAVE\n");
    printf("ALSO BEEN DECLARED NATIONAL FINK!!!!\n");
    goto label_990;

label_850:
    printf("\nHAMURABI:  I CANNOT DO WHAT YOU WISH.\n");
    printf("GET YOURSELF ANOTHER STEWARD!!!!!\n");
    goto label_990;

label_860:
    printf("IN YOUR 10-YEAR TERM OF OFFICE, %d PERCENT OF THE\n", P1);
    printf("POPULATION STARVED PER YEAR ON THE AVERAGE, I.E. A TOTAL OF\n");
    printf("%d PEOPLE DIED!!\n", D1);
    L = A / P;
    printf("YOU STARTED WITH 10 ACRES PER PERSON AND ENDED WITH\n");
    printf("%d ACRES PER PERSON.\n\n", L);

    if (P1 > 33) goto label_565;
    if (L < 7) goto label_565;
    if (P1 > 10) goto label_940;
    if (L < 9) goto label_940;
    if (P1 > 3) goto label_960;
    if (L < 10) goto label_960;

    printf("A FANTASTIC PERFORMANCE!!!  CHARLEMANGE, DISRAELI, AND\n");
    printf("JEFFERSON COMBINED COULD NOT HAVE DONE BETTER!\n");
    goto label_990;

label_565:
    printf("DUE TO THIS EXTREME MISMANAGEMENT YOU HAVE NOT ONLY\n");
    printf("BEEN IMPEACHED AND THROWN OUT OF OFFICE BUT YOU HAVE\n");
    printf("ALSO BEEN DECLARED NATIONAL FINK!!!!\n");
    goto label_990;

label_940:
    printf("YOUR HEAVY-HANDED PERFORMANCE SMACKS OF NERO AND IVAN IV.\n");
    printf("THE PEOPLE (REMAINING) FIND YOU AN UNPLEASANT RULER, AND,\n");
    printf("FRANKLY, HATE YOUR GUTS!!\n");
    goto label_990;

label_960:
    printf("YOUR PERFORMANCE COULD HAVE BEEN SOMEWHAT BETTER, BUT\n");
    printf("REALLY WASN'T TOO BAD AT ALL. %d PEOPLE\n", (int)(P * 0.8f * gw_rnd()));
    printf("WOULD DEARLY LIKE TO SEE YOU ASSASSINATED BUT WE ALL HAVE OUR\n");
    printf("TRIVIAL PROBLEMS.\n");

label_990:
    printf("\n");
    for (N = 1; N <= 10; N++) {
        printf("\a");
    }
    printf("SO LONG FOR NOW.\n\n");
}

int main(void) {
    gw_randomize();

    printf("%*sHAMURABI\n", 32, "");
    printf("%*sCREATIVE COMPUTING  MORRISTOWN, NEW JERSEY\n\n\n\n", 15, "");

    game_loop();
    return 0;
}
