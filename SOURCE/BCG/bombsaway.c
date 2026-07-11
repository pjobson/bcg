#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "compat.h"

int main(void) {
    gw_randomize();

    char input[256];
    int A = 0, B = 0, G = 0, M = 0, D = 0, R = 0;
    float S = 0.0f, T = 0.0f;
    char F_str[256] = {0};
    char U_str[256] = {0};

L8:
    printf("YOU ARE A PILOT IN A WORLD WAR II BOMBER.\n");
L10:
    printf("WHAT SIDE -- ITALY(1), ALLIES(2), JAPAN(3), GERMANY(4)? ");
    if (fgets(input, sizeof(input), stdin)) {
        A = atoi(input);
    }
L20:
    if (A > 0 && A < 5) goto L25;
L22:
    printf("TRY AGAIN...\n"); goto L10;
L25:
    if (A == 1) goto L30;
    if (A == 2) goto L110;
    if (A == 3) goto L200;
    if (A == 4) goto L220;

L30:
    printf("YOUR TARGET -- ALBANIA(1), GREECE(2), NORTH AFRICA(3)? ");
    if (fgets(input, sizeof(input), stdin)) {
        B = atoi(input);
    }
L40:
    if (B > 0 && B < 4) goto L45;
L42:
    printf("TRY AGAIN...\n"); goto L30;
L45:
    printf("\n");
    if (B == 1) goto L50;
    if (B == 2) goto L80;
    if (B == 3) goto L90;

L50:
    printf("SHOULD BE EASY -- YOU'RE FLYING A NAZI-MADE PLANE.\n");
L60:
    goto L280;
L80:
    printf("BE CAREFUL!!!\n"); goto L280;
L90:
    printf("YOU'RE GOING FOR THE OIL, EH?\n"); goto L280;

L110:
    printf("AIRCRAFT -- LIBERATOR(1), B-29(2), B-17(3), LANCASTER(4)? ");
    if (fgets(input, sizeof(input), stdin)) {
        G = atoi(input);
    }
L120:
    if (G > 0 && G < 5) goto L125;
L122:
    printf("TRY AGAIN...\n"); goto L110;
L125:
    printf("\n");
    if (G == 1) goto L130;
    if (G == 2) goto L150;
    if (G == 3) goto L170;
    if (G == 4) goto L190;

L130:
    printf("YOU'VE GOT 2 TONS OF BOMBS FLYING FOR PLOESTI.\n"); goto L280;
L150:
    printf("YOU'RE DUMPING THE A-BOMB ON HIROSHIMA.\n"); goto L280;
L170:
    printf("YOU'RE CHASING THE BISMARK IN THE NORTH SEA.\n"); goto L280;
L190:
    printf("YOU'RE BUSTING A GERMAN HEAVY WATER PLANT IN THE RUHR.\n");
L195:
    goto L280;

L200:
    printf("YOU'RE FLYING A KAMIKAZE MISSION OVER THE USS LEXINGTON.\n");
L205:
    printf("YOUR FIRST KAMIKAZE MISSION(Y OR N)? ");
    if (fgets(input, sizeof(input), stdin)) {
        sscanf(input, "%s", F_str);
    }
L207:
    if (F_str[0] == 'N' || F_str[0] == 'n') {
        S = 0; goto L358;
    }
L210:
    printf("\n");
    if (gw_rnd() > .65) goto L325;
L215:
    goto L380;

L220:
    printf("A NAZI, EH?  OH WELL.  ARE YOU GOING FOR RUSSIA(1),\n");
L230:
    printf("ENGLAND(2), OR FRANCE(3)? ");
    if (fgets(input, sizeof(input), stdin)) {
        M = atoi(input);
    }
    if (M > 0 && M < 4) goto L235;
L232:
    printf("TRY AGAIN...\n"); goto L220;
L235:
    printf("\n");
    if (M == 1) goto L250;
    if (M == 2) goto L260;
    if (M == 3) goto L270;

L250:
    printf("YOU'RE NEARING STALINGRAD.\n"); goto L280;
L260:
    printf("NEARING LONDON.  BE CAREFUL, THEY'VE GOT RADAR.\n"); goto L280;
L270:
    printf("NEARING VERSAILLES.  DUCK SOUP.  THEY'RE NEARLY DEFENSELESS.\n");

L280:
    printf("\n");
L285:
    printf("HOW MANY MISSIONS HAVE YOU FLOWN? ");
    if (fgets(input, sizeof(input), stdin)) {
        D = atoi(input);
    }
L290:
    if (D < 160) goto L300;
L292:
    printf("MISSIONS, NOT MILES...\n");
L295:
    printf("150 MISSIONS IS HIGH EVEN FOR OLD-TIMERS.\n");
L297:
    printf("NOW THEN, "); goto L285;

L300:
    printf("\n");
    if (D < 100) goto L310;
L305:
    printf("THAT'S PUSHING THE ODDS!\n"); goto L320;
L310:
    if (D < 25) printf("FRESH OUT OF TRAINING, EH?\n");

L320:
    printf("\n");
    if (D < 160 * gw_rnd()) goto L330;

L325:
    printf("DIRECT HIT!!!! %d KILLED.\n", (int)(100 * gw_rnd()));
L327:
    printf("MISSION SUCCESSFUL.\n"); goto L390;

L330:
    printf("MISSED TARGET BY %d MILES!\n", (int)(2 + 30 * gw_rnd()));
L335:
    printf("NOW YOU'RE REALLY IN FOR IT !!\n\n");
L340:
    printf("DOES THE ENEMY HAVE GUNS(1), MISSILES(2), OR BOTH(3)? ");
    if (fgets(input, sizeof(input), stdin)) {
        R = atoi(input);
    }
L345:
    if (R > 0 && R < 4) goto L350;
L347:
    printf("TRY AGAIN...\n"); goto L340;

L350:
    printf("\n");
    T = 0;
    if (R == 2) goto L360;
L355:
    printf("WHAT'S THE PERCENT HIT RATE OF ENEMY GUNNERS (10 TO 50)? ");
    if (fgets(input, sizeof(input), stdin)) {
        S = (float)atof(input);
    }
L357:
    if (S < 10) {
        printf("YOU LIE, BUT YOU'LL PAY...\n"); goto L380;
    }
L358:
    printf("\n");

L360:
    printf("\n");
    if (R > 1) T = 35;
L365:
    if (S + T > 100 * gw_rnd()) goto L380;

L370:
    printf("YOU MADE IT THROUGH TREMENDOUS FLAK!!\n"); goto L390;

L380:
    printf("* * * * BOOM * * * *\n");
L384:
    printf("YOU HAVE BEEN SHOT DOWN.....\n");
L386:
    printf("DEARLY BELOVED, WE ARE GATHERED HERE TODAY TO PAY OUR\n");
L387:
    printf("LAST TRIBUTE...\n");

L390:
    printf("\n\n\n");
    printf("ANOTHER MISSION (Y OR N)? ");
    if (fgets(input, sizeof(input), stdin)) {
        sscanf(input, "%s", U_str);
    }
L395:
    if (U_str[0] == 'Y' || U_str[0] == 'y') goto L8;

L400:
    printf("CHICKEN !!!\n\n");
    return 0;
}
