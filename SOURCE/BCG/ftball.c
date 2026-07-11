#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>
#include <string.h>
#include <ctype.h>
#include "compat.h"

int P = 0;
float X = 0.0f;
float X1 = 0.0f;

int FNF(void) {
    return 1 - 2 * P;
}

float FNG(void) {
    return (float)P * (X1 - X) + (float)(1 - P) * (X - X1);
}

int main(void) {
    gw_randomize();

    char O_str[2][256];
    int S[2] = {0, 0};
    char L_str[21][30];
    char A_str[256];
    
    char *data[] = {
        "KICK","RECEIVE"," YARD ","RUN BACK FOR ","BALL ON ",
        "YARD LINE"," SIMPLE RUN"," TRICKY RUN"," SHORT PASS",
        " LONG PASS","PUNT"," QUICK KICK "," PLACE KICK"," LOSS ",
        " NO GAIN","GAIN "," TOUCHDOWN "," TOUCHBACK ","SAFETY***",
        "JUNK"
    };

    int I, E_idx, D, T = 0, F;
    float Y, R, R1, Y1, X3;
    float Z_in;
    int Z_val, A_val, P3;
    int index;

    for (I = 1; I <= 20; I++) {
        strcpy(L_str[I], data[I - 1]);
    }

    printf("%33sFTBALL\n", "");
    printf("%15sCREATIVE COMPUTING  MORRISTOWN, NEW JERSEY\n\n\n", "");
    printf("THIS IS DARTMOUTH CHAMPIONSHIP FOOTBALL.\n\n");
    printf("YOU WILL QUARTERBACK DARTMOUTH. CALL PLAYS AS FOLLOWS:\n");
    printf("1= SIMPLE RUN; 2= TRICKY RUN; 3= SHORT PASS;\n");
    printf("4= LONG PASS; 5= PUNT; 6= QUICK KICK; 7= PLACE KICK.\n\n");
    
    printf("CHOOSE YOUR OPPONENT? ");
    scanf("%255s", O_str[1]);
    strcpy(O_str[0], "DARTMOUTH");
    printf("\n");

    S[0] = 0; S[1] = 0;
    P = (int)(gw_rnd() * 2.0f);
    printf("%s WON THE TOSS\n", O_str[P]);

    if (P != 0) goto line_440;

line_470:
    printf("DO YOU ELECT TO KICK OR RECEIVE? ");
    scanf("%255s", A_str);
    for (I = 0; A_str[I]; I++) A_str[I] = (char)toupper((unsigned char)A_str[I]);
    printf("\n");

    for (E_idx = 1; E_idx <= 2; E_idx++) {
        if (strcmp(A_str, L_str[E_idx]) == 0) {
            if (E_idx == 2) goto line_580;
            goto line_560;
        }
    }
    printf("INCORRECT ANSWER.  PLEASE TYPE 'KICK' OR 'RECEIVE'\n");
    goto line_470;

line_560:
    P = 1;
    goto line_580;

line_440:
    printf("%s ELECTS TO RECEIVE.\n\n", O_str[1]);

line_580:
    X = 40.0f + (float)(1 - P) * 20.0f;
    Y = (float)((int)(200.0f * powf(gw_rnd() - 0.5f, 3.0f) + 55.0f));
    printf("%g%s KICKOFF\n", Y, L_str[3]);
    X = X - (float)FNF() * Y;

    if (fabs(X - 50.0f) >= 50.0f) goto line_700;

    Y = (float)((int)(50.0f * powf(gw_rnd(), 2.0f)) + (1 - P) * (int)(50.0f * powf(gw_rnd(), 4.0f)));
    X = X + (float)FNF() * Y;
    if (fabs(X - 50.0f) >= 50.0f) goto line_655;

    printf("%g%s RUNBACK\n", Y, L_str[3]);
    goto line_720;

line_655:
    printf("%s", L_str[4]);
    goto line_2600;

line_700:
    printf("TOUCHBACK FOR %s.\n", O_str[P]);
    X = 20.0f + (float)P * 60.0f;

line_720:
    /* GOSUB 800 */
    if (X > 50.0f) goto line_840;
    printf("%s%s %g%s\n", L_str[5], O_str[0], X, L_str[6]);
    goto line_850;
line_840:
    printf("%s%s %g%s\n", L_str[5], O_str[1], 100.0f - X, L_str[6]);
line_850:

    X1 = X;
    D = 1;
    printf("\n\nFIRST DOWN %s***\n\n\n", O_str[P]);

line_860:
    T = T + 1;
    if (T == 30) goto line_1060;
    if (T < 50) goto line_940;
    if (gw_rnd() > 0.2f) goto line_940;

    printf("END OF GAME  ***\n");
    printf("FINAL SCORE:  %s: %d  %s: %d\n", O_str[0], S[0], O_str[1], S[1]);
    return 0;

line_940:
    if (P == 1) goto line_1870;

line_950:
    printf("NEXT PLAY? ");
    scanf("%f", &Z_in);
    
    Z_val = (int)Z_in;
    if ((float)Z_val != Z_in) goto line_990;
    if (abs(Z_val - 4) <= 3) goto line_1010;

line_990:
    printf("ILLEGAL PLAY NUMBER, RETYPE\n");
    goto line_950;

line_1010:
    F = 0;
    printf("%s.  ", L_str[Z_val + 6]);
    R = gw_rnd() * (0.98f + (float)FNF() * 0.02f);
    R1 = gw_rnd();

    switch (Z_val) {
        case 1: goto line_1110;
        case 2: goto line_1150;
        case 3: goto line_1260;
        case 4: goto line_1480;
        case 5: goto line_1570;
        case 6: goto line_1570;
        case 7: goto line_1680;
    }

line_1060:
    if (gw_rnd() > 1.0f / 3.0f) goto line_940;
    printf("GAME DELAYED.  DOG ON FIELD.\n\n");
    goto line_940;

line_1110:
    Y = (float)((int)(24.0f * powf(R - 0.5f, 3.0f) + 3.0f));
    if (gw_rnd() < 0.05f) goto line_1180;
    goto line_2190;

line_1150:
    Y = (float)((int)(20.0f * R - 5.0f));
    if (gw_rnd() > 0.1f) goto line_2190;

line_1180:
    F = -1;
    X3 = X;
    X = X + (float)FNF() * Y;
    if (fabs(X - 50.0f) >= 50.0f) goto line_1240;
    printf("***  FUMBLE AFTER ");
    goto line_2230;

line_1240:
    printf("***  FUMBLE.\n");
    goto line_2450;

line_1260:
    Y = (float)((int)(60.0f * powf(R1 - 0.5f, 3.0f) + 10.0f));
    if (R < 0.05f) goto line_1330;
    if (R < 0.15f) goto line_1390;
    if (R < 0.55f) goto line_1420;

line_1310:
    printf("COMPLETE.  ");
    goto line_2190;

line_1330:
    if (D == 4) goto line_1420;
    printf("INTERCEPTED.\n");
line_1350:
    F = -1;
    X = X + (float)FNF() * Y;
    if (fabs(X - 50.0f) >= 50.0f) goto line_2450;
    goto line_2300;

line_1390:
    printf("PASSER TACKLED.  ");
    Y = -(float)((int)(10.0f * R1));
    goto line_2190;

line_1420:
    Y = 0;
    if (gw_rnd() < 0.3f) goto line_1460;
    printf("INCOMPLETE.  ");
    goto line_2190;

line_1460:
    printf("BATTED DOWN.  ");
    goto line_2190;

line_1480:
    Y = (float)((int)(160.0f * powf(R1 - 0.5f, 3.0f) + 30.0f));
    if (R < 0.1f) goto line_1330;
    if (R < 0.3f) goto line_1540;
    if (R < 0.75f) goto line_1420;
    goto line_1310;

line_1540:
    printf("PASSER TACKLED.  ");
    Y = -(float)((int)(15.0f * R1 + 3.0f));
    goto line_2190;

line_1570:
    Y = (float)((int)(100.0f * powf(R - 0.5f, 3.0f) + 35.0f));
    if (D == 4) goto line_1610;
    Y = (float)((int)(Y * 1.3f));

line_1610:
    printf("%g%s PUNT\n", Y, L_str[3]);
    if (fabs(X + Y * (float)FNF() - 50.0f) >= 50.0f) goto line_1670;
    if (D < 4) goto line_1670;
    Y1 = (float)((int)(powf(R1, 2.0f) * 20.0f));
    printf("%g%s RUN BACK\n", Y1, L_str[3]);
    Y = Y - Y1;
line_1670:
    goto line_1350; /* 1350: F=-1 ... */

line_1680:
    Y = (float)((int)(100.0f * powf(R - 0.5f, 3.0f) + 35.0f));
    if (R1 > 0.15f) goto line_1740;
    printf("KICK IS BLOCKED  ***\n");
    X = X - 5.0f * (float)FNF();
    P = 1 - P;
    goto line_720;

line_1740:
    X = X + (float)FNF() * Y;
    if (fabs(X - 50.0f) >= 60.0f) goto line_1810;
    printf("KICK IS SHORT.\n");
    if (fabs(X - 50.0f) >= 50.0f) goto line_2710;
    P = 1 - P;
    goto line_630;

line_630: /* From line 1800 */
    Y = (float)((int)(50.0f * powf(gw_rnd(), 2.0f)) + (1 - P) * (int)(50.0f * powf(gw_rnd(), 4.0f)));
    X = X + (float)FNF() * Y;
    if (fabs(X - 50.0f) >= 50.0f) goto line_655;
    printf("%g%s RUNBACK\n", Y, L_str[3]);
    goto line_720;

line_1810:
    if (R1 > 0.5f) goto line_1840;
    printf("KICK IS OFF TO THE SIDE.\n");
    goto line_2710;

line_1840:
    printf("FIELD GOAL ***\n");
    S[P] = S[P] + 3;
    goto line_2640;

line_1870:
    if (D > 1) goto line_1940;
    if (gw_rnd() > 1.0f / 3.0f) goto line_1920;
    Z_val = 3; goto line_1010;
line_1920:
    Z_val = 1; goto line_1010;
line_1940:
    if (D == 4) goto line_2090;
    if (10.0f + X - X1 < 5.0f) goto line_1890;
line_1890:
    if (gw_rnd() > 1.0f / 3.0f) goto line_1920;
    Z_val = 3; goto line_1010;

    /* 1960 IF X<5 THEN 1890 */
    if (X < 5.0f) goto line_1890;
    if (X <= 10.0f) goto line_2160;
    if (X > X1) goto line_2020;
line_1990:
    A_val = (int)(2.0f * gw_rnd());
    Z_val = 2 + A_val * 2;
    goto line_1010;
line_2020:
    if (D < 3) goto line_1990;
    if (X < 45.0f) goto line_1990;
    if (gw_rnd() > 1.0f / 4.0f) goto line_2070;
    Z_val = 6; goto line_1010;
line_2070:
    Z_val = 4; goto line_1010;
line_2090:
    if (X > 30.0f) goto line_2140;
    if (10.0f + X - X1 < 3.0f) goto line_1890;
    if (X < 3.0f) goto line_1890;
    Z_val = 7; goto line_1010;
line_2140:
    Z_val = 5; goto line_1010;
line_2160:
    A_val = (int)(2.0f * gw_rnd());
    Z_val = 2 + A_val; goto line_1010;

line_2190:
    X3 = X;
    X = X + (float)FNF() * Y;
    if (fabs(X - 50.0f) >= 50.0f) goto line_2450;

line_2230: /* Wait, label was missing? It's fine here */
    if (Y == 0.0f) goto line_2250;
    printf("%g%s", fabs(Y), L_str[3]);
line_2250:
    if (Y > 0) printf("%s\n", L_str[16]);
    else if (Y < 0) printf("%s\n", L_str[14]);
    else printf("%s\n", L_str[15]);

    if (fabs(X3 - 50.0f) > 40.0f) goto line_2300;
    if (gw_rnd() < 0.1f) goto line_2860;

line_2300:
    /* GOSUB 800 */
    if (X > 50.0f) {
        printf("%s%s %g%s\n", L_str[5], O_str[1], 100.0f - X, L_str[6]);
    } else {
        printf("%s%s %g%s\n", L_str[5], O_str[0], X, L_str[6]);
    }

    if (F == 0) goto line_2340;
line_2320:
    P = 1 - P;
    goto line_740;

line_2340:
    if (FNG() >= 10.0f) goto line_740;
    if (D == 4) goto line_2320;
    D = D + 1;
    printf("DOWN: %d     ", D);
    if ((X1 - 50.0f) * (float)FNF() < 40.0f) goto line_2410;
    printf("GOAL TO GO\n");
    goto line_2420;
line_2410:
    printf("YARDS TO GO: %g\n", 10.0f - FNG());
line_2420:
    printf("\n\n");
    goto line_860;

line_740:
    X1 = X;
    D = 1;
    printf("\n\nFIRST DOWN %s***\n\n\n", O_str[P]);
    goto line_860;

line_2450:
    E_idx = (X >= 100.0f) ? 1 : 0;
    
    index = 1 + E_idx - F * 2 + P * 4;
    switch (index) {
        case 1: goto line_2510;
        case 2: goto line_2590;
        case 3: goto line_2760;
        case 4: goto line_2710;
        case 5: goto line_2590;
        case 6: goto line_2510;
        case 7: goto line_2710;
        case 8: goto line_2760;
    }

line_2510:
    S[1 - P] = S[1 - P] + 2;
    printf("%s\n", L_str[19]);
    /* GOSUB 2800 */
    printf("\nSCORE:  %d TO %d\n\n\n", S[0], S[1]);
    printf("%s KICKS OFF FROM ITS 20 YARD LINE.\n", O_str[P]);
    X = 20.0f + (float)P * 60.0f;
    P = 1 - P;
    goto line_590; /* 590 LET Y=INT... */
line_590:
    Y = (float)((int)(200.0f * powf(gw_rnd() - 0.5f, 3.0f) + 55.0f));
    printf("%g%s KICKOFF\n", Y, L_str[3]);
    X = X - (float)FNF() * Y;
    if (fabs(X - 50.0f) >= 50.0f) goto line_700;
    Y = (float)((int)(50.0f * powf(gw_rnd(), 2.0f)) + (1 - P) * (int)(50.0f * powf(gw_rnd(), 4.0f)));
    X = X + (float)FNF() * Y;
    if (fabs(X - 50.0f) >= 50.0f) goto line_655;
    printf("%g%s RUNBACK\n", Y, L_str[3]);
    goto line_720;

line_2590:
line_2600:
    printf("%s***\n", L_str[17]);
    if (gw_rnd() > 0.8f) goto line_2680;
    S[P] = S[P] + 7;
    printf("KICK IS GOOD.\n");
line_2640:
    /* GOSUB 2800 */
    printf("\nSCORE:  %d TO %d\n\n\n", S[0], S[1]);
    printf("%s KICKS OFF\n", O_str[P]);
    P = 1 - P;
    goto line_580;

line_2680:
    printf("KICK IS OFF TO THE SIDE\n");
    S[P] = S[P] + 6;
    goto line_2640;

line_2710:
    printf("%s\n", L_str[18]);
    P = 1 - P;
    X = 20.0f + (float)P * 60.0f;
    goto line_720;

line_2760:
    printf("%sFOR %s***\n", L_str[17], O_str[1 - P]);
    P = 1 - P;
    goto line_2600;

line_2860:
    P3 = (int)(2.0f * gw_rnd());
    printf("%s OFFSIDES -- PENALTY OF 5 YARDS.\n\n\n", O_str[P3]);
    if (P3 == 0) goto line_2980;

line_2930:
    printf("DO YOU ACCEPT THE PENALTY? ");
    scanf("%255s", A_str);
    for (I = 0; A_str[I]; I++) A_str[I] = (char)toupper((unsigned char)A_str[I]);
    if (strcmp(A_str, "NO") == 0) goto line_2300;
    if (strcmp(A_str, "YES") == 0) goto line_3110;
    printf("TYPE 'YES' OR 'NO'\n");
    goto line_2930;

line_2980:
    if (P == 1) goto line_3040;
    if (Y <= 0.0f) goto line_3080;
    if (F < 0) goto line_3080;
    if (FNG() < 3.0f * D - 2.0f) goto line_3080;
    goto line_3100;

line_3040:
    if (Y <= 5.0f) goto line_3100;
    if (F < 0) goto line_3100;
    if (D < 4) goto line_3080;
    if (FNG() < 10.0f) goto line_3100;

line_3080:
    printf("PENALTY REFUSED.\n");
    goto line_2300;

line_3100:
    printf("PENALTY ACCEPTED.\n");

line_3110:
    F = 0;
    D = D - 1;
    if (P != P3) goto line_3160;
    X = X3 - (float)FNF() * 5.0f;
    goto line_2300;

line_3160:
    X = X3 + (float)FNF() * 5.0f;
    goto line_2300;
}
