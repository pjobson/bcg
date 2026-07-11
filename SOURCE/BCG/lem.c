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
    char Z_str[256] = "GO";
    char Q_str[256];
    int B1 = 1;

    printf("%*sLEM\n", 33, "");
    printf("%*sCREATIVE COMPUTING  MORRISTOWN, NEW JERSEY\n", 14, "");

start_game:
    ;
    float M = 17.95f;
    float F1 = 5.25f;
    float R0 = 926.0f;
    float V0 = 1.29f;
    float T = 0.0f;
    float H0 = 60.0f;
    float R = R0 + H0;
    float A = -3.425f;
    float R1 = 0.0f;
    float A1 = 8.84361E-04f;
    float R3 = 0.0f;
    float A3 = 0.0f;
    float M1 = 7.45f;
    float M0 = M1;
    float B = 750.0f;
    float T1 = 0.0f;
    float F = 0.0f;
    float P = 0.0f;
    float M2 = 0.0f;
    float S = 0.0f;
    float C_ang = 0.0f;

    if (strcmp(Z_str, "YES") == 0) {
        goto instruction_options;
    }

    printf("\nLUNAR LANDING SIMULATION\n\n");

ask_experienced:
    get_input("HAVE YOU FLOWN AN APOLLO/LEM MISSION BEFORE (YES OR NO)? ", input_buf, sizeof(input_buf));
    for (int i = 0; input_buf[i]; i++) input_buf[i] = (char)toupper((unsigned char)input_buf[i]);
    strcpy(Q_str, input_buf);

    if (strcmp(Q_str, "YES") == 0) {
        printf("\nINPUT MEASUREMENT OPTION NUMBER\n");
        goto ask_measurement_num;
    } else if (strcmp(Q_str, "NO") == 0) {
        goto ask_measurement;
    } else {
        printf("JUST ANSWER THE QUESTION, PLEASE, ");
        goto ask_experienced;
    }

ask_measurement:
    printf("\nWHICH SYSTEM OF MEASUREMENT DO YOU PREFER?\n");
    printf(" 1=METRIC     0=ENGLISH\n");
    printf("ENTER THE APPROPRIATE NUMBER\n");

ask_measurement_num:
    get_input("? ", input_buf, sizeof(input_buf));
    int K = atoi(input_buf);
    printf("\n");

    float Z_factor, G3, G5;
    char M_str[256], N_str[256];

    if (K == 0) {
        Z_factor = 6080.0f;
        strcpy(M_str, "FEET");
        G3 = 0.592f;
        strcpy(N_str, "N.MILES");
        G5 = Z_factor;
    } else if (K == 1) {
        Z_factor = 1852.8f;
        strcpy(M_str, "METERS");
        G3 = 3.6f;
        strcpy(N_str, " KILOMETERS");
        G5 = 1000.0f;
    } else {
        goto ask_measurement; // or 220
    }

    if (B1 == 3) goto header_print;
    if (strcmp(Q_str, "YES") == 0) goto print_input_header;

    printf("\n  YOU ARE ON A LUNAR LANDING MISSION.  AS THE PILOT OF\n");
    printf("THE LUNAR EXCURSION MODULE, YOU WILL BE EXPECTED TO\n");
    printf("GIVE CERTAIN COMMANDS TO THE MODULE NAVIGATION SYSTEM.\n");
    printf("THE ON-BOARD COMPUTER WILL GIVE A RUNNING ACCOUNT\n");
    printf("OF INFORMATION NEEDED TO NAVIGATE THE SHIP.\n\n\n");
    printf("THE ATTITUDE ANGLE CALLED FOR IS DESCRIBED AS FOLLOWS.\n");
    printf("+ OR -180 DEGREES IS DIRECTLY AWAY FROM THE MOON\n");
    printf("-90 DEGREES IS ON A TANGENT IN THE DIRECTION OF ORBIT\n");
    printf("+90 DEGREES IS ON A TANGENT FROM THE DIRECTION OF ORBIT\n");
    printf("0 (ZERO) DEGREES IS DIRECTLY TOWARD THE MOON\n\n");
    printf("%*s-180|+180\n", 29, "");
    printf("%*s^\n", 33, "");
    printf("%*s-90 < -+- > +90\n", 26, "");
    printf("%*s!\n", 33, "");
    printf("%*s0\n", 33, "");
    printf("%*s<<<< DIRECTION OF ORBIT <<<<\n\n", 20, "");
    printf("%*s------ SURFACE OF MOON ------\n\n\n", 19, "");
    printf("ALL ANGLES BETWEEN -180 AND +180 DEGREES ARE ACCEPTED.\n\n");
    printf("1 FUEL UNIT = 1 SEC. AT MAX THRUST\n");
    printf("ANY DISCREPANCIES ARE ACCOUNTED FOR IN THE USE OF FUEL\n");
    printf("FOR AN ATTITUDE CHANGE.\n");
    printf("AVAILABLE ENGINE POWER: 0 (ZERO) AND ANY VALUE BETWEEN\n");
    printf("10 AND 100 PERCENT.\n\n");
    printf("NEGATIVE THRUST OR TIME IS PROHIBITED.\n\n\n");

print_input_header:
    printf("INPUT: TIME INTERVAL IN SECONDS ------ (T)\n");
    printf("       PERCENTAGE OF THRUST ---------- (P)\n");
    printf("       ATTITUDE ANGLE IN DEGREES ----- (A)\n\n");

    if (strcmp(Q_str, "YES") != 0) {
        printf("FOR EXAMPLE:\n");
        printf("T,P,A? 10,65,-60\n");
        printf("TO ABORT THE MISSION AT ANY TIME, ENTER 0,0,0\n\n");
    }

    printf("OUTPUT: TOTAL TIME IN ELAPSED SECONDS\n");
    printf("        HEIGHT IN %s\n", M_str);
    printf("        DISTANCE FROM LANDING SITE IN %s\n", M_str);
    printf("        VERTICAL VELOCITY IN %s/SECOND\n", M_str);
    printf("        HORIZONTAL VELOCITY IN %s/SECOND\n", M_str);
    printf("        FUEL UNITS REMAINING\n\n");

header_print:
    // Fallthrough to loop
    ;

main_loop:
    printf("\nT,P,A? ");
    if (!fgets(input_buf, sizeof(input_buf), stdin)) exit(0);
    
    // Replace commas with spaces
    for (int i = 0; input_buf[i]; i++) {
        if (input_buf[i] == ',') input_buf[i] = ' ';
    }
    
    if (sscanf(input_buf, "%f %f %f", &T1, &F, &P) != 3) {
        printf("INVALID INPUT FORMAT\n");
        goto main_loop;
    }

    F = F / 100.0f;
    if (T1 < 0) {
        printf("\nTHIS SPACECRAFT IS NOT ABLE TO VIOLATE THE SPACE-\n");
        printf("TIME CONTINUUM.\n");
        goto main_loop;
    }
    if (T1 == 0) {
        printf("\nMISSION ABENDED\n");
        goto ask_try_again;
    }
    if (fabs(F - 0.05f) > 1.0f || fabs(F - 0.05f) < 0.05f) {
        printf("\nIMPOSSIBLE THRUST VALUE ");
        if (F < 0) printf("NEGATIVE\n");
        else if (F - 0.05f < 0.05f) printf("TOO SMALL\n");
        else printf("TOO LARGE\n");
        goto main_loop;
    }
    if (fabs(P) > 180.0f) {
        printf("\nIF YOU WANT TO SPIN AROUND, GO OUTSIDE THE MODULE\n");
        printf("FOR AN E.V.A.\n");
        goto main_loop;
    }

recalc:
    ;
    float N_val = 20.0f;
    if (T1 >= 400.0f) {
        N_val = T1 / 20.0f;
    }
    T1 = T1 / N_val;
    P = P * 3.14159f / 180.0f;
    S = sin(P);
    C_ang = cos(P);
    M2 = M0 * T1 * F / B;
    R3 = -0.5f * R0 * pow(V0 / R, 2) + R * A1 * A1;
    A3 = -2.0f * R1 * A1 / R;

    for (int I = 1; I <= (int)N_val; I++) {
        if (M1 == 0) {
            F = 0;
            M2 = 0;
        } else {
            M1 = M1 - M2;
            if (M1 <= 0) {
                F = F * (1.0f + M1 / M2);
                M2 = M1 + M2;
                printf("YOU ARE OUT OF FUEL.\n");
                M1 = 0;
            }
        }
        
        M = M - 0.5f * M2;
        float R4 = R3;
        R3 = -0.5f * R0 * pow(V0 / R, 2) + R * A1 * A1;
        float R2 = (3.0f * R3 - R4) / 2.0f + 0.00526f * F1 * F * C_ang / M;
        float A4 = A3;
        A3 = -2.0f * R1 * A1 / R;
        float A2 = (3.0f * A3 - A4) / 2.0f + 0.0056f * F1 * F * S / (M * R);
        
        float X = R1 * T1 + 0.5f * R2 * T1 * T1;
        R = R + X;
        H0 = H0 + X;
        R1 = R1 + R2 * T1;
        A = A + A1 * T1 + 0.5f * A2 * T1 * T1;
        A1 = A1 + A2 * T1;
        M = M - 0.5f * M2;
        T = T + T1;
        
        if (H0 < 3.287828E-04f) break;
    }

    float H_val = H0 * Z_factor;
    float H1 = R1 * Z_factor;
    float D_val = R0 * A * Z_factor;
    float D1 = R * A1 * Z_factor;
    float T2 = M1 * B / M0;

    printf(" %.2f       %.2f       %.2f       %.2f       %.2f       %.2f\n", T, H_val, D_val, H1, D1, T2);

    if (H0 < 3.287828E-04f) {
        if (R1 < -8.21957E-04f || fabs(R * A1) > 4.93174E-04f || H0 < -3.287828E-04f) {
            printf("\nCRASH !!!!!!!!!!!!!!!!\n");
            printf("YOUR IMPACT CREATED A CRATER %.2f %s DEEP.\n", fabs(H_val), M_str);
            float X1 = sqrt(D1 * D1 + H1 * H1) * G3;
            printf("AT CONTACT YOU WERE TRAVELING %.2f %s/HR\n", X1, N_str);
        } else if (fabs(D_val) > 10.0f * Z_factor) {
            printf("YOU ARE DOWN SAFELY - \n\n");
            printf("BUT MISSED THE LANDING SITE BY %.2f %s.\n", fabs(D_val / G5), N_str);
        } else {
            printf("\nTRANQUILITY BASE HERE -- THE EAGLE HAS LANDED.\n");
            printf("CONGRATULATIONS -- THERE WAS NO SPACECRAFT DAMAGE.\n");
            printf("YOU MAY NOW PROCEED WITH SURFACE EXPLORATION.\n");
        }
        goto ask_try_again;
    }

    if (R0 * A > 164.474f) {
        printf("\nYOU HAVE BEEN LOST IN SPACE WITH NO HOPE OF RECOVERY.\n");
        goto ask_try_again;
    }

    if (M1 > 0) {
        goto main_loop;
    }

    T1 = 20.0f;
    F = 0;
    P = 0;
    goto recalc;

ask_try_again:
    printf("\nDO YOU WANT TO TRY IT AGAIN (YES/NO)? ");
    if (!fgets(input_buf, sizeof(input_buf), stdin)) exit(0);
    trim_newline(input_buf);
    for (int i = 0; input_buf[i]; i++) input_buf[i] = (char)toupper((unsigned char)input_buf[i]);
    strcpy(Z_str, input_buf);

    if (strcmp(Z_str, "YES") == 0) {
        goto start_game;
    } else if (strcmp(Z_str, "NO") == 0) {
        printf("\nTOO BAD, THE SPACE PROGRAM HATES TO LOSE EXPERIENCED\n");
        printf("ASTRONAUTS.\n");
        return 0;
    } else {
        goto ask_try_again;
    }

instruction_options:
    printf("\nOK, DO YOU WANT THE COMPLETE INSTRUCTIONS OR THE INPUT -\n");
    printf("OUTPUT STATEMENTS?\n");
    printf("1=COMPLETE INSTRUCTIONS\n");
    printf("2=INPUT-OUTPUT STATEMENTS\n");
    printf("3=NEITHER\n");
    
ask_b1:
    get_input("? ", input_buf, sizeof(input_buf));
    B1 = atoi(input_buf);
    strcpy(Q_str, "NO");
    
    if (B1 == 1) goto ask_measurement;
    strcpy(Q_str, "YES");
    if (B1 == 2) goto print_input_header;
    if (B1 == 3) goto print_input_header;
    goto instruction_options;

    return 0;
}
