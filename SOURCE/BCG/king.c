#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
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
    int N5 = 8;
    int X5 = 0;
    
    printf("%*sKING\n", 33, "");
    printf("%*sCREATIVE COMPUTING  MORRISTOWN, NEW JERSEY\n\n\n\n", 14, "");
    
    get_input("DO YOU WANT INSTRUCTIONS? ", input_buf, sizeof(input_buf));
    for (int i = 0; input_buf[i]; i++) input_buf[i] = (char)toupper((unsigned char)input_buf[i]);

    float A = 0, B = 0, C = 0, D = 0;
    int X = 0; // flag for having shown the farm land message

    if (strcmp(input_buf, "AGAIN") == 0) {
        goto restore_game;
    } else if (input_buf[0] == 'N') {
        goto init_game;
    } else {
        printf("\n\n\n");
        printf("CONGRATULATIONS! YOU'VE JUST BEEN ELECTED PREMIER OF SETATS\n");
        printf("DETINU, A SMALL COMMUNIST ISLAND 30 BY 70 MILES LONG. YOUR\n");
        printf("JOB IS TO DECIDE UPON THE CONTRY'S BUDGET AND DISTRIBUTE\n");
        printf("MONEY TO YOUR COUNTRYMEN FROM THE COMMUNAL TREASURY.\n");
        printf("THE MONEY SYSTEM IS RALLODS, AND EACH PERSON NEEDS 100\n");
        printf("RALLODS PER YEAR TO SURVIVE. YOUR COUNTRY'S INCOME COMES\n");
        printf("FROM FARM PRODUCE AND TOURISTS VISITING YOUR MAGNIFICENT\n");
        printf("FORESTS, HUNTING, FISHING, ETC. HALF YOUR LAND IS FARM LAND\n");
        printf("WHICH ALSO HAS AN EXCELLENT MINERAL CONTENT AND MAY BE SOLD\n");
        printf("TO FOREIGN INDUSTRY (STRIP MINING) WHO IMPORT AND SUPPORT\n");
        printf("THEIR OWN WORKERS. CROPS COST BETWEEN 10 AND 15 RALLODS PER\n");
        printf("SQUARE MILE TO PLANT.\n");
        printf("YOUR GOAL IS TO COMPLETE YOUR %d YEAR TERM OF OFFICE.\n", N5);
        printf("GOOD LUCK!\n\n");
    }

init_game:
    A = (float)((int)(60000.0 + (1000.0 * gw_rnd()) - (1000.0 * gw_rnd())));
    B = (float)((int)(500.0 + (10.0 * gw_rnd()) - (10.0 * gw_rnd())));
    C = 0.0;
    D = 2000.0;
    X5 = 0;

main_loop:
    ;
    float W = (float)((int)(10.0 * gw_rnd() + 95.0));
    printf("\nYOU NOW HAVE %.0f RALLODS IN THE TREASURY.\n", A);
    printf("%.0f COUNTRYMEN, ", B);
    
    float V9 = (float)((int)(((gw_rnd() / 2.0) * 10.0 + 10.0)));
    
    if (C != 0) {
        printf("%.0f FOREIGN WORKERS, ", C);
    }
    printf("AND %.0f SQ. MILES OF LAND.\n", D);
    printf("THIS YEAR INDUSTRY WILL BUY LAND FOR %.0f RALLODS PER SQUARE MILE.\n", W);
    printf("LAND CURRENTLY COSTS %.0f RALLODS PER SQUARE MILE TO PLANT.\n\n", V9);

    float H, I, J, K;

input_H:
    get_input("HOW MANY SQUARE MILES DO YOU WISH TO SELL TO INDUSTRY? ", input_buf, sizeof(input_buf));
    H = (float)atof(input_buf);
    if (H < 0) goto input_H;
    if (H > D - 1000.0f) {
        printf("***  THINK AGAIN. YOU ONLY HAVE %.0f SQUARE MILES OF FARM LAND.\n", D - 1000.0f);
        if (X == 0) {
            printf("\n(FOREIGN INDUSTRY WILL ONLY BUY FARM LAND BECAUSE\n");
            printf("FOREST LAND IS UNECONOMICAL TO STRIP MINE DUE TO TREES,\n");
            printf("THICKER TOP SOIL, ETC.)\n");
            X = 1;
        }
        goto input_H;
    }
    
    D = (float)((int)(D - H));
    A = (float)((int)(A + (H * W)));

input_I:
    get_input("HOW MANY RALLODS WILL YOU DISTRIBUTE AMONG YOUR COUNTRYMEN? ", input_buf, sizeof(input_buf));
    I = (float)atof(input_buf);
    if (I < 0) goto input_I;
    if (I > A) {
        printf("   THINK AGAIN. YOU'VE ONLY %.0f RALLODS IN THE TREASURY\n", A);
        goto input_I;
    }
    if (I == A) {
        J = 0;
        K = 0;
        A = 0;
        goto exit_inputs;
    }

    A = (float)((int)(A - I));

input_J:
    get_input("HOW MANY SQUARE MILES DO YOU WISH TO PLANT? ", input_buf, sizeof(input_buf));
    J = (float)atof(input_buf);
    if (J < 0) goto input_J;
    if (J > B * 2.0f) {
        printf("   SORRY, BUT EACH COUNTRYMAN CAN ONLY PLANT 2 SQ. MILES.\n");
        goto input_J;
    }
    if (J > D - 1000.0f) {
        printf("   SORRY, BUT YOU'VE ONLY %.0f SQ. MILES OF FARM LAND.\n", D - 1000.0f);
        goto input_J;
    }
    
    float U1 = (float)((int)(J * V9));
    if (U1 > A) {
        printf("   THINK AGAIN. YOU'VE ONLY %.0f RALLODS LEFT IN THE TREASURY.\n", A);
        goto input_J;
    }
    if (U1 == A) {
        K = 0;
        A = 0;
        goto exit_inputs;
    }

    A = A - U1;

input_K:
    get_input("HOW MANY RALLODS DO YOU WISH TO SPEND ON POLLUTION CONTROL? ", input_buf, sizeof(input_buf));
    K = (float)atof(input_buf);
    if (K < 0) goto input_K;
    if (K > A) {
        printf("   THINK AGAIN. YOU ONLY HAVE %.0f RALLODS REMAINING.\n", A);
        goto input_K;
    }

exit_inputs:
    if (H == 0 && I == 0 && J == 0 && K == 0) {
        printf("\nGOODBYE.\n");
        printf("(IF YOU WISH TO CONTINUE THIS GAME AT A LATER DATE, ANSWER\n");
        printf("'AGAIN' WHEN ASKED IF YOU WANT INSTRUCTIONS AT THE START\n");
        printf("OF THE GAME).\n");
        return 0;
    }

    printf("\n\n");
    A = (float)((int)(A - K));
    float A4 = A;

    float starved = 0;
    if ((int)(I / 100.0f - B) < 0) {
        if (I / 100.0f < 50.0f) goto hate_guts;
        starved = (float)((int)(B - (I / 100.0f)));
        printf("%.0f COUNTRYMEN DIED OF STARVATION\n", starved);
    }

    float F1 = (float)((int)(gw_rnd() * (2000.0f - D)));
    if (K < 25.0f) {
        // do nothing
    } else {
        F1 = (float)((int)(F1 / (K / 25.0f)));
    }
    
    if (F1 > 0) {
        printf("%.0f COUNTRYMEN DIED OF CARBON-MONOXIDE AND DUST INHALATION\n", F1);
    }

    float B5 = 0;
    if ((int)(I / 100.0f - B) < 0) {
        printf("   YOU WERE FORCED TO SPEND %.0f RALLODS ON FUNERAL EXPENSES\n", (float)((int)((F1 + starved) * 9.0f)));
        B5 = (float)((int)(F1 + starved));
        A = (float)((int)(A - ((F1 + starved) * 9.0f)));
    } else {
        if (F1 > 0) {
            printf("   YOU WERE FORCED TO SPEND %.0f RALLODS ON FUNERAL EXPENSES.\n", (float)((int)(F1 * 9.0f)));
            B5 = F1;
            A = (float)((int)(A - (F1 * 9.0f)));
        }
    }

    if (A < 0) {
        printf("   INSUFFICIENT RESERVES TO COVER COST - LAND WAS SOLD\n");
        D = (float)((int)(D + (A / W)));
        A = 0;
    }
    B = (float)((int)(B - B5));

    float C1 = 0;
    if (H != 0) {
        C1 = (float)((int)(H + (gw_rnd() * 10.0f) - (gw_rnd() * 20.0f)));
        if (C <= 0) {
            C1 += 20.0f;
        }
        printf("%.0f WORKERS CAME TO THE COUNTRY AND ", C1);
    }

    float P1 = (float)((int)(((I / 100.0f - B) / 10.0f) + (K / 25.0f) - ((2000.0f - D) / 50.0f) - (F1 / 2.0f)));
    printf("%.0f COUNTRYMEN ", (float)fabs(P1));
    if (P1 < 0) {
        printf("LEFT THE ISLAND.\n");
    } else {
        printf("CAME TO THE ISLAND.\n");
    }
    
    B = (float)((int)(B + P1));
    C = (float)((int)(C + C1));

    float U2 = (float)((int)(((2000.0f - D) * ((gw_rnd() + 1.5f) / 2.0f))));
    if (C != 0) {
        printf("OF %.0f SQ. MILES PLANTED, ", (float)((int)J));
        if (J <= U2) {
            U2 = J;
        }
        printf("YOU HARVESTED %.0f SQ. MILES OF CROPS.\n", (float)((int)(J - U2)));
        
        // Wait, T1 in original code is undefined! Line 1344 IF T1>=2 THEN 1370
        // In GW-BASIC, undefined variables are 0. So T1 is always 0.
        int T1 = 0;
        if (U2 != 0 && T1 < 2) {
            printf("   (DUE TO ");
            if (T1 != 0) printf("INCREASED ");
            printf("AIR AND WATER POLLUTION FROM FOREIGN INDUSTRY.)\n");
        }
    }
    
    float Q_val = (float)((int)((J - U2) * (W / 2.0f)));
    printf("MAKING %.0f RALLODS.\n", (float)((int)Q_val));
    A = (float)((int)(A + Q_val));

    float V1 = (float)((int)(((B - P1) * 22.0f) + (gw_rnd() * 500.0f)));
    float V2 = (float)((int)((2000.0f - D) * 15.0f));
    printf(" YOU MADE %.0f RALLODS FROM TOURIST TRADE.\n", (float)fabs((float)((int)(V1 - V2))));

    float V3 = 0; // Wait, V3 is also undefined, but updated! 1450 V3=INT(A+V3) -- Wait, V3 is cumulative? NO, V3 starts at 0.
    // Line 1420 IF V2=0 THEN 1450
    // Line 1425 IF V1-V2>=V3 THEN 1450
    if (V2 != 0 && (V1 - V2) < V3) {
        printf("   DECREASE BECAUSE ");
        float G1 = 10.0f * gw_rnd();
        if (G1 <= 2) printf("FISH POPULATION HAS DWINDLED DUE TO WATER POLLUTION.\n");
        else if (G1 <= 4) printf("AIR POLLUTION IS KILLING GAME BIRD POPULATION.\n");
        else if (G1 <= 6) printf("MINERAL BATHS ARE BEING RUINED BY WATER POLLUTION.\n");
        else if (G1 <= 8) printf("UNPLEASANT SMOG IS DISCOURAGING SUN BATHERS.\n");
        else printf("HOTELS ARE LOOKING SHABBY DUE TO SMOG GRIT.\n");
    }
    
    // In original code:
    // 1450 V3=INT(A+V3)
    // 1451 A=INT(A+V3)
    // BUT WAIT: A = A + V3. But V3 was just updated to INT(A + V3). So A = A + A + V3!
    V3 = (float)((int)(A + V3));
    A = (float)((int)(A + V3));

    if (B5 > 200.0f) goto dead_many;
    if (B < 343.0f) goto hate_guts;
    if ((A4 / 100.0f) > 5.0f) {
        if (B5 - F1 >= 2.0f) goto left_over_money;
    }

    if (C > B) {
        printf("\n\n");
        printf("THE NUMBER OF FOREIGN WORKERS HAS EXCEEDED THE NUMBER\n");
        printf("OF COUNTRYMEN. AS A MINORITY, THEY HAVE REVOLTED AND\n");
        printf("TAKEN OVER THE COUNTRY.\n");
        if (gw_rnd() <= 0.5f) {
            printf("YOU HAVE BEEN THROWN OUT OF OFFICE AND ARE NOW\n");
            printf("RESIDING IN PRISON.\n");
        } else {
            printf("YOU HAVE BEEN ASSASSINATED.\n");
        }
        goto game_over;
    }

    if (N5 - 1 == X5) {
        printf("\n\n");
        printf("CONGRATULATIONS!!!!!!!!!!!!!!!!!!\n");
        printf("YOU HAVE SUCCESFULLY COMPLETED YOUR %d YEAR TERM\n", N5);
        printf("OF OFFICE. YOU WERE, OF COURSE, EXTREMELY LUCKY, BUT\n");
        printf("NEVERTHELESS, IT'S QUITE AN ACHIEVEMENT. GOODBYE AND GOOD\n");
        printf("LUCK - YOU'LL PROBABLY NEED IT IF YOU'RE THE TYPE THAT\n");
        printf("PLAYS THIS GAME.\n");
        goto game_over;
    }

    X5++;
    B5 = 0;
    goto main_loop;

restore_game:
input_x5:
    get_input("HOW MANY YEARS HAD YOU BEEN IN OFFICE WHEN INTERRUPTED? ", input_buf, sizeof(input_buf));
    X5 = atoi(input_buf);
    if (X5 < 0) goto game_over;
    if (X5 >= 8) {
        printf("   COME ON, YOUR TERM IN OFFICE IS ONLY %d YEARS.\n", N5);
        goto input_x5;
    }
    get_input("HOW MUCH DID YOU HAVE IN THE TREASURY? ", input_buf, sizeof(input_buf));
    A = (float)atof(input_buf);
    if (A < 0) goto game_over;

    get_input("HOW MANY COUNTRYMEN? ", input_buf, sizeof(input_buf));
    B = (float)atof(input_buf);
    if (B < 0) goto game_over;

    get_input("HOW MANY WORKERS? ", input_buf, sizeof(input_buf));
    C = (float)atof(input_buf);
    if (C < 0) goto game_over;
input_D:
    get_input("HOW MANY SQUARE MILES OF LAND? ", input_buf, sizeof(input_buf));
    D = (float)atof(input_buf);
    if (D < 0) goto game_over;
    if (D > 2000.0f) {
        printf("   COME ON, YOU STARTED WITH 1000 SQ. MILES OF FARM LAND\n");
        printf("   AND 10,000 SQ. MILES OF FOREST LAND.\n");
        goto input_D;
    }
    if (D > 1000.0f) {
        goto main_loop;
    }
    printf("   COME ON, YOU STARTED WITH 1000 SQ. MILES OF FARM LAND\n");
    printf("   AND 10,000 SQ. MILES OF FOREST LAND.\n");
    goto input_D;

dead_many:
    printf("\n\n");
    printf("%.0f COUNTRYMEN DIED IN ONE YEAR!!!!!\n", B5);
    printf("DUE TO THIS EXTREME MISMANAGEMENT, YOU HAVE NOT ONLY\n");
    printf("BEEN IMPEACHED AND THROWN OUT OF OFFICE, BUT YOU\n");
    int M6 = (int)(gw_rnd() * 10.0f);
    if (M6 <= 3) printf("ALSO HAD YOUR LEFT EYE GOUGED OUT!\n");
    else if (M6 <= 6) printf("HAVE ALSO GAINED A VERY BAD REPUTATION.\n");
    else printf("HAVE ALSO BEEN DECLARED NATIONAL FINK.\n");
    goto game_over;

hate_guts:
    printf("\n\n");
    printf("OVER ONE THIRD OF THE POPULTATION HAS DIED SINCE YOU\n");
    printf("WERE ELECTED TO OFFICE. THE PEOPLE (REMAINING)\n");
    printf("HATE YOUR GUTS.\n");
    if (gw_rnd() <= 0.5f) {
        printf("YOU HAVE BEEN THROWN OUT OF OFFICE AND ARE NOW\n");
        printf("RESIDING IN PRISON.\n");
    } else {
        printf("YOU HAVE BEEN ASSASSINATED.\n");
    }
    goto game_over;

left_over_money:
    printf("\n");
    printf("MONEY WAS LEFT OVER IN THE TREASURY WHICH YOU DID\n");
    printf("NOT SPEND. AS A RESULT, SOME OF YOUR COUNTRYMEN DIED\n");
    printf("OF STARVATION. THE PUBLIC IS ENRAGED AND YOU HAVE\n");
    printf("BEEN FORCED TO EITHER RESIGN OR COMMIT SUICIDE.\n");
    printf("THE CHOICE IS YOURS.\n");
    printf("IF YOU CHOOSE THE LATTER, PLEASE TURN OFF YOUR COMPUTER\n");
    printf("BEFORE PROCEEDING.\n");

game_over:
    printf("\n\n");
    return 0;
}
