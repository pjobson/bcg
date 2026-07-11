#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <ctype.h>
#include "compat.h"

char A_str[8][256];
char B_str[8][256];
int H[21];
int T_goals[6];
int T1_assists[6];
int T2_goals[6];
int T3_assists[6];
int T6;
char R_str[256];

int S2 = 0; // Team 1 shots
int S3 = 0; // Team 2 shots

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

    printf("%*sHOCKEY\n", 32, "");
    printf("%*sCREATIVE COMPUTING  MORRISTOWN, NEW JERSEY\n\n\n\n", 14, "");

ask_instructions:
    get_input("WOULD YOU LIKE THE INSTRUCTIONS? ", input_buf, sizeof(input_buf));
    printf("\n");
    for (int i = 0; input_buf[i]; i++) input_buf[i] = (char)toupper((unsigned char)input_buf[i]);
    if (strcmp(input_buf, "YES") == 0) {
        printf("\nTHIS IS A SIMULATED HOCKEY GAME.\n");
        printf("QUESTION     RESPONSE\n");
        printf("PASS         TYPE IN THE NUMBER OF PASSES YOU WOULD\n");
        printf("             LIKE TO MAKE, FROM 0 TO 3.\n");
        printf("SHOT         TYPE THE NUMBER CORRESPONDING TO THE SHOT\n");
        printf("             YOU WANT TO MAKE.  ENTER:\n");
        printf("             1 FOR A SLAPSHOT\n");
        printf("             2 FOR A WRISTSHOT\n");
        printf("             3 FOR A BACKHAND\n");
        printf("             4 FOR A SNAP SHOT\n");
        printf("AREA         TYPE IN THE NUMBER CORRESPONDING TO\n");
        printf("             THE AREA YOU ARE AIMING AT.  ENTER:\n");
        printf("             1 FOR UPPER LEFT HAND CORNER\n");
        printf("             2 FOR UPPER RIGHT HAND CORNER\n");
        printf("             3 FOR LOWER LEFT HAND CORNER\n");
        printf("             4 FOR LOWER RIGHT HAND CORNER\n\n");
        printf("AT THE START OF THE GAME, YOU WILL BE ASKED FOR THE NAMES\n");
        printf("OF YOUR PLAYERS.  THEY ARE ENTERED IN THE ORDER: \n");
        printf("LEFT WING, CENTER, RIGHT WING, LEFT DEFENSE,\n");
        printf("RIGHT DEFENSE, GOALKEEPER.  ANY OTHER INPUT REQUIRED WILL\n");
        printf("HAVE EXPLANATORY INSTRUCTIONS.\n");
    } else if (strcmp(input_buf, "NO") != 0) {
        printf("ANSWER YES OR NO!!\n");
        goto ask_instructions;
    }

    memset(T_goals, 0, sizeof(T_goals));
    memset(T1_assists, 0, sizeof(T1_assists));
    memset(T2_goals, 0, sizeof(T2_goals));
    memset(T3_assists, 0, sizeof(T3_assists));

    get_input("ENTER THE FIRST TEAM: ", A_str[7], sizeof(A_str[7]));
    get_input("ENTER THE SECOND TEAM: ", B_str[7], sizeof(B_str[7]));
    printf("\n");

ask_minutes:
    get_input("ENTER THE NUMBER OF MINUTES IN A GAME: ", input_buf, sizeof(input_buf));
    T6 = atoi(input_buf);
    printf("\n");
    if (T6 < 1) {
        printf("\n");
        goto ask_minutes;
    }

    printf("WOULD THE %s COACH ENTER HIS TEAM\n\n", A_str[7]);
    for (int I = 1; I <= 6; I++) {
        char prompt[256];
        snprintf(prompt, sizeof(prompt), "PLAYER %d: ", I);
        get_input(prompt, A_str[I], sizeof(A_str[I]));
    }
    printf("\n");

    printf("WOULD THE %s COACH DO THE SAME\n\n", B_str[7]);
    for (int T = 1; T <= 6; T++) {
        char prompt[256];
        snprintf(prompt, sizeof(prompt), "PLAYER %d: ", T);
        get_input(prompt, B_str[T], sizeof(B_str[T]));
    }
    printf("\n");

    get_input("INPUT THE REFEREE FOR THIS GAME: ", R_str, sizeof(R_str));
    
    printf("\n          %s STARTING LINEUP\n", A_str[7]);
    for (int T = 1; T <= 6; T++) printf("%s\n", A_str[T]);

    printf("\n          %s STARTING LINEUP\n", B_str[7]);
    for (int T = 1; T <= 6; T++) printf("%s\n", B_str[T]);
    printf("\n");

    printf("WE'RE READY FOR TONIGHTS OPENING FACE-OFF.\n");
    printf("%s WILL DROP THE PUCK BETWEEN %s AND %s\n", R_str, A_str[2], B_str[2]);

    for (int L = 1; L <= T6; L++) {
        if (L != 1) {
            printf("AND WE'RE READY FOR THE FACE-OFF\n");
        }

    faceoff:
        ;
        int C = (int)(2.0 * gw_rnd()) + 1;
        if (C == 1) {
            printf("%s HAS CONTROL OF THE PUCK\n", A_str[7]);
        } else {
            printf("%s HAS CONTROL.\n", B_str[7]);
        }

    pass_input:
        ;
        int P;
        get_input("PASS? ", input_buf, sizeof(input_buf));
        P = atoi(input_buf);
        if (P < 0 || P > 3) goto pass_input;

        for (int N = 1; N <= 3; N++) H[N] = 0;

        int J = 1;
    gen_pass:
        for (J = 1; J <= (P + 2); J++) {
            H[J] = (int)(5.0 * gw_rnd()) + 1;
        }
        if (J - 1 >= 1 && J - 2 >= 1 && H[J - 1] == H[J - 2]) goto gen_pass;
        if (P + 2 >= 3) {
            if (J - 1 >= 1 && J - 3 >= 1 && H[J - 1] == H[J - 3]) goto gen_pass;
            if (J - 2 >= 1 && J - 3 >= 1 && H[J - 2] == H[J - 3]) goto gen_pass;
        }

        int S = 0;
        int G = 0, G1 = 0, G2 = 0;
        int Z = 0, Z1 = 0;

        if (P == 0) {
        shot_input:
            get_input("SHOT? ", input_buf, sizeof(input_buf));
            S = atoi(input_buf);
            if (S < 1 || S > 4) goto shot_input;

            if (C == 1) {
                printf("%s", A_str[H[J - 1]]);
                G = H[J - 1]; G1 = 0; G2 = 0;
            } else {
                printf("%s", B_str[H[J - 1]]);
                G1 = 0; G2 = 0; G = H[J - 1];
            }

            if (S == 1) {
                printf(" LET'S A BOOMER GO FROM THE RED LINE!!\n");
                Z = 10; goto area_input;
            } else if (S == 2) {
                printf(" FLIPS A WRISTSHOT DOWN THE ICE\n");
                // Original basic code falls through to 440 (S=3 logic) in GW-BASIC!
                // Wait, ON S GOTO 400,420,440,460. 
                // Line 420: PRINT " FLIPS A WRISTSHOT DOWN THE ICE" -> NO GOTO -> executes 440!
                // We'll mimic the fallthrough exactly as written.
            }
            if (S == 3 || S == 2) {
                printf(" BACKHANDS ONE IN ON THE GOALTENDER\n");
                Z = 25; goto area_input;
            } else if (S == 4) {
                printf(" SNAPS A LONG FLIP SHOT\n");
                Z = 17; goto area_input;
            }
        } else {
            // P != 0
            if (C == 1) {
                if (P == 1) {
                    printf("%s LEADS %s WITH A PERFECT PASS.\n", A_str[H[J - 2]], A_str[H[J - 1]]);
                    printf("%s CUTTING IN!!!\n", A_str[H[J - 1]]);
                    G = H[J - 1]; G1 = H[J - 2]; G2 = 0; Z1 = 3;
                } else if (P == 2) {
                    printf("%s GIVES TO A STREAKING %s\n", A_str[H[J - 2]], A_str[H[J - 1]]);
                    printf("%s COMES DOWN ON %s AND %s\n", A_str[H[J - 3]], B_str[5], B_str[4]);
                    G = H[J - 3]; G1 = H[J - 1]; G2 = H[J - 2]; Z1 = 2;
                } else if (P == 3) {
                    printf("OH MY GOD!! A ' 4 ON 2 ' SITUATION\n");
                    printf("%s LEADS %s\n", A_str[H[J - 3]], A_str[H[J - 2]]);
                    printf("%s IS WHEEELING THROUGH CENTER.\n", A_str[H[J - 2]]);
                    printf("%s GIVES AND GOES WITH %s\n", A_str[H[J - 2]], A_str[H[J - 1]]);
                    printf("PRETTY PASSING!\n");
                    printf("%s DROPS IT TO %s\n", A_str[H[J - 1]], A_str[H[J - 4]]);
                    G = H[J - 4]; G1 = H[J - 1]; G2 = H[J - 2]; Z1 = 1;
                }
            } else {
                if (P == 1) {
                    printf("%s HITS %s FLYING DOWN THE LEFT SIDE\n", B_str[H[J - 1]], B_str[H[J - 2]]);
                    G = H[J - 2]; G1 = H[J - 1]; G2 = 0; Z1 = 3;
                } else if (P == 2) {
                    printf("IT'S A ' 3 ON 2 '!\n");
                    printf("ONLY %s AND %s ARE BACK.\n", A_str[4], A_str[5]);
                    printf("%s GIVES OFF TO %s\n", B_str[H[J - 2]], B_str[H[J - 1]]);
                    printf("%s DROPS TO %s\n", B_str[H[J - 1]], B_str[H[J - 3]]);
                    G = H[J - 3]; G1 = H[J - 1]; G2 = H[J - 2]; Z1 = 2;
                } else if (P == 3) {
                    printf(" A ' 3 ON 2 ' WITH A ' TRAILER '!\n");
                    printf("%s GIVES TO %s WHO SHUFFLES IT OFF TO\n", B_str[H[J - 4]], B_str[H[J - 2]]);
                    printf("%s WHO FIRES A WING TO WING PASS TO \n", B_str[H[J - 1]]);
                    printf("%s AS HE CUTS IN ALONE!!\n", B_str[H[J - 3]]);
                    G = H[J - 3]; G1 = H[J - 1]; G2 = H[J - 2]; Z1 = 1;
                }
            }
            
        pass_shot_input:
            get_input("SHOT? ", input_buf, sizeof(input_buf));
            S = atoi(input_buf);
            if (S < 1 || S > 4) goto pass_shot_input;

            if (C == 1) printf("%s", A_str[G]);
            else printf("%s", B_str[G]);

            if (S == 1) {
                printf(" LET'S A BIG SLAP SHOT GO!!\n");
                Z = 4 + Z1;
            } else if (S == 2) {
                printf(" RIPS A WRIST SHOT OFF\n");
                Z = 2 + Z1;
            } else if (S == 3) {
                printf(" GETS A BACKHAND OFF\n");
                Z = 3 + Z1;
            } else if (S == 4) {
                printf(" SNAPS OFF A SNAP SHOT\n");
                Z = 2 + Z1;
            }
        }

    area_input:
        ;
        int A_val;
        get_input("AREA? ", input_buf, sizeof(input_buf));
        A_val = atoi(input_buf);
        if (A_val < 1 || A_val > 4) goto area_input;

        if (C == 1) S2++;
        else S3++;

        int A1 = (int)(4.0 * gw_rnd()) + 1;
        if (A_val != A1) goto not_goal;

    check_save:
        H[20] = (int)(100.0 * gw_rnd()) + 1;
        if (Z != 0 && (H[20] / Z) * Z == H[20]) goto goal_save;

        if (C == 1) {
            printf("GOAL %s\n", A_str[7]);
            H[9]++; // Team 1 score
        } else {
            printf("SCORE %s\n", B_str[7]);
            H[8]++; // Team 2 score
        }

        for (int B1 = 1; B1 <= 25; B1++) printf("\a");
        printf("\n");

        printf("SCORE: ");
        if (H[8] > H[9]) {
            printf("%s : %d\t%s : %d\n", B_str[7], H[8], A_str[7], H[9]);
        } else {
            printf("%s : %d\t%s : %d\n", A_str[7], H[9], B_str[7], H[8]);
        }

        if (C == 1) {
            printf("GOAL SCORED BY: %s", A_str[G]);
            if (G1 != 0) {
                if (G2 != 0) {
                    printf(" ASSISTED BY: %s AND %s\n", A_str[G1], A_str[G2]);
                } else {
                    printf(" ASSISTED BY: %s\n", A_str[G1]);
                }
            } else {
                printf(" UNASSISTED.\n");
            }
            T_goals[G]++;
            if (G1 != 0) T1_assists[G1]++;
            if (G2 != 0) T1_assists[G2]++;
        } else {
            printf("GOAL SCORED BY: %s", B_str[G]);
            if (G1 != 0) {
                if (G2 != 0) {
                    printf(" ASSISTED BY: %s AND %s\n", B_str[G1], B_str[G2]);
                } else {
                    printf(" ASSISTED BY: %s\n", B_str[G1]);
                }
            } else {
                printf(" UNASSISTED\n");
            }
            T2_goals[G]++;
            if (G1 != 0) T3_assists[G1]++;
            if (G2 != 0) T3_assists[G2]++;
        }
        goto end_of_minute;

    goal_save:
        ;
        int A2 = (int)(100.0 * gw_rnd()) + 1;
        if ((A2 / 4) * 4 == A2) {
            if (C == 1) {
                printf("SAVE %s --  REBOUND\n", B_str[6]);
            } else {
                printf("SAVE %s --  FOLLOW UP\n", A_str[6]);
            }
            goto check_save;
        }

    not_goal:
        ;
        int S1 = (int)(6.0 * gw_rnd()) + 1;
        if (C == 1) {
            if (S1 == 1) {
                printf("KICK SAVE AND A BEAUTY BY %s\n", B_str[6]);
                printf("CLEARED OUT BY %s\n", B_str[3]);
                goto faceoff;
            } else if (S1 == 2) {
                printf("WHAT A SPECTACULAR GLOVE SAVE BY %s\n", B_str[6]);
                printf("AND %s GOLFS IT INTO THE CROWD\n", B_str[6]);
                goto end_of_minute;
            } else if (S1 == 3) {
                printf("SKATE SAVE ON A LOW STEAMER BY %s\n", B_str[6]);
                goto faceoff;
            } else if (S1 == 4) {
                printf("PAD SAVE BY %s OFF THE STICK\n", B_str[6]);
                printf("OF %s AND %s COVERS UP\n", A_str[G], B_str[6]);
                goto end_of_minute;
            } else if (S1 == 5) {
                printf("WHISTLES ONE OVER THE HEAD OF %s\n", B_str[6]);
                goto faceoff;
            } else if (S1 == 6) {
                printf("%s MAKES A FACE SAVE!! AND HE IS HURT\n", B_str[6]);
                printf("THE DEFENSEMAN %s COVERS UP FOR HIM\n", B_str[5]);
                goto end_of_minute;
            }
        } else {
            if (S1 == 1) {
                printf("STICK SAVE BY %s\n", A_str[6]);
                printf("AND CLEARED OUT BY %s\n", A_str[4]);
                goto faceoff;
            } else if (S1 == 2) {
                printf("OH MY GOD!! %s RATTLES ONE OFF THE POST\n", B_str[G]);
                printf("TO THE RIGHT OF %s AND %s COVERS ", A_str[6], A_str[6]);
                printf("ON THE LOOSE PUCK!\n");
                goto end_of_minute;
            } else if (S1 == 3) {
                printf("SKATE SAVE BY %s\n", A_str[6]);
                printf("%s WHACKS THE LOOSE PUCK INTO THE STANDS\n", A_str[6]);
                goto end_of_minute;
            } else if (S1 == 4) {
                printf("STICK SAVE BY %s AND HE CLEARS IT OUT HIMSELF\n", A_str[6]);
                goto faceoff;
            } else if (S1 == 5) {
                printf("KICKED OUT BY %s\n", A_str[6]);
                printf("AND IT REBOUNDS ALL THE WAY TO CENTER ICE\n");
                goto faceoff;
            } else if (S1 == 6) {
                printf("GLOVE SAVE %s AND HE HANGS ON\n", A_str[6]);
                goto end_of_minute;
            }
        }

    end_of_minute:
        ;
    } // Next L

    for (int N = 1; N <= 30; N++) printf("\a");
    printf("\nTHAT'S THE SIREN\n\n");
    printf("               FINAL SCORE:\n");
    if (H[8] > H[9]) {
        printf("%s : %d\t%s : %d\n", B_str[7], H[8], A_str[7], H[9]);
    } else {
        printf("%s : %d\t%s : %d\n", A_str[7], H[9], B_str[7], H[8]);
    }

    printf("\n          SCORING SUMMARY\n\n");
    printf("                         %s\n", A_str[7]);
    printf("     NAME               GOALS          ASSISTS\n");
    printf("     ----               -----          -------\n");
    for (int I = 1; I <= 5; I++) {
        printf("     %-18s %-14d %d\n", A_str[I], T_goals[I], T1_assists[I]);
    }
    printf("\n");
    printf("                         %s\n", B_str[7]);
    printf("     NAME               GOALS          ASSISTS\n");
    printf("     ----               -----          -------\n");
    for (int T = 1; T <= 5; T++) {
        printf("     %-18s %-14d %d\n", B_str[T], T2_goals[T], T3_assists[T]);
    }
    printf("\n");
    printf("SHOTS ON NET\n");
    printf("%s: %d\n", A_str[7], S2);
    printf("%s: %d\n", B_str[7], S3);

    return 0;
}
