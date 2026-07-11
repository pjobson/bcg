#include <stdio.h>
#include <math.h>
#include <string.h>
#include "compat.h"

/*
 * C17 translation of lunar.bas
 * 
 * This program simulates a lunar landing. The player must enter burn rates
 * to safely land the capsule.
 *
 * BASIC's GOSUB is replaced with C functions manipulating global state.
 * Global variables are used to mirror the implicit global scope in BASIC.
 * GOTO statements are mapped to C labels to perfectly preserve the 
 * mathematical control flow of the original physics loops.
 */

// Global variables mirroring BASIC state
double L_time, A_alt, V_vel, M_mass, N_empty, G_grav, Z_exhaust;
double K_burn, T_interval, S_step, I_alt_next, J_vel_next, Q_tmp, D_tmp, W_tmp;

// Subroutine 330: Update State
void gosub_330(void) {
    L_time = L_time + S_step;
    T_interval = T_interval - S_step;
    M_mass = M_mass - S_step * K_burn;
    A_alt = I_alt_next;
    V_vel = J_vel_next;
}

// Subroutine 420: Calculate Next State Using Taylor Series
void gosub_420(void) {
    double Q2, Q3, Q4, Q5;
    Q_tmp = S_step * K_burn / M_mass;
    
    Q2 = Q_tmp * Q_tmp;
    Q3 = Q2 * Q_tmp;
    Q4 = Q3 * Q_tmp;
    Q5 = Q4 * Q_tmp;
    
    J_vel_next = V_vel + G_grav * S_step + Z_exhaust * (-Q_tmp - Q2/2.0 - Q3/3.0 - Q4/4.0 - Q5/5.0);
    I_alt_next = A_alt - G_grav * S_step * S_step / 2.0 - V_vel * S_step + Z_exhaust * S_step * (Q_tmp/2.0 + Q2/6.0 + Q3/12.0 + Q4/20.0 + Q5/30.0);
}

int main(void) {
    char ans[16];

    printf("                                 LUNAR\n");
    printf("               CREATIVE COMPUTING MORRISTOWN, NEW JERSEY\n\n\n\n");
    printf("THIS IS A COMPUTER SIMULATION OF AN APOLLO LUNAR\n");
    printf("LANDING CAPSULE.\n\n\n");
    printf("THE ON-BOARD COMPUTER HAS FAILED (IT WAS MADE BY\n");
    printf("XEROX) SO YOU HAVE TO LAND THE CAPSULE MANUALLY.\n");

label_70:
    printf("\nSET BURN RATE OF RETRO ROCKETS TO ANY VALUE BETWEEN\n");
    printf("0 (FREE FALL) AND 200 (MAXIMUM BURN) POUNDS PER SECOND.\n");
    printf("SET NEW BURN RATE EVERY 10 SECONDS.\n\n");
    printf("CAPSULE WEIGHT 32,500 LBS; FUEL WEIGHT 16,500 LBS.\n\n\n\n");
    printf("GOOD LUCK\n");
    L_time = 0;
    printf("\nSEC\tMI + FT\tMPH\tLB FUEL\tBURN RATE\n\n");
    
    A_alt = 120.0; 
    V_vel = 1.0; 
    M_mass = 33000.0; 
    N_empty = 16500.0; 
    G_grav = 1E-03; 
    Z_exhaust = 1.8;

label_150:
    printf("%g\t%d %d\t%g\t%g\t? ", L_time, (int)A_alt, (int)(5280.0 * (A_alt - (int)A_alt)), 3600.0 * V_vel, M_mass - N_empty);
    if (scanf("%lf", &K_burn) != 1) return 0;
    T_interval = 10.0;

label_160:
    if (M_mass - N_empty < 1E-03) goto label_240;
    if (T_interval < 1E-03) goto label_150;
    S_step = T_interval;
    if (M_mass >= N_empty + S_step * K_burn) goto label_200;
    S_step = (M_mass - N_empty) / K_burn;

label_200:
    gosub_420();
    if (I_alt_next <= 0) goto label_340;
    if (V_vel <= 0) goto label_230;
    if (J_vel_next < 0) goto label_370;

label_230:
    gosub_330();
    goto label_160;

label_240:
    printf("FUEL OUT AT %g SECONDS\n", L_time);
    S_step = (-V_vel + sqrt(V_vel * V_vel + 2.0 * A_alt * G_grav)) / G_grav;
    V_vel = V_vel + G_grav * S_step;
    L_time = L_time + S_step;
    goto label_260; // explicitly proceed to next label

label_260:
    W_tmp = 3600.0 * V_vel;
    printf("ON MOON AT %g SECONDS - IMPACT VELOCITY %g MPH\n", L_time, W_tmp);
    if (W_tmp <= 1.2) {
        printf("PERFECT LANDING!\n");
        goto label_440;
    }
    if (W_tmp <= 10.0) {
        printf("GOOD LANDING (COULD BE BETTER)\n"); // Fixed OCR typo 'RE' -> 'BE'
        goto label_440;
    }
    if (W_tmp > 60.0) goto label_300;
    printf("CRAFT DAMAGE... YOU'RE STRANDED HERE UNTIL A RESCUE\n");
    printf("PARTY ARRIVES. HOPE YOU HAVE ENOUGH OXYGEN!\n");
    goto label_440;

label_300:
    printf("SORRY THERE WERE NO SURVIVORS. YOU BLEW IT!\n"); // Fixed OCR typos NERE/BLOW -> WERE/BLEW
    printf("IN FACT, YOU BLASTED A NEW LUNAR CRATER %g FEET DEEP!\n", W_tmp * 0.227);
    goto label_440;

label_340:
    if (S_step < 5E-03) goto label_260;
    D_tmp = V_vel + sqrt(V_vel * V_vel + 2.0 * A_alt * (G_grav - Z_exhaust * K_burn / M_mass));
    S_step = 2.0 * A_alt / D_tmp;
    gosub_420();
    gosub_330();
    goto label_340;

label_370:
    W_tmp = (1.0 - M_mass * G_grav / (Z_exhaust * K_burn)) / 2.0;
    S_step = M_mass * V_vel / (Z_exhaust * K_burn * (W_tmp + sqrt(W_tmp * W_tmp + V_vel / Z_exhaust))) + 0.05;
    gosub_420();
    if (I_alt_next <= 0) goto label_340;
    gosub_330();
    if (J_vel_next > 0) goto label_160;
    if (V_vel > 0) goto label_370;
    goto label_160;

label_440:
    printf("\n\n\nTRY AGAIN?? (Y/N): ");
    if (scanf("%15s", ans) == 1 && (ans[0] == 'N' || ans[0] == 'n')) {
        return 0;
    }
    goto label_70;
}
