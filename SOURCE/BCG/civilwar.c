#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>
#include "compat.h"

void uppercase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = (char)toupper((unsigned char)str[i]);
    }
}

void read_string(char *buf, int max_len) {
    if (fgets(buf, max_len, stdin) != NULL) {
        size_t len = strlen(buf);
        if (len > 0 && buf[len-1] == '\n') buf[len-1] = '\0';
    } else {
        buf[0] = '\0';
    }
}

int main(void) {
    char C_str[15][32] = {
        "", "BULL RUN", "SHILOH", "SEVEN DAYS", "SECOND BULL RUN", "ANTIETAM",
        "FREDERICKSBURG", "MURFREESBORO", "CHANCELLORSVILLE", "VICKSBURG",
        "GETTYSBURG", "CHICKAMAUGA", "CHATTANOOGA", "SPOTSYLVANIA", "ATLANTA"
    };
    float M1_arr[15] = {0, 18000, 40000, 95000, 54000, 40000, 75000, 38000, 32000, 50000, 72500, 66000, 37000, 62000, 65000};
    float M2_arr[15] = {0, 18500, 44894, 115000, 63000, 50000, 120000, 45000, 90000, 70000, 85000, 60000, 60000, 110000, 100000};
    float C1_arr[15] = {0, 1967, 10699, 20614, 10000, 10000, 5377, 11000, 13000, 12000, 20000, 18000, 36700, 17723, 8500};
    float C2_arr[15] = {0, 2708, 13047, 15849, 14000, 12000, 12653, 12000, 17197, 19000, 23000, 16000, 5800, 18000, 3700};
    int M_arr[15] = {0, 1, 3, 3, 2, 3, 1, 1, 2, 1, 3, 2, 2, 2, 1};
    float S_arr[5] = {0, 25, 25, 25, 25};
    
    char C_current[32] = "";
    float M1 = 0, M2 = 0, C1 = 0, C2 = 0;
    int M = 0;
    
    char X_str[256] = "";
    char B_str[256] = "";
    char buf[256] = "";
    
    float D_var = 0;
    int A = 0;
    float L = 0, W = 0, R1 = 0, Q1 = 0, M3 = 0, M4 = 0, P1 = 0, P2 = 0, T1 = 0, T2 = 0;
    float F_arr[3] = {0}, H_arr[3] = {0}, B_arr[3] = {0};
    float R2 = 0, Q2 = 0, C6 = 0, F = 0, W0 = 0, Y = 0, Y2 = 0, U = 0, U2 = 0;
    float I1 = 0, I2 = 0;
    float D_arr[3] = {0};
    float M5 = 0, M6 = 0, F1_var = 0;
    int I = 0, N = 0;
    float O_arr[3] = {0};
    float O = 0, O2 = 0;
    float Y1 = 0;
    float C5 = 0, E = 0, E2 = 0;
    float R_var = 0;
    float S0 = 0, S_val = 0;
    
    gw_randomize();
    
    printf("%26sCIVIL WAR\n", "");
    printf("%15sCREATIVE COMPUTING  MORRISTOWN, NEW JERSEY\n", "");
    printf("\n\n\n");
    printf("\n");
    
L_100:
    printf("DO YOU WANT INSTRUCTIONS? ");
    fflush(stdout);
L_110:
    read_string(X_str, sizeof(X_str));
    uppercase(X_str);
    if (strcmp(X_str, "YES") == 0) goto L_160;
    if (strcmp(X_str, "NO") == 0) goto L_370;
    
    printf("YES OR NO -- ");
    fflush(stdout);
    goto L_110;
    
L_160:
    printf("\n\n\n\n");
    printf("THIS IS A CIVIL WAR SIMULATION.\n");
    printf("TO PLAY TYPE A RESPONSE WHEN THE COMPUTER ASKS.\n");
    printf("REMEMBER THAT ALL FACTORS ARE INTERRELATED AND THAT YOUR\n");
    printf("RESPONSES COULD CHANGE HISTORY. FACTS AND FIGURES USED ARE\n");
    printf("BASED ON THE ACTUAL OCCURRENCE. MOST BATTLES TEND TO RESULT\n");
    printf("AS THEY DID IN THE CIVIL WAR, BUT IT ALL DEPENDS ON YOU!!\n\n");
    printf("THE OBJECT OF THE GAME IS TO WIN AS MANY BATTLES AS POSSIBLE.\n\n");
    printf("YOUR CHOICES FOR DEFENSIVE STRATEGY ARE:\n");
    printf("        (1) ARTILLERY ATTACK\n");
    printf("        (2) FORTIFICATION AGAINST FRONTAL ATTACK\n");
    printf("        (3) FORTIFICATION AGAINST FLANKING MANEUVERS\n");
    printf("        (4) FALLING BACK\n");
    printf(" YOUR CHOICES FOR OFFENSIVE STRATEGY ARE:\n");
    printf("        (1) ARTILLERY ATTACK\n");
    printf("        (2) FRONTAL ATTACK\n");
    printf("        (3) FLANKING MANEUVERS\n");
    printf("        (4) ENCIRCLEMENT\n");
    printf("YOU MAY SURRENDER BY TYPING A '5' FOR YOUR STRATEGY.\n");
    
L_370:
    printf("\n\n\n\nARE THERE TWO GENERALS PRESENT \n(ANSWER YES OR NO)? ");
    fflush(stdout);
L_380:
    read_string(B_str, sizeof(B_str));
    uppercase(B_str);
    if (strcmp(B_str, "YES") == 0) goto L_430;
    if (strcmp(B_str, "NO") != 0) goto L_380;
    
    printf("\n\nYOU ARE THE CONFEDERACY.   GOOD LUCK!\n\n");
    
L_430:
    D_var = 1;
    if (strcmp(B_str, "YES") != 0) goto L_460;
    D_var = 2;
    
L_460:
    printf("SELECT A BATTLE BY TYPING A NUMBER FROM 1 TO 14 ON\n");
    printf("REQUEST.  TYPE ANY OTHER NUMBER TO END THE SIMULATION.\n");
    printf("BUT '0' BRINGS BACK EXACT PREVIOUS BATTLE SITUATION\n");
    printf("ALLOWING YOU TO REPLAY IT\n\n");
    printf("NOTE: A NEGATIVE FOOD$ ENTRY CAUSES THE PROGRAM TO \n");
    printf("USE THE ENTRIES FROM THE PREVIOUS BATTLE\n\n");
    printf("AFTER REQUESTING A BATTLE, DO YOU WISH \nBATTLE DESCRIPTIONS \n(ANSWER YES OR NO)? ");
    fflush(stdout);
L_560:
    read_string(X_str, sizeof(X_str));
    uppercase(X_str);
    if (strcmp(X_str, "YES") == 0) goto L_600;
    if (strcmp(X_str, "NO") != 0) goto L_560;
    
L_600:
    L=0; W=0; R1=0; Q1=0; M3=0; M4=0; P1=0; P2=0; T1=0; T2=0;
    F_arr[2]=0; H_arr[2]=0; B_arr[2]=0; R2=0; Q2=0; C6=0; F=0; W0=0; Y=0; Y2=0; U=0; U2=0;
    
L_620:
    printf("\n\n\nWHICH BATTLE DO YOU WISH TO SIMULATE? ");
    fflush(stdout);
    read_string(buf, sizeof(buf));
    sscanf(buf, "%d", &A);
    
    if (A != 0) goto L_660;
    if (R_var != 0) goto L_1140; /* R_var used as "has played" flag */
    
L_660:
    if (A <= 0 || A >= 15) goto L_2860;
    
    strcpy(C_current, C_str[A]);
    M1 = M1_arr[A];
    M2 = M2_arr[A];
    C1 = C1_arr[A];
    C2 = C2_arr[A];
    M = M_arr[A];
    U = 0;
    
    /* INFLATION CALC */
    I1 = 10.0f + (L - W) * 2.0f;
    I2 = 10.0f + (W - L) * 2.0f;
    
    /* MONEY AVAILABLE */
    D_arr[1] = 100.0f * (float)floor((M1 * (100.0f - I1) / 2000.0f) * (1.0f + (R1 - Q1) / (R1 + 1.0f)) + 0.5f);
    D_arr[2] = 100.0f * (float)floor(M2 * (100.0f - I2) / 2000.0f + 0.5f);
    
    if (strcmp(B_str, "YES") != 0) goto L_1050;
    D_arr[2] = 100.0f * (float)floor((M2 * (100.0f - I2) / 2000.0f) * (1.0f + (R2 - Q2) / (R2 + 1.0f)) + 0.5f);
    
L_1050:
    /* MEN AVAILABLE */
    M5 = (float)floor(M1 * (1.0f + (P1 - T1) / (M3 + 1.0f)));
    M6 = (float)floor(M2 * (1.0f + (P2 - T2) / (M4 + 1.0f)));
    F1_var = 5.0f * M1 / 6.0f;
    
    printf("\n\n\n\n\n");
    printf("THIS IS THE BATTLE OF %s\n", C_current);
    
    if (strcmp(X_str, "NO") == 0) goto L_1150;
    
    switch (A) {
        case 1: goto L_3580;
        case 2: goto L_3620;
        case 3: goto L_3650;
        case 4: goto L_3690;
        case 5: goto L_3720;
        case 6: goto L_3750;
        case 7: goto L_3780;
        case 8: goto L_3800;
        case 9: goto L_3830;
        case 10: goto L_3860;
        case 11: goto L_3890;
        case 12: goto L_3920;
        case 13: goto L_3950;
        case 14: goto L_3980;
    }
    
L_1140:
    printf("%s INSTANT REPLAY\n", C_current);
    
L_1150:
    printf("\n");
    printf(" %-15s UNION\n", "CONFEDERACY");
    printf("MEN %-14g %g\n", M5, M6);
    printf("MONEY $%-13g $%g\n", D_arr[1], D_arr[2]);
    printf("INFLATION  %-13g%%  %g%%\n\n", I1 + 15.0f, I2);
    
    for (I = 1; I <= (int)D_var; I++) {
        if (strcmp(B_str, "YES") != 0 && I == 2) goto L_1260;
        if (I == 1) printf("CONFEDERATE GENERAL---\n");
L_1260:
        printf("HOW MUCH DO YOU WISH TO SPEND FOR\n");
L_1270:
        printf(" - FOOD......? ");
        fflush(stdout);
        read_string(buf, sizeof(buf));
        sscanf(buf, "%f", &F);
        
        if (F >= 0) goto L_1360;
        if (R1 != 0) goto L_1330;
        printf("NO PREVIOUS ENTRIES\n");
        goto L_1270;
        
L_1330:
        printf("ASSUME YOU WANT TO KEEP SAME ALLOCATIONS\n\n");
        goto L_1510;
        
L_1360:
        F_arr[I] = F;
L_1370:
        printf(" - SALARIES..? ");
        fflush(stdout);
        read_string(buf, sizeof(buf));
        sscanf(buf, "%f", &H_arr[I]);
        N = 1;
        if (H_arr[I] < 0) goto L_1490;
        
L_1410:
        printf(" - AMMUNITION? ");
        fflush(stdout);
        read_string(buf, sizeof(buf));
        sscanf(buf, "%f", &B_arr[I]);
        N = 2;
        if (B_arr[I] < 0) goto L_1490;
        printf("\n");
        
        if (F_arr[I] + H_arr[I] + B_arr[I] <= D_arr[I]) goto L_1510;
        
        printf("THINK AGAIN! YOU HAVE ONLY $%g\n", D_arr[I]);
        goto L_1270;
        
L_1490:
        printf("NEGATIVE VALUES NOT ALLOWED.\n");
        if (N == 1) goto L_1370;
        else goto L_1410;
        
L_1510:
        if (strcmp(B_str, "YES") != 0 && I == 2) goto L_1550;
        if (I == 1) printf("UNION GENERAL---\n");
    }
    
L_1550:
    for (int Z = 1; Z <= (int)D_var; Z++) {
        if (strcmp(B_str, "YES") != 0) goto L_1620;
        if (Z == 1) printf("CONFEDERATE ");
        else printf("      UNION ");
        
L_1620:
        O = ((2.0f * F_arr[Z] * F_arr[Z] + H_arr[Z] * H_arr[Z]) / (F1_var * F1_var) + 1.0f);
        if (O < 10) goto L_1660;
        printf("MORALE IS HIGH\n");
        goto L_1700;
        
L_1660:
        if (O < 5) goto L_1690;
        printf("MORALE IS FAIR\n");
        goto L_1700;
        
L_1690:
        printf("MORALE IS POOR\n");
        
L_1700:
        if (strcmp(B_str, "YES") != 0) goto L_1760;
        O_arr[Z] = O;
    }
    O2 = O_arr[2];
    O = O_arr[1];
    printf("CONFEDERATE GENERAL---\n");
    
L_1760:
    if (M != 3) goto L_1800;
    printf("YOU ARE ON THE OFFENSIVE\n");
    goto L_1840;
    
L_1800:
    if (M != 1) goto L_1830;
    printf("YOU ARE ON THE DEFENSIVE\n");
    goto L_1840;
    
L_1830:
    printf("BOTH SIDES ARE ON THE OFFENSIVE \n");
    
L_1840:
    printf("\n");
    if (strcmp(B_str, "YES") != 0) goto L_1910;
    
    for (I = 1; I <= 2; I++) {
        if (I == 1) printf("CONFEDERATE STRATEGY? ");
        else printf("UNION STRATEGY? ");
        
        goto L_1920;
        
L_1910:
        printf("YOUR STRATEGY? ");
        
L_1920:
        fflush(stdout);
        read_string(buf, sizeof(buf));
        sscanf(buf, "%f", &Y);
        
        if (fabs(Y - 3.0f) < 3.0f) goto L_1960;
        printf("STRATEGY %g NOT ALLOWED.\n", Y);
        if (strcmp(B_str, "YES") == 0) {
            if (I == 1) goto L_1840; // loosely repeating the loop
            else goto L_1920; 
        }
        goto L_1910;
        
L_1960:
        if (strcmp(B_str, "YES") == 0) goto L_2000;
        if (Y == 5) goto L_2830;
        
        /* GOSUB 3110 */
        printf("UNION STRATEGY IS ");
        if (A != 0) goto L_3180;
L_3140:
        read_string(buf, sizeof(buf));
        sscanf(buf, "%f", &Y2);
        if (Y2 <= 0) goto L_3160;
        if (Y2 < 5) goto L_1990;
L_3160:
        printf("ENTER 1 , 2 ,3 , OR 4 (USUALLY PREVIOUS UNION STRATEGY)\n");
        goto L_3140;
        
L_3180:
        S0 = 0;
        R_var = 100.0f * gw_rnd();
        for (int i_rand = 1; i_rand <= 4; i_rand++) {
            S0 = S0 + S_arr[i_rand];
            if (R_var < S0) {
                Y2 = i_rand;
                break;
            }
        }
        printf("%g\n", Y2);
        
L_1990:
        goto L_2170;
        
L_2000:
        if (I == 2) goto L_2040;
        Y1 = Y;
    }
    
L_2040:
    Y2 = Y;
    Y = Y1;
    if (Y2 == 5) goto L_2850; // Modified logic since there's no label 2020 directly
    
L_2070:
    C6 = (2.0f * C2 / 5.0f) * (1.0f + 1.0f / (2.0f * (fabs(Y2 - Y) + 1.0f)));
    C6 = C6 * (1.28f + (5.0f * M2 / 6.0f) / (B_arr[2] + 1.0f));
    C6 = (float)floor(C6 * (1.0f + 1.0f / O2) + 0.5f);
    
    E2 = 100.0f / O2;
    if (floor(C6 + E2) < M6) goto L_2190;
    C6 = (float)floor(13.0f * M6 / 20.0f);
    E2 = 7.0f * C6 / 13.0f;
    U2 = 1;
    
L_2170:
    printf("\n");
L_2190:
    printf("\n\n\n%-15sUNION\n", "CONFEDERACY");
    C5 = (2.0f * C1 / 5.0f) * (1.0f + 1.0f / (2.0f * (fabs(Y2 - Y) + 1.0f)));
    C5 = (float)floor(C5 * (1.0f + 1.0f / O) * (1.28f + F1_var / (B_arr[1] + 1.0f)) + 0.5f);
    E = 100.0f / O;
    if (C5 + 100.0f / O < M1 * (1.0f + (P1 - T1) / (M3 + 1.0f))) goto L_2270;
    
    C5 = (float)floor(13.0f * M1 / 20.0f * (1.0f + (P1 - T1) / (M3 + 1.0f)));
    E = 7.0f * C5 / 13.0f;
    U = 1;
    
L_2270:
    if (D_var == 1) goto L_2500;
L_2280:
    printf("CASUALTIES     %-14g %g\n", C5, C6);
    printf("DESERTIONS     %-14g %g\n\n", (float)floor(E), (float)floor(E2));
    
    if (strcmp(B_str, "YES") != 0) goto L_2350;
    printf("COMPARED TO THE ACTUAL CASUALTIES AT %s\n", C_current);
    printf("CONFEDERATE:%g%% OF THE ORIGINAL\n", floor(100.0f * (C5 / C1) + 0.5f));
    printf("UNION:      %g%% OF THE ORIGINAL\n\n", floor(100.0f * (C6 / C2) + 0.5f));
    
L_2350:
    if (U != 1) goto L_2380;
    if (U2 == 1) goto L_2460;
L_2380:
    if (U == 1) goto L_2420;
    if (U2 == 1) goto L_2440;
    if (C5 + E == C6 + E2) goto L_2460;
    if (C5 + E < C6 + E2) goto L_2440;
    
L_2420:
    printf("THE UNION WINS %s\n", C_current);
    goto L_2600;
    
L_2440:
    printf("THE CONFEDERACY WINS %s\n", C_current);
    goto L_2660;
    
L_2460:
    printf("BATTLE OUTCOME UNRESOLVED\n");
    W0 = W0 + 1;
    if (A == 0) goto L_2790;
    goto L_2680;
    
L_2500:
    C6 = (float)floor(17.0f * C2 * C1 / (C5 * 20.0f));
    E2 = 5.0f * O;
    goto L_2280;
    
L_2600:
    if (A == 0) goto L_2790;
    L = L + 1;
    goto L_2680;

L_2630:
    printf("YOU WIN %s\n", C_current);
L_2660:
    if (A == 0) goto L_2790;
    W = W + 1;
    
L_2680:
    T1 = T1 + C5 + E;
    T2 = T2 + C6 + E2;
    P1 = P1 + C1;
    P2 = P2 + C2;
    Q1 = Q1 + (F_arr[1] + H_arr[1] + B_arr[1]);
    Q2 = Q2 + (F_arr[2] + H_arr[2] + B_arr[2]);
    R1 = R1 + M1 * (100.0f - I1) / 20.0f;
    R2 = R2 + M2 * (100.0f - I2) / 20.0f;
    M3 = M3 + M1;
    M4 = M4 + M2;
    
    /* GOSUB 3300 */
    S_val = 3;
    S0 = 0;
    for (int i_s = 1; i_s <= 4; i_s++) {
        if (S_arr[i_s] <= 5) continue;
        S_arr[i_s] = S_arr[i_s] - S_val;
        S0 = S0 + S_val;
    }
    S_arr[(int)Y] = S_arr[(int)Y] + S0;
    
L_2790:
    U = 0; U2 = 0;
    printf("---------------\n");
    goto L_620;
    
L_2830:
    printf("THE CONFEDERACY HAS SURRENDERED\n");
    goto L_2860;
    
L_2850:
    printf("THE UNION HAS SURRENDERED.\n");
    
L_2860:
    printf("\n\n\n\n\n\n");
    printf("THE CONFEDERACY HAS WON %g BATTLES AND LOST %g\n", W, L);
    
    if (Y == 5) goto L_2940;
    if (Y2 == 5) goto L_2920;
    if (W <= L) goto L_2940;
    
L_2920:
    printf("THE CONFEDERACY HAS WON THE WAR\n");
    goto L_2950;
    
L_2940:
    printf("THE UNION HAS WON THE WAR\n");
    
L_2950:
    printf("\n");
    if (R1 == 0) goto L_3100;
    
    printf("FOR THE %g BATTLES FOUGHT (EXCUDING RERUNS)\n", W + L + W0);
    printf("   %-15s UNION\n", "CONFEDERACY");
    printf("HISTORICAL LOSSES %-14g %g\n", floor(P1 + 0.5f), floor(P2 + 0.5f));
    printf("SIMULATED LOSSES  %-14g %g\n\n", floor(T1 + 0.5f), floor(T2 + 0.5f));
    printf("    %% OF ORIGINAL %-14g %g\n", floor(100.0f * (T1 / P1) + 0.5f), floor(100.0f * (T2 / P2) + 0.5f));
    
    if (strcmp(B_str, "YES") == 0) goto L_3100;
    
    printf("\nUNION INTELLIGENCE SUGGESTS THAT THE SOUTH USED \n");
    printf("STRATEGIES 1, 2, 3, 4 IN THE FOLLOWING PERCENTAGES\n");
    printf("%g %g %g %g\n", S_arr[1], S_arr[2], S_arr[3], S_arr[4]);
    
L_3100:
    return 0;
    
L_3580:
    printf("JULY 21, 1861.  GEN. BEAUREGARD, COMMANDING THE SOUTH, MET\n");
    printf("UNION FORCES WITH GEN. MCDOWELL IN A PREMATURE BATTLE AT\n");
    printf("BULL RUN. GEN. JACKSON HELPED PUSH BACK THE UNION ATTACK.\n");
    goto L_1150;
    
L_3620:
    printf("APRIL 6-7, 1862.  THE CONFEDERATE SURPRISE ATTACK AT\n");
    printf("SHILOH FAILED DUE TO POOR ORGANIZATION.\n");
    goto L_1150;
    
L_3650:
    printf("JUNE 25-JULY 1, 1862.  GENERAL LEE (CSA) UPHELD THE\n");
    printf("OFFENSIVE THROUGHOUT THE BATTLE AND FORCED GEN. MCCLELLAN\n");
    printf("AND THE UNION FORCES AWAY FROM RICHMOND.\n");
    goto L_1150;
    
L_3690:
    printf("AUG 29-30, 1862.  THE COMBINED CONFEDERATE FORCES UNDER LEE\n");
    printf("AND JACKSON DROVE THE UNION FORCES BACK INTO WASHINGTON.\n");
    goto L_1150;
    
L_3720:
    printf("SEPT 17, 1862.  THE SOUTH FAILED TO INCORPORATE MARYLAND\n");
    printf("INTO THE CONFEDERACY.\n");
    goto L_1150;
    
L_3750:
    printf("DEC 13, 1862.  THE CONFEDERACY UNDER LEE SUCCESSFULLY\n");
    printf("REPULSED AN ATTACK BY THE UNION UNDER GEN. BURNSIDE.\n");
    goto L_1150;
    
L_3780:
    printf("DEC 31, 1862.  THE SOUTH UNDER GEN. BRAGG WON A CLOSE BATTLE.\n");
    goto L_1150;
    
L_3800:
    printf("MAY 1-6, 1863.  THE SOUTH HAD A COSTLY VICTORY AND LOST\n");
    printf("ONE OF THEIR OUTSTANDING GENERALS, 'STONEWALL' JACKSON.\n");
    goto L_1150;
    
L_3830:
    printf("JULY 4, 1863.  VICKSBURG WAS A COSTLY DEFEAT FOR THE SOUTH\n");
    printf("BECAUSE IT GAVE THE UNION ACCESS TO THE MISSISSIPPI.\n");
    goto L_1150;
    
L_3860:
    printf("JULY 1-3, 1863.  A SOUTHERN MISTAKE BY GEN. LEE AT GETTYSBURG\n");
    printf("COST THEM ONE OF THE MOST CRUCIAL BATTLES OF THE WAR.\n");
    goto L_1150;
    
L_3890:
    printf("SEPT. 15, 1863. CONFUSION IN A FOREST NEAR CHICKAMAUGA LED\n");
    printf("TO A COSTLY SOUTHERN VICTORY.\n");
    goto L_1150;
    
L_3920:
    printf("NOV. 25, 1863. AFTER THE SOUTH HAD SIEGED GEN. ROSENCRANS'\n");
    printf("ARMY FOR THREE MONTHS, GEN. GRANT BROKE THE SIEGE.\n");
    goto L_1150;
    
L_3950:
    printf("MAY 5, 1864.  GRANT'S PLAN TO KEEP LEE ISOLATED BEGAN TO\n");
    printf("FAIL HERE, AND CONTINUED AT COLD HARBOR AND PETERSBURG.\n");
    goto L_1150;
    
L_3980:
    printf("AUGUST, 1864.  SHERMAN AND THREE VETERAN ARMIES CONVERGED\n");
    printf("ON ATLANTA AND DEALT THE DEATH BLOW TO THE CONFEDERACY.\n");
    goto L_1150;
}
