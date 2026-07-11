// splat.c
// A C17 translation of the GW-BASIC classic SPLAT.
// Physics simulation of a parachute jump with fun deaths and performance tracking.

#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include "compat.h"

void input_str(char *s) {
    if (!fgets(s, 256, stdin)) exit(0);
    size_t l = strlen(s);
    if (l > 0 && s[l-1] == '\n') s[l-1] = '\0';
}

void flush_input(void) {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF);
}

// Global variables to track the successful jump altitudes
double A_arr[43] = {0};

int main(void) {
    gw_randomize();
    gw_cls();

    double D1, V, A_var, N, M, V1, A2, T, D, K, K1, I;
    char A1_str[256], B1_str[256], Z_str[256];
    int J;

    printf("                                 SPLAT\n");
    printf("               CREATIVE COMPUTING  MORRISTOWN, NEW JERSEY\n\n\n\n");
    
    printf("WELCOME TO 'SPLAT' -- THE GAME THAT SIMULATES A PARACHUTE\n");
    printf("JUMP.  TRY TO OPEN YOUR CHUTE AT THE LAST POSSIBLE\n");
    printf("MOMENT WITHOUT GOING SPLAT.\n");

label_118:
    printf("\n\n");
    D1 = 0; V = 0; A_var = 0; N = 0; M = 0;
    D1 = floor(9001.0 * gw_rnd() + 1000.0);
    
label_119:
    printf("SELECT YOUR OWN TERMINAL VELOCITY (YES OR NO)? ");
    input_str(A1_str);
label_120:
    if (strcmp(A1_str, "NO") == 0) goto label_128;
    if (strcmp(A1_str, "YES") != 0) {
        printf("YES OR NO? "); input_str(A1_str); goto label_120;
    }
label_123:
    printf("WHAT TERMINAL VELOCITY (MI/HR)? ");
    if (scanf("%lf", &V1) != 1) { flush_input(); goto label_123; }
    flush_input();
    V1 = V1 * (5280.0 / 3600.0);
    V = V1 + ((V1 * gw_rnd()) / 20.0) - ((V1 * gw_rnd()) / 20.0);
    goto label_135;
    
label_128:
    V1 = floor(1000.0 * gw_rnd());
    printf("OK.  TERMINAL VELOCITY =%gMI/HR\n", V1);
    V1 = V1 * (5280.0 / 3600.0);
    V = V1 + ((V1 * gw_rnd()) / 20.0) - ((V1 * gw_rnd()) / 20.0);

label_135:
    printf("WANT TO SELECT ACCELERATION DUE TO GRAVITY (YES OR NO)? ");
    input_str(B1_str);
label_140:
    if (strcmp(B1_str, "NO") == 0) goto label_150;
    if (strcmp(B1_str, "YES") != 0) {
        printf("YES OR NO? "); input_str(B1_str); goto label_140;
    }
label_143:
    printf("WHAT ACCELERATION (FT/SEC/SEC)? ");
    if (scanf("%lf", &A2) != 1) { flush_input(); goto label_143; }
    flush_input();
label_145:
    A_var = A2 + ((A2 * gw_rnd()) / 20.0) - ((A2 * gw_rnd()) / 20.0);
    goto label_205;

label_150:
    {
        int r = (int)floor(1.0 + (10.0 * gw_rnd()));
        if (r == 1) { printf("FINE. YOU'RE ON MERCURY. ACCELERATION=12.2 FT/SEC/SEC.\n"); goto label_161; }
        if (r == 2) { printf("ALL RIGHT. YOU'RE ON VENUS. ACCELERATION=28.3 FT/SEC/SEC.\n"); goto label_162; }
        if (r == 3) { printf("THEN YOU'RE ON EARTH. ACCELERATION=32.16 FT/SEC/SEC.\n"); goto label_163; }
        if (r == 4) { printf("FINE. YOU'RE ON THE MOON. ACCELERATION=5.15 FT/SEC/SEC.\n"); goto label_164; }
        if (r == 5) { printf("ALL RIGHT. YOU'RE ON MARS. ACCELERATION=12.5 FT/SEC/SEC.\n"); goto label_165; }
        if (r == 6) { printf("THEN YOU'RE ON JUPITER. ACCELERATION=85.2 FT/SEC/SEC.\n"); goto label_166; }
        if (r == 7) { printf("FINE. YOU'RE ON SATURN. ACCELERATION=37.6 FT/SEC/SEC.\n"); goto label_167; }
        if (r == 8) { printf("ALL RIGHT. YOU'RE ON URANUS. ACCELERATION=33.8 FT/SEC/SEC.\n"); goto label_168; }
        if (r == 9) { printf("THEN YOU'RE ON NEPTUNE. ACCELERATION=39.6 FT/SEC/SEC.\n"); goto label_169; }
        if (r == 10) { printf("FINE. YOU'RE ON THE SUN. ACCELERATION=896 FT/SEC/SEC.\n"); goto label_170; }
    }
label_161: A2 = 12.2; goto label_145;
label_162: A2 = 28.3; goto label_145;
label_163: A2 = 32.16; goto label_145;
label_164: A2 = 5.15; goto label_145;
label_165: A2 = 12.5; goto label_145;
label_166: A2 = 85.2; goto label_145;
label_167: A2 = 37.6; goto label_145;
label_168: A2 = 33.8; goto label_145;
label_169: A2 = 39.6; goto label_145;
label_170: A2 = 896.0; goto label_145;

label_205:
    printf("\n");
    printf("    ALTITUDE         =%gFT\n", D1);
    printf("    TERM. VELOCITY   =%gFT/SEC +/-5%%\n", V1);
    printf("    ACCELERATION     =%gFT/SEC/SEC +/-5%%\n", A2);
    printf("SET THE TIMER FOR YOUR FREEFALL.\n");
label_211:
    printf("HOW MANY SECONDS? ");
    if (scanf("%lf", &T) != 1) { flush_input(); goto label_211; }
    flush_input();
    
    printf("HERE WE GO.\n\n");
    printf("%-15s %s\n", "TIME (SEC)", "DIST TO FALL (FT)");
    printf("%-15s %s\n", "==========", "=================");
    
    for (I = 0; I <= T + 0.0001; I += (T / 8.0)) {
        if (I > V / A_var) goto label_400;
        D = D1 - ((A_var / 2.0) * I * I);
        if (D <= 0) goto label_1000;
        printf("%-15g %g\n", I, D);
    }
    goto label_500;

label_400:
    printf("TERMINAL VELOCITY REACHED AT T PLUS %g SECONDS.\n", V / A_var);
    // Continue from current I
    for (; I <= T + 0.0001; I += (T / 8.0)) {
        D = D1 - ((V * V / (2.0 * A_var)) + (V * (I - (V / A_var))));
        if (D <= 0) goto label_1010;
        printf("%-15g %g\n", I, D);
    }

label_500:
    printf("CHUTE OPEN\n");
    K = 0; K1 = 0;
label_540:
    for (J = 0; J <= 42; J++) {
        if (A_arr[J] == 0) goto label_620;
        K = K + 1;
        if (D >= A_arr[J]) goto label_600;
        K1 = K1 + 1;
label_600:;
    }
    goto label_540;
    
label_620:
    A_arr[J] = D;
    if (J > 2) goto label_650;
    printf("AMAZING!!! NOT BAD FOR YOUR ");
    if (J == 0) printf("1ST ");
    if (J == 1) printf("2ND ");
    if (J == 2) printf("3RD ");
    printf("SUCCESSFUL JUMP!!!\n");
    goto label_2000;

label_650:
    if (K - K1 <= 0.1 * K) goto label_700;
    if (K - K1 <= 0.25 * K) goto label_710;
    if (K - K1 <= 0.5 * K) goto label_720;
    if (K - K1 <= 0.75 * K) goto label_730;
    if (K - K1 <= 0.9 * K) goto label_740;
    goto label_750;

label_700:
    printf("WOW!  THAT'S SOME JUMPING.  OF THE %g SUCCESSFUL JUMPS\n", K);
    printf("BEFORE YOURS, ONLY %g OPENED THEIR CHUTES LOWER THAN\n", K - K1);
    printf("YOU DID.\n"); goto label_2000;
label_710:
    printf("PRETTY GOOD! %g SUCCESSFUL JUMPS PRECEDED YOURS AND ONLY\n", K);
    printf("%g OF THEM GOT LOWER THAN YOU DID BEFORE THEIR CHUTES\n", K - K1);
    printf("OPENED.\n"); goto label_2000;
label_720:
    printf("NOT BAD.  THERE HAVE BEEN %g SUCCESSFUL JUMPS BEFORE YOURS.\n", K);
    printf("YOU WERE BEATEN OUT BY %g OF THEM.\n", K - K1); goto label_2000;
label_730:
    printf("CONSERVATIVE, AREN'T YOU?  YOU RANKED ONLY %g IN THE\n", K - K1);
    printf("%g SUCCESSFUL JUMPS BEFORE YOURS.\n", K); goto label_2000;
label_740:
    printf("HUMPH!  DON'T YOU HAVE ANY SPORTING BLOOD?  THERE WERE\n");
    printf("%g SUCCESSFUL JUMPS BEFORE YOURS AND YOU CAME IN %g JUMPS\n", K, K1);
    printf("BETTER THAN THE WORST.  SHAPE UP!!!\n"); goto label_2000;
label_750:
    printf("HEY!  YOU PULLED THE RIP CORD MUCH TOO SOON.  %g SUCCESSFUL\n", K);
    printf("JUMPS BEFORE YOURS AND YOU CAME IN NUMBER %g!  GET WITH IT!\n", K - K1);
    goto label_2000;

label_1000:
    printf("%g SPLAT\n", sqrt(2.0 * D1 / A_var)); goto label_1005;
label_1010:
    printf("%g SPLAT\n", (V / A_var) + ((D1 - (V * V / (2.0 * A_var))) / V));
label_1005:
    {
        int r = (int)floor(1.0 + (10.0 * gw_rnd()));
        if (r == 1) { printf("REQUIESCAT IN PACE.\n"); goto label_1950; }
        if (r == 2) { printf("MAY THE ANGEL OF HEAVEN LEAD YOU INTO PARADISE.\n"); goto label_1950; }
        if (r == 3) { printf("REST IN PEACE.\n"); goto label_1950; }
        if (r == 4) { printf("SON-OF-A-GUN.\n"); goto label_1950; }
        if (r == 5) { printf("#$%%&&%%!$\n"); goto label_1950; } // escaped % as %%
        if (r == 6) { printf("A KICK IN THE PANTS IS A BOOST IF YOU'RE HEADED RIGHT.\n"); goto label_1950; }
        if (r == 7) { printf("HMMM. SHOULD HAVE PICKED A SHORTER TIME.\n"); goto label_1950; }
        if (r == 8) { printf("MUTTER. MUTTER. MUTTER.\n"); goto label_1950; }
        if (r == 9) { printf("PUSHING UP DAISIES.\n"); goto label_1950; }
        if (r == 10) { printf("EASY COME, EASY GO.\n"); goto label_1950; }
    }

label_1950:
    printf("I'LL GIVE YOU ANOTHER CHANCE.\n"); goto label_2000;

label_2000:
    printf("DO YOU WANT TO PLAY AGAIN? ");
    input_str(Z_str);
    if (strcmp(Z_str, "YES") == 0) goto label_118;
    if (strcmp(Z_str, "NO") == 0) goto label_2005_end;
    printf("YES OR NO\n"); goto label_2000;
label_2005:
    printf("PLEASE? ");
    input_str(Z_str);
    if (strcmp(Z_str, "YES") == 0) goto label_118;
    if (strcmp(Z_str, "NO") != 0) { printf("YES OR NO \n"); goto label_2005; }
label_2005_end:
    printf("SSSSSSSSSS.\n\n");
    return 0;
}
