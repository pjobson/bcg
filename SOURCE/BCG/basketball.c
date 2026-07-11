// basketball.c
// Translation of the classic BASIC "BASKETBALL" to strict C17.

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "compat.h"

int S[2]; // S[0] Opponent, S[1] Dartmouth
int T;    // Timer
int P;    // Possession: 0 for Dartmouth, 1 for Opponent
float D;  // Defense
int Z;    // Player shot choice
char O_str[256];

void get_input_string(char *buf, int size) {
    if (fgets(buf, size, stdin) != NULL) {
        size_t len = strlen(buf);
        while (len > 0 && (buf[len - 1] == '\n' || buf[len - 1] == '\r')) {
            buf[len - 1] = '\0';
            len--;
        }
    } else {
        buf[0] = '\0';
    }
}

void get_input_float(float *v) {
    char buf[256];
    get_input_string(buf, sizeof(buf));
    *v = (float)atof(buf);
}

void print_score(void) {
    printf("SCORE: %d TO %d\n", S[1], S[0]);
}

void opponent_scores(void) {
    S[0] += 2;
    print_score();
}

void dartmouth_scores(void) {
    S[1] += 2;
    print_score();
}

void foul_shooting(void) {
    if (gw_rnd() > 0.49f) {
        if (gw_rnd() > 0.75f) {
            printf("BOTH SHOTS MISSED.\n");
        } else {
            printf("SHOOTER MAKES ONE SHOT AND MISSES ONE.\n");
            S[1 - P] += 1;
        }
    } else {
        printf("SHOOTER MAKES BOTH SHOTS.\n");
        S[1 - P] += 2;
    }
    print_score();
}

void two_minute_warning(void) {
    printf("\n   *** TWO MINUTES LEFT IN THE GAME ***\n\n");
}

int main(void) {
    float z_val;
    float z1;
    
    gw_randomize();
    
    printf("                               BASKETBALL\n");
    printf("               CREATIVE COMPUTING  MORRISTOWN, NEW JERSEY\n\n\n\n");
    
    printf("THIS IS DARTMOUTH COLLEGE BASKETBALL.  YOU WILL BE DARTMOUTH\n");
    printf(" CAPTAIN AND PLAYMAKER.  CALL SHOTS AS FOLLOWS:  1. LONG\n");
    printf(" (30 FT.) JUMP SHOT; 2. SHORT (15 FT.) JUMP SHOT; 3. LAY\n");
    printf(" UP; 4. SET SHOT.\n");
    printf("BOTH TEAMS WILL USE THE SAME DEFENSE.  CALL DEFENSE AS\n");
    printf("FOLLOWS:  6. PRESS; 6.5 MAN-TO MAN; 7. ZONE; 7.5 NONE.\n");
    printf("TO CHANGE DEFENSE, JUST TYPE 0 AS YOUR NEXT SHOT.\n");

L76:
    printf("YOUR STARTING DEFENSE WILL BE? ");
    get_input_float(&D);
    if (D < 6.0f) goto L76;
    printf("\n");
    
    printf("CHOOSE YOUR OPPONENT? ");
    get_input_string(O_str, sizeof(O_str));

L370:
    printf("CENTER JUMP\n");
    if (gw_rnd() > 0.6f) {
        printf("DARTMOUTH CONTROLS THE TAP.\n");
        goto L425;
    } else {
        printf("%s CONTROLS THE TAP.\n", O_str);
        goto L3000;
    }

L425:
    printf("\n");
L430:
    printf("YOUR SHOT? ");
    get_input_float(&z_val);
    P = 0;
    if (z_val != floor(z_val) || z_val < 0.0f || z_val > 4.0f) {
        printf("INCORRECT ANSWER.  RETYPE IT. ");
        goto L430;
    }
    Z = (int)z_val;
    
    if (gw_rnd() < 0.5f) goto L1000;
    if (T < 100) goto L1000;
    
    printf("\n");
    if (S[1] == S[0]) {
        printf("\n   ***** END OF SECOND HALF *****\n\n");
        printf("SCORE AT END OF REGULATION TIME:\n");
        printf("        DARTMOUTH:%d  %s:%d\n\n", S[1], O_str, S[0]);
        printf("BEGIN TWO MINUTE OVERTIME PERIOD\n");
        T = 93;
        goto L370;
    } else {
        printf("   ***** END OF GAME *****\n");
        printf("FINAL SCORE: DARTMOUTH:%d  %s:%d\n", S[1], O_str, S[0]);
        return 0;
    }

L1000:
    if (Z == 3 || Z == 4) goto L1300;
    
    T++;
    if (T == 50) goto L8000;
    if (T == 92) two_minute_warning();
    
    printf("JUMP SHOT\n");
    if (gw_rnd() <= 0.341f * D / 8.0f) {
        printf("SHOT IS GOOD.\n");
        dartmouth_scores();
        goto L3000;
    }
    if (gw_rnd() <= 0.682f * D / 8.0f) {
        printf("SHOT IS OFF TARGET.\n");
        if (D / 6.0f * gw_rnd() > 0.45f) {
            printf("REBOUND TO %s\n", O_str);
            goto L3000;
        } else {
            printf("DARTMOUTH CONTROLS THE REBOUND.\n");
            if (gw_rnd() <= 0.4f) {
                if (D == 6.0f) goto L5100;
                printf("BALL PASSED BACK TO YOU. ");
                goto L430;
            } else {
                goto L1300;
            }
        }
    }
    if (gw_rnd() <= 0.782f * D / 8.0f) {
        printf("SHOT IS BLOCKED.  BALL CONTROLLED BY ");
        if (gw_rnd() > 0.5f) {
            printf("%s.\n", O_str);
            goto L3000;
        } else {
            printf("DARTMOUTH.\n");
            goto L430;
        }
    }
    if (gw_rnd() <= 0.843f * D / 8.0f) {
        printf("SHOOTER IS FOULED.  TWO SHOTS.\n");
        foul_shooting();
        goto L3000;
    }
    printf("CHARGING FOUL.  DARTMOUTH LOSES BALL.\n");
    goto L3000;

L1300:
    T++;
    if (T == 50) goto L8000;
    if (T == 92) two_minute_warning();
    
    if (Z == 0) goto L2010;
    if (Z > 3) {
        printf("SET SHOT.\n");
        goto L1330;
    }
    printf("LAY UP.\n");
L1330:
    if (7.0f / D * gw_rnd() <= 0.4f) {
        printf("SHOT IS GOOD.  TWO POINTS.\n");
        dartmouth_scores();
        goto L3000;
    }
    if (7.0f / D * gw_rnd() <= 0.7f) {
        printf("SHOT IS OFF THE RIM.\n");
        if (gw_rnd() > (2.0f / 3.0f)) {
            printf("DARTMOUTH CONTROLS THE REBOUND.\n");
            if (gw_rnd() > 0.4f) {
                printf("BALL PASSED BACK TO YOU.");
                goto L430;
            } else {
                goto L1300;
            }
        } else {
            printf("%s CONTROLS THE REBOUND.\n", O_str);
            goto L3000;
        }
    }
    if (7.0f / D * gw_rnd() <= 0.875f) {
        printf("SHOOTER FOULED.  TWO SHOTS.\n");
        foul_shooting();
        goto L3000;
    }
    if (7.0f / D * gw_rnd() <= 0.925f) {
        printf("SHOT BLOCKED. %s'S BALL.\n", O_str);
        goto L3000;
    }
    printf("CHARGING FOUL.  DARTMOUTH LOSES THE BALL.\n");
    goto L3000;

L2010:
    printf("YOUR NEW DEFENSIVE ALLIGNMENT IS? ");
    get_input_float(&D);
    if (D < 6.0f) goto L2010;
    goto L425;

L3000:
    P = 1;
    T++;
    if (T == 50) goto L8000;
    // (Opponent ignores 2 minute warning in original code)
    
    printf("\n");
    z1 = 10.0f / 4.0f * gw_rnd() + 1.0f;
    if (z1 > 2.0f) goto L3500;
    
    printf("JUMP SHOT.\n");
    if (8.0f / D * gw_rnd() <= 0.35f) {
        printf("SHOT IS GOOD.\n");
        opponent_scores();
        goto L425;
    }
    if (8.0f / D * gw_rnd() <= 0.75f) {
        printf("SHOT IS OFF RIM.\n");
        if (D / 6.0f * gw_rnd() > 0.5f) {
            printf("%s CONTROLS THE REBOUND.\n", O_str);
            if (D == 6.0f) goto L5000;
L3165:
            if (gw_rnd() > 0.5f) goto L3500;
            printf("PASS BACK TO %s GUARD.\n", O_str);
            goto L3000;
        } else {
            printf("DARTMOUTH CONTROLS THE REBOUND.\n");
            goto L425;
        }
    }
    if (8.0f / D * gw_rnd() <= 0.9f) {
        printf("PLAYER FOULED.  TWO SHOTS.\n");
        foul_shooting();
        goto L425;
    }
    printf("OFFENSIVE FOUL.  DARTMOUTH'S BALL.\n");
    goto L425;

L3500:
    if (z1 > 3.0f) {
        printf("SET SHOT.\n");
        goto L3520;
    }
    printf("LAY UP.\n");
L3520:
    if (7.0f / D * gw_rnd() <= 0.413f) {
        printf("SHOT IS GOOD.\n");
        opponent_scores();
        goto L425;
    }
    printf("SHOT IS MISSED.\n");
    if (D / 6.0f * gw_rnd() > 0.5f) {
        printf("%s CONTROLS THE REBOUND.\n", O_str);
        if (D == 6.0f) goto L5000;
        goto L3165;
    } else {
        printf("DARTMOUTH CONTROLS THE REBOUND.\n");
        goto L425;
    }

L5000:
    if (gw_rnd() > 0.75f) {
        printf("BALL STOLEN.  EASY LAY UP FOR DARTMOUTH.\n");
        dartmouth_scores();
        goto L3000;
    }
    goto L3165;

L5100:
    if (gw_rnd() > 0.6f) {
        printf("PASS STOLEN BY %s EASY LAYUP.\n", O_str);
        opponent_scores();
        goto L425;
    }
    printf("BALL PASSED BACK TO YOU. ");
    goto L430;

L8000:
    printf("\n\n   ***** END OF FIRST HALF *****\n\n");
    printf("SCORE: DARTMOUTH:%d  %s:%d\n\n\n", S[1], O_str, S[0]);
    goto L370;

    return 0;
}
