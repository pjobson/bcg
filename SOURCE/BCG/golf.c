#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "compat.h"

// Golf
// A C17 translation of the original GW-BASIC program.

void print_lie(int lx) {
    if (lx == 1) printf("FAIRWAY.\n");
    else if (lx == 2) printf("ROUGH.\n");
    else if (lx == 3) printf("TREES.\n");
    else if (lx == 4) printf("ADJACENT FAIRWAY.\n");
    else if (lx == 5) printf("TRAP.\n");
    else if (lx == 6) printf("WATER.\n");
    else printf("OUT OF BOUNDS.\n");
}

int get_input(void) {
    char input_buf[256];
    if (fgets(input_buf, sizeof(input_buf), stdin)) {
        return (int)strtol(input_buf, NULL, 10);
    }
    return 0;
}

void game_loop(void) {
    int L[11] = {0};
    int G1 = 18, G2 = 0, G3 = 0, A = 0;
    float N = 0.8f;
    int S2 = 0, F = 1, H = 0, T = 0, S1 = 0, J = 0, Q = 0, K = 0;
    int P = 0, D = 0, D1 = 0, C = 0, B = 0, I = 0;
    float D2 = 0.0f, O = 0.0f, W = 0.0f, S9 = 0.0f;
    int X = 0;

    int hole_data[18][4] = {
        {361, 4, 4, 2}, {389, 4, 3, 3}, {206, 3, 4, 2}, {500, 5, 7, 2},
        {408, 4, 2, 4}, {359, 4, 6, 4}, {424, 4, 4, 2}, {388, 4, 4, 4},
        {196, 3, 7, 2}, {400, 4, 7, 2}, {560, 5, 7, 2}, {132, 3, 2, 2},
        {357, 4, 4, 4}, {294, 4, 2, 4}, {475, 5, 2, 3}, {375, 4, 4, 2},
        {180, 3, 6, 2}, {550, 5, 6, 6}
    };

label_80:
    printf("WHAT IS YOUR HANDICAP? ");
    H = get_input();
    printf("\n");
    if (H > 30) goto label_470;
    if (H < 0) goto label_470;

label_120:
    printf("DIFFICULTIES AT GOLF INCLUDE:\n");
    printf("0=HOOK, 1=SLICE, 2=POOR DISTANCE, 4=TRAP SHOTS, 5=PUTTING\n");
    printf("WHICH ONE (ONLY ONE) IS YOUR WORST? ");
    T = get_input();
    printf("\n");
    if (T > 5) goto label_120;

    S1 = 0;

label_230:
    L[0] = 0;
    J = 0;
    Q = 0;
    S2 = S2 + 1;
    K = 0;
    if (F == 1) goto label_310;

    printf("YOUR SCORE ON HOLE %d WAS %d\n", F - 1, S1);
    goto label_1750;

label_292:
    if (S1 > P + 2) goto label_297;
    if (S1 == P) goto label_299;
    if (S1 == P - 1) goto label_301;
    if (S1 == P - 2) goto label_303;
    goto label_310;

label_297:
    printf("KEEP YOUR HEAD DOWN.\n");
    goto label_310;

label_299:
    printf("A PAR.  NICE GOING.\n");
    goto label_310;

label_301:
    printf("A BIRDIE.\n");
    goto label_310;

label_303:
    if (P == 3) goto label_306;
    printf("A GREAT BIG EAGLE.\n");
    goto label_310;

label_306:
    printf("A HOLE IN ONE.\n");

label_310:
    if (F == 19) goto label_1710;
    S1 = 0;
    printf("\n");

label_320:
    if (S1 == 0) goto label_1590;
    if (L[0] < 1) goto label_1150;
    X = 0;
    if (L[0] > 5) goto label_1190;
    printf("SHOT WENT %d YARDS.  IT'S %d YARDS FROM THE CUP.\n", D1, (int)D2);
    printf("BALL IS %d YARDS OFF LINE... IN ", (int)O);
    print_lie(L[X]);
    goto label_620;

label_470:
    printf("PGA HANDICAPS RANGE FROM 0 TO 30.\n");
    goto label_80;

label_620:
    if (A == 1) goto label_629;
    printf("SELECTION OF CLUBS\n");
    printf("YARDAGE DESIRED                       SUGGESTED CLUBS\n");
    printf("200 TO 280 YARDS                           1 TO 4\n");
    printf("100 TO 200 YARDS                          19 TO 13\n");
    printf("  0 TO 100 YARDS                          29 TO 23\n");
    A = 1;

label_629:
    printf("WHAT CLUB DO YOU CHOOSE? ");
    C = get_input();
    printf("\n");
    if (C < 1) goto label_690;
    if (C > 29) goto label_690;
    if (C > 4) goto label_710;

label_650:
    if (L[0] <= 5) goto label_740;
    if (C == 14) goto label_740;
    if (C == 23) goto label_740;

label_690:
    printf("THAT CLUB IS NOT IN THE BAG.\n\n");
    goto label_620;

label_710:
    if (C < 12) goto label_690;
    C = C - 6;
    goto label_650;

label_740:
    S1 = S1 + 1;
    W = 1.0f;
    if (C > 13) goto label_960;
    if ((int)(F / 3.0f) == F / 3.0f) goto label_952;

label_752:
    if (C < 4) goto label_756;
    goto label_760;

label_756:
    if (L[0] == 2) goto label_862;

label_760:
    if (S1 > 7) goto label_867;

label_770:
    D1 = (int)(((30.0f - H) * 2.5f + 187.0f - ((30.0f - H) * 0.25f + 15.0f) * C / 2.0f) + 25.0f * gw_rnd());
    D1 = (int)(D1 * W);
    if (T == 2) goto label_1170;

label_830:
    O = (gw_rnd() / 0.8f) * (2.0f * H + 16.0f) * fabsf(tanf(D1 * 0.0035f));
    D2 = (float)((int)sqrtf(O * O + fabsf((float)(D - D1)) * fabsf((float)(D - D1))));
    if (D - D1 < 0) goto label_870;
    goto label_890;

label_862:
    printf("YOU DUBBED IT.\n");
    D1 = 35;
    goto label_830;

label_867:
    if (D < 200) goto label_1300;
    goto label_770;

label_870:
    if (D2 < 20.0f) goto label_890;
    printf("TOO MUCH CLUB. YOU'RE PAST THE HOLE.\n");

label_890:
    B = D;
    D = (int)D2;
    if (D2 > 27.0f) goto label_1020;
    if (D2 > 20.0f) goto label_1100;
    if (D2 > 0.5f) goto label_1120;
    L[0] = 9;
    goto label_1470;

label_952:
    if (S2 + Q + (10 * (F - 1) / 18) < (F - 1) * (72 + ((H + 1) / 0.85f)) / 18) goto label_956;
    goto label_752;

label_956:
    Q = Q + 1;
    if (S1 / 2.0f != (int)(S1 / 2.0f)) goto label_1011;
    goto label_862;

label_960:
    printf("NOW GAUGE YOUR DISTANCE BY A PERCENTAGE (1 TO 100)\n");
    printf("OF A FULL SWING? ");
    W = (float)get_input() / 100.0f;
    printf("\n");
    if (W > 1.0f) { S1 = S1 - 1; goto label_690; }
    if (L[0] == 5) goto label_1280;
    if (C == 14) goto label_760;
    C = C - 10;
    goto label_760;

label_1011:
    if (D < 95) goto label_862;
    printf("BALL HIT TREE - BOUNCED INTO ROUGH %d YARDS FROM HOLE.\n", D - 75);
    D = D - 75;
    goto label_620;

label_1020:
    if (O < 30.0f) goto label_1150;
    if (J > 0) goto label_1150;
    if (T > 0) goto label_1070;
    S9 = (S2 + 1) / 15.0f;
    if ((int)S9 == S9) goto label_1075;

label_1040:
    printf("YOU HOOKED- ");
    L[0] = L[2];

label_1055:
    if (O > 45.0f) goto label_1092;
    goto label_320;

label_1070:
    S9 = (S2 + 1) / 15.0f;
    if ((int)S9 == S9) goto label_1040;

label_1075:
    printf("YOU SLICED- ");
    L[0] = L[1];
    goto label_1055;

label_1092:
    printf("BADLY.\n");
    goto label_320;

label_1100:
    L[0] = 5;
    goto label_320;

label_1120:
    L[0] = 8;
    D2 = (float)((int)(D2 * 3.0f));
    goto label_1380;

label_1150:
    L[0] = 1;
    goto label_320;

label_1170:
    D1 = (int)(0.85f * D1);
    goto label_830;

label_1190:
    if (L[0] > 6) goto label_1260;
    printf("YOUR SHOT WENT INTO THE WATER.\n");

label_1210:
    S1 = S1 + 1;
    printf("PENALTY STROKE ASSESSED.  HIT FROM PREVIOUS LOCATION.\n");
    J = J + 1;
    L[0] = 1;
    D = B;
    goto label_620;

label_1260:
    printf("YOUR SHOT WENT OUT OF BOUNDS.\n");
    goto label_1210;

label_1280:
    if (T == 3) goto label_1320; // 3 is not an option according to printed text, but maybe it is in code

label_1300:
    D2 = 1.0f + (3.0f * (float)((int)((80.0f / (40.0f - H)) * gw_rnd())));
    goto label_1380;

label_1320:
    if (gw_rnd() > N) goto label_1360;
    N = N * 0.2f;
    printf("SHOT DUBBED, STILL IN TRAP.\n");
    goto label_620;

label_1360:
    N = 0.8f;
    goto label_1300;

label_1380:
    printf("ON GREEN, %d FEET FROM THE PIN.\n", (int)D2);
    printf("CHOOSE YOUR PUTT POTENCY (1 TO 13): ");
    I = get_input();
    S1 = S1 + 1;
    if (S1 + 1 - P > (H * 0.072f) + 2.0f) goto label_1470;
    if (K > 2) goto label_1470;
    K = K + 1;
    if (T == 4) goto label_1530;
    D2 = D2 - I * (4.0f + 2.0f * gw_rnd()) + 1.5f;

label_1450:
    if (D2 < -2.0f) goto label_1560;
    if (D2 > 2.0f) goto label_1500;

label_1470:
    printf("YOU HOLED IT.\n\n");
    F = F + 1;
    goto label_230;

label_1500:
    printf("PUTT SHORT.\n");

label_1505:
    D2 = (float)((int)D2);
    goto label_1380;

label_1530:
    D2 = D2 - I * (4.0f + 1.0f * gw_rnd()) + 1.0f;
    goto label_1450;

label_1560:
    printf("PASSED BY CUP.\n");
    D2 = -D2;
    goto label_1505;

label_1590:
    if (F >= 1 && F <= 18) {
        D = hole_data[F - 1][0];
        P = hole_data[F - 1][1];
        L[1] = hole_data[F - 1][2];
        L[2] = hole_data[F - 1][3];
    }
    printf("\nYOU ARE AT THE TEE OFF HOLE %d DISTANCE %d YARDS, PAR %d\n", F, D, P);
    G3 = G3 + P;
    printf("ON YOUR RIGHT IS ");
    print_lie(L[1]);
    printf("ON YOUR LEFT IS ");
    print_lie(L[2]);
    goto label_620;

label_1710:
    printf("\n");

label_1750:
    G2 = G2 + S1;
    printf("TOTAL PAR FOR %d HOLES IS %d  YOUR TOTAL IS %d\n", F - 1, G3, G2);
    if (G1 == F - 1) goto label_1770;
    goto label_292;

label_1770:
    return;
}

int main(void) {
    gw_randomize();
    printf("%*sGOLF\n", 34, "");
    printf("%*sCREATIVE COMPUTING  MORRISTOWN, NEW JERSEY\n\n\n\n", 15, "");
    printf("WELCOME TO THE CREATIVE COMPUTING COUNTRY CLUB,\n");
    printf("AN EIGHTEEN HOLE CHAMPIONSHIP LAYOUT LOCATED A SHORT\n");
    printf("DISTANCE FROM SCENIC DOWNTOWN MORRISTOWN.  THE\n");
    printf("COMMENTATOR WILL EXPLAIN THE GAME AS YOU PLAY.\n");
    printf("ENJOY YOUR GAME; SEE YOU AT THE 19TH HOLE...\n\n\n");

    game_loop();
    return 0;
}
