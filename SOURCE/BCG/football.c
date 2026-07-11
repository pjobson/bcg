#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>
#include <string.h>
#include <ctype.h>
#include "compat.h"

int main(void) {
    gw_randomize();

    int A[21], B[21], C[41];
    float H[3], T_arr[3], W[3], X_arr[3], Y_arr[3], Z[3];
    float D_arr[3];
    char M_str[3][10];
    char P_str[21][30];
    char A_str[256];
    
    int data1[] = {17,8,4,14,19,3,10,1,7,11,15,9,5,20,13,18,16,2,12,6};
    int data2[] = {20,2,17,5,8,18,12,11,1,4,19,14,10,7,9,15,6,13,16,3};
    char *data3[] = {
        "PITCHOUT","TRIPLE REVERSE","DRAW","QB SNEAK","END AROUND",
        "DOUBLE REVERSE","LEFT SWEEP","RIGHT SWEEP","OFF TACKLE",
        "WISHBONE OPTION","FLARE PASS","SCREEN PASS",
        "ROLL OUT OPTION","RIGHT CURL","LEFT CURL","WISHBONE OPTION",
        "SIDELINE PASS","HALF-BACK OPTION","RAZZLE-DAZZLE","BOMB!!!!"
    };

    float E = 0.0f;
    int I, N, L;
    int T_team = 1;
    int data_idx = 0;
    int loop_Z, loop_X;
    float P = 0.0f, K = 0.0f, S = 0.0f, D_down = 1.0f, C_logic = 0.0f;
    float U, P1, P2, Y, G, Q, R, F;

    for (I = 0; I < 3; I++) {
        H[I] = 0; T_arr[I] = 0; W[I] = 0; X_arr[I] = 0; Y_arr[I] = 0; Z[I] = 0; D_arr[I] = 0;
    }
    for (I = 0; I < 21; I++) { A[I] = 0; B[I] = 0; }
    for (I = 0; I < 41; I++) { C[I] = 0; }

    printf("%32sFOOTBALL\n", "");
    printf("%15sCREATIVE COMPUTING  MORRISTOWN, NEW JERSEY\n\n\n\n", "");
    printf("PRESENTING N.F.U. FOOTBALL (NO FORTRAN USED)\n\n\n");

line_150:
    printf("DO YOU WANT INSTRUCTIONS? ");
    scanf("%255s", A_str);
    for (I = 0; A_str[I]; I++) A_str[I] = (char)toupper((unsigned char)A_str[I]);

    if (strcmp(A_str, "NO") == 0) goto line_290;
    if (strcmp(A_str, "YES") != 0) goto line_150;

    printf("THIS IS A FOOTBALL GAME FOR TWO TEAMS IN WHICH PLAYERS MUST\n");
    printf("PREPARE A TAPE WITH A DATA STATEMENT (1770 FOR TEAM 1,\n");
    printf("1780 FOR TEAM 2) IN WHICH EACH TEAM SCRAMBLES NOS. 1-20\n");
    printf("THESE NUMBERS ARE THEN ASSIGNED TO TWENTY GIVEN PLAYS.\n");
    printf("A LIST OF NOS. AND THEIR PLAYS IS PROVIDED WITH\n");
    printf("BOTH TEAMS HAVING THE SAME PLAYS. THE MORE SIMILAR THE\n");
    printf("PLAYS THE LESS YARDAGE GAINED.  SCORES ARE GIVEN\n");
    printf("WHENEVER SCORES ARE MADE. SCORES MAY ALSO BE OBTAINED\n");
    printf("BY INPUTTING 99,99 FOR PLAY NOS. TO PUNT OR ATTEMPT A\n");
    printf("FIELD GOAL, INPUT 77,77 FOR PLAY NUMBERS. QUESTIONS WILL BE\n");
    printf("ASKED THEN. ON 4TH DOWN, YOU WILL ALSO BE ASKED WHETHER\n");
    printf("YOU WANT TO PUNT OR ATTEMPT A FIELD GOAL. IF THE ANSWER TO\n");
    printf("BOTH QUESTIONS IS NO IT WILL BE ASSUMED YOU WANT TO\n");
    printf("TRY AND GAIN YARDAGE. ANSWER ALL QUESTIONS YES OR NO.\n");
    printf("THE GAME IS PLAYED UNTIL PLAYERS TERMINATE (CONTROL-C).\n");
    printf("PLEASE PREPARE A TAPE AND RUN.\n");
    return 0;

line_290:
    printf("\n\nPLEASE INPUT SCORE LIMIT ON GAME? ");
    scanf("%f", &E);

    for (I = 1; I <= 40; I++) {
        if (I <= 20) N = data1[I - 1];
        else N = data2[I - 21];

        if (I > 20) goto line_350;
        A[N] = I;
        goto line_360;
line_350:
        B[N] = I - 20;
line_360:
        C[I] = N;
    }

    for (I = 1; I <= 20; I++) {
        strcpy(P_str[I], data3[I - 1]);
    }

    L = 0; T_team = 1;

line_410:
    printf("TEAM %d PLAY CHART\n", T_team);
    printf("NO.      PLAY\n");
    for (I = 1; I <= 20; I++) {
        printf("%d      %s\n", C[I + L], P_str[I]);
    }

    if (L == 20) goto line_690;

    L = L + 20; T_team = 2;
    printf("\nTEAR OFF HERE----------------------------------------------\n");
    for (loop_X = 1; loop_X <= 11; loop_X++) printf("\n");
    for (loop_Z = 1; loop_Z <= 3000; loop_Z++) { /* spin wait */ }
    goto line_410;

line_690:
    D_arr[1] = 0; D_arr[2] = 3;
    strcpy(M_str[1], "--->"); strcpy(M_str[2], "<---");
    H[1] = 0; H[2] = 0; T_arr[1] = 2; T_arr[2] = 1;
    W[1] = -1; W[2] = 1; X_arr[1] = 100; X_arr[2] = 0;
    Y_arr[1] = 1; Y_arr[2] = -1; Z[1] = 0; Z[2] = 100;

    /* GOSUB 1910 */
    printf("TEAM 1 [0   10   20   30   40   50   60   70   80   90");
    printf("   100] TEAM 2\n\n");

    printf("TEAM 1 DEFENDS 0 YD GOAL -- TEAM 2 DEFENDS 100 YD GOAL.\n");
    T_team = (int)(2.0f * gw_rnd() + 1.0f);
    printf("\n\nTHE COIN IS FLIPPED\n");

line_765:
    P = X_arr[T_team] - Y_arr[T_team] * 40.0f;
    /* GOSUB 1860 */
    for (loop_X = 1; loop_X <= 72; loop_X++) printf("+");
    printf("\n\n\nTEAM %d RECEIVES KICK-OFF\n", T_team);

line_780:
    K = (float)((int)(26.0f * gw_rnd() + 40.0f));
line_790:
    P = P - Y_arr[T_team] * K;

    if (W[T_team] * P < Z[T_team] + 10.0f) goto line_810;
    printf("\n\nBALL WENT OUT OF ENDZONE --AUTOMATIC TOUCHBACK--\n");
    goto line_870;

line_810:
    printf("BALL WENT %g YARDS.  NOW ON %g\n", K, P);
    /* GOSUB 1900 */
    for(I=0; I < (int)(D_arr[T_team] + 5.0f + P / 2.0f); I++) printf(" ");
    printf("%s\n", M_str[T_team]);

line_830:
    printf("TEAM %d DO YOU WANT TO RUNBACK? ", T_team);
    scanf("%255s", A_str);
    for (I = 0; A_str[I]; I++) A_str[I] = (char)toupper((unsigned char)A_str[I]);

    if (strcmp(A_str, "YES") == 0) goto line_1430;
    if (strcmp(A_str, "NO") != 0) goto line_830;

    if (W[T_team] * P < Z[T_team]) goto line_880;

line_870:
    P = Z[T_team] - W[T_team] * 20.0f;

line_880:
    D_down = 1; S = P;
line_885:
    for (I = 1; I <= 72; I++) printf("=");
    printf("\n\nTEAM %d DOWN %g ON %g\n", T_team, D_down, P);

    if (D_down != 1) goto line_900;
    if (Y_arr[T_team] * (P + Y_arr[T_team] * 10.0f) >= X_arr[T_team]) goto line_898;
    C_logic = 4; goto line_900;
line_898:
    C_logic = 8;
line_900:
    if (C_logic == 8) goto line_904;
    for(I=0; I<27; I++) printf(" ");
    printf("%g YARDS TO 1ST DOWN\n", 10.0f - (Y_arr[T_team] * P - Y_arr[T_team] * S));
    goto line_910;
line_904:
    for(I=0; I<27; I++) printf(" ");
    printf("%g YARDS\n", X_arr[T_team] - Y_arr[T_team] * P);

line_910:
    /* GOSUB 1900 */
    for(I=0; I < (int)(D_arr[T_team] + 5.0f + P / 2.0f); I++) printf(" ");
    printf("%s\n", M_str[T_team]);
    if (D_down == 4) goto line_1180;

line_920:
    U = (float)((int)(3.0f * gw_rnd() - 1.0f));
    goto line_940;

line_936:
    printf("ILLEGAL PLAY NUMBER, CHECK AND\n");

line_940:
    printf("INPUT OFFENSIVE PLAY, DEFENSIVE PLAY? ");
    if (T_team == 2) goto line_970;
    scanf("%f,%f", &P1, &P2);
    goto line_975;
line_970:
    scanf("%f,%f", &P2, &P1);

line_975:
    if (P1 == 77.0f) goto line_1180;
    if (P1 > 20.0f) goto line_1800;
    if (P1 < 1.0f) goto line_1800;
    if (P2 > 20.0f) goto line_1800;
    if (P2 < 1.0f) goto line_1800;

    P1 = (float)((int)P1); P2 = (float)((int)P2);
    Y = (float)((int)(abs(A[(int)P1] - B[(int)P2]) / 19.0f * ((X_arr[T_team] - Y_arr[T_team] * P + 25.0f) * gw_rnd() - 15.0f)));

    printf("\n");
    if (T_team == 2) goto line_1015;
    if (A[(int)P1] < 11) goto line_1048;
    goto line_1020;
line_1015:
    if (B[(int)P2] < 11) goto line_1048;

line_1020:
    if (U != 0.0f) goto line_1035;
    printf("PASS INCOMPLETE TEAM %d\n", T_team);
    Y = 0; goto line_1050;

line_1035:
    G = gw_rnd(); if (G > 0.025f) goto line_1040;
    if (Y > 2.0f) goto line_1045;
line_1040:
    printf("QUARTERBACK SCRAMBLED\n"); goto line_1050;
line_1045:
    printf("PASS COMPLETED\n"); goto line_1050;
line_1048:
    printf("THE BALL WAS RUN\n");

line_1050:
    P = P - W[T_team] * Y;
    printf("\n\nNET YARDS GAINED ON DOWN %g ARE %g\n", D_down, Y);
    G = gw_rnd(); if (G > 0.025f) goto line_1110;
    
    printf("\n\n** LOSS OF POSSESSION FROM TEAM %d TO TEAM %d\n", T_team, (int)T_arr[T_team]);
    /* GOSUB 1850 */
    printf("\n");
    printf("\n"); T_team = (int)T_arr[T_team]; goto line_830;

line_1110:
    if (Y_arr[T_team] * P >= X_arr[T_team]) goto line_1320;
    if (W[T_team] * P >= Z[T_team]) goto line_1230;
    if (Y_arr[T_team] * P - Y_arr[T_team] * S >= 10.0f) goto line_880;
    
    D_down = D_down + 1; if (D_down != 5) goto line_885;

    printf("\n\nCONVERSION UNSUCCESSFUL TEAM %d\n", T_team); T_team = (int)T_arr[T_team];
    /* GOSUB 1850 */
    printf("\n");
    goto line_880;

line_1180:
    printf("DOES TEAM %d WANT TO PUNT? ", T_team);
    scanf("%255s", A_str);
    for (I = 0; A_str[I]; I++) A_str[I] = (char)toupper((unsigned char)A_str[I]);
    if (strcmp(A_str, "NO") == 0) goto line_1200;
    if (strcmp(A_str, "YES") != 0) goto line_1180;

    printf("\n\nTEAM %d WILL PUNT\n", T_team); G = gw_rnd(); if (G < 0.025f) goto line_1080;
    /* GOSUB 1850 */
    printf("\n");
    K = (float)((int)(25.0f * gw_rnd() + 35.0f)); T_team = (int)T_arr[T_team]; goto line_790;

line_1080:
    printf("\n\n** LOSS OF POSSESSION FROM TEAM %d TO TEAM %d\n", T_team, (int)T_arr[T_team]);
    /* GOSUB 1850 */
    printf("\n");
    printf("\n"); T_team = (int)T_arr[T_team]; goto line_830;

line_1200:
    printf("DOES TEAM %d WANT TO ATTEMPT A FIELD GOAL? ", T_team);
    scanf("%255s", A_str);
    for (I = 0; A_str[I]; I++) A_str[I] = (char)toupper((unsigned char)A_str[I]);
    if (strcmp(A_str, "YES") == 0) goto line_1640;
    if (strcmp(A_str, "NO") != 0) goto line_1200;
    goto line_920;

line_1230:
    printf("\n\nSAFETY AGAINST TEAM %d **********************OH-OH\n", T_team);
    H[(int)T_arr[T_team]] = H[(int)T_arr[T_team]] + 2;
    /* GOSUB 1810 */
    printf("\n\nTEAM 1 SCORE IS %g\n", H[1]);
    printf("TEAM 2 SCORE IS %g\n\n", H[2]);
    if (H[T_team] < E) goto line_1280;
    printf("TEAM %d WINS*******************\n", T_team); goto line_2000;

line_1280:
    printf("TEAM %d DO YOU WANT TO PUNT INSTEAD OF A KICKOFF? ", T_team);
    scanf("%255s", A_str);
    for (I = 0; A_str[I]; I++) A_str[I] = (char)toupper((unsigned char)A_str[I]);
    P = Z[T_team] - W[T_team] * 20.0f;
    if (strcmp(A_str, "YES") == 0) goto line_1190;
    goto line_780;

line_1190:
    printf("\n\nTEAM %d WILL PUNT\n", T_team); G = gw_rnd(); if (G < 0.025f) goto line_1080;
    /* GOSUB 1850 */
    printf("\n");
    K = (float)((int)(25.0f * gw_rnd() + 35.0f)); T_team = (int)T_arr[T_team]; goto line_790;

line_1320:
    printf("\n\nTOUCHDOWN BY TEAM %d *********************YEA TEAM\n", T_team);
    Q = 7; G = gw_rnd(); if (G > 0.1f) goto line_1380;
    Q = 6; printf("EXTRA POINT NO GOOD\n"); goto line_1390;
line_1380:
    printf("EXTRA POINT GOOD\n");
line_1390:
    H[T_team] = H[T_team] + Q;
    /* GOSUB 1810 */
    printf("\n\nTEAM 1 SCORE IS %g\n", H[1]);
    printf("TEAM 2 SCORE IS %g\n\n", H[2]);
    if (H[T_team] < E) goto line_1420;
    printf("TEAM %d WINS*******************\n", T_team); goto line_2000;

line_1420:
    T_team = (int)T_arr[T_team]; goto line_765;

line_1430:
    K = (float)((int)(9.0f * gw_rnd() + 1.0f));
    R = (float)((int)(((X_arr[T_team] - Y_arr[T_team] * P + 25.0f) * gw_rnd() - 15.0f) / K));
    P = P - W[T_team] * R;
    printf("\n\nRUNBACK TEAM %d %g YARDS\n", T_team, R);
    G = gw_rnd(); if (G < 0.025f) goto line_1080;
    if (Y_arr[T_team] * P >= X_arr[T_team]) goto line_1320;
    if (W[T_team] * P >= Z[T_team]) goto line_1230;
    goto line_880;

line_1640:
    printf("\n\nTEAM %d WILL ATTEMPT A FIELD GOAL\n", T_team);
    G = gw_rnd(); if (G < 0.025f) goto line_1080;
    F = (float)((int)(35.0f * gw_rnd() + 20.0f));
    printf("\n\nKICK IS %g YARDS LONG\n", F);
    P = P - W[T_team] * F; G = gw_rnd();
    if (G < 0.35f) goto line_1735;
    if (Y_arr[T_team] * P < X_arr[T_team]) goto line_1740;

    printf("FIELD GOAL GOOD FOR TEAM %d *********************YEA\n", T_team);
    Q = 3; goto line_1390;

line_1735:
    printf("BALL WENT WIDE\n");
line_1740:
    printf("FIELD GOAL UNSUCCESFUL TEAM %d -----------------TOO BAD\n", T_team);
    /* GOSUB 1850 */
    printf("\n");
    if (Y_arr[T_team] * P < X_arr[T_team] + 10.0f) goto line_1745;
    T_team = (int)T_arr[T_team]; goto line_794; /* 1744 */
line_794:
    if (W[T_team] * P < Z[T_team] + 10.0f) goto line_810;
    printf("\n\nBALL WENT OUT OF ENDZONE --AUTOMATIC TOUCHBACK--\n");
    goto line_870;

line_1745:
    printf("\n\nBALL NOW ON %g\n", P);
    T_team = (int)T_arr[T_team];
    /* GOSUB 1900 */
    for(I=0; I < (int)(D_arr[T_team] + 5.0f + P / 2.0f); I++) printf(" ");
    printf("%s\n", M_str[T_team]);
    goto line_830;

line_1800:
    if (P1 != 99.0f) goto line_936;
    /* GOSUB 1810 logic */
    printf("\n\nTEAM 1 SCORE IS %g\n", H[1]);
    printf("TEAM 2 SCORE IS %g\n\n", H[2]);
    if (H[T_team] < E) goto line_1830;
    printf("TEAM %d WINS*******************\n", T_team); goto line_2000;

line_1830:
    if (P1 == 99.0f) goto line_940;
    /* fallthrough not possible here due to above logic */

line_2000:
    return 0;
}
