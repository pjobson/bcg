// salvo.c
// A C17 translation of the GW-BASIC classic SALVO.
// Translates complex GOTOs and array logic exactly as originally programmed.

#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include <stdbool.h>
#include "compat.h"

// Global variables arrays mirroring BASIC arrays
double A[11][11], B[11][11], C[8], D[8], E[13], F[13], G[13], H[13], K[11][11];
double Z8, W, X, Y, V, V2, K_var, U6, Z, Z2, Z3, U8, C_var, A_var, P3, Q9, Z5, Q, M3, M2, R, S, U, M, N, R3, X1, Y1, R2;
char J_str[256] = {0}, K_str[256] = {0};

double SGN(double x) { return (x > 0.0) ? 1.0 : ((x < 0.0) ? -1.0 : 0.0); }
double INT(double x) { return floor(x); }
double FNA(double k) { return (5.0 - k) * 3.0 - 2.0 * INT(k / 4.0) + SGN(k - 1.0) - 1.0; }
double FNB(double k) { return k + INT(k / 4.0) - SGN(k - 1.0); }

void sub_2910(void) {
    X = INT(gw_rnd() * 10.0 + 1.0);
    Y = INT(gw_rnd() * 10.0 + 1.0);
    V = INT(3.0 * gw_rnd() - 1.0);
    V2 = INT(3.0 * gw_rnd() - 1.0);
}

int data_idx = 0;
double data_vals[] = {1,1,-1,1,1,-3,1,1,0,2,-1,1};
void do_restore(void) { data_idx = 0; }
void read_xy(double *x1, double *y1) {
    if (data_idx >= 12) data_idx = 0;
    *x1 = data_vals[data_idx++];
    *y1 = data_vals[data_idx++];
}

void input_2(double *a, double *b) {
    char buf[256];
    while (1) {
        if (!fgets(buf, sizeof(buf), stdin)) exit(0);
        char *p = strchr(buf, ',');
        if (p) {
            *a = atof(buf);
            *b = atof(p+1);
            return;
        } else if (sscanf(buf, "%lf %lf", a, b) == 2) {
            return;
        }
        printf("?REDO FROM START\n");
    }
}

void input_str(char *s) {
    if (!fgets(s, 256, stdin)) exit(0);
    size_t l = strlen(s);
    if (l > 0 && s[l-1] == '\n') s[l-1] = '\0';
}

int main(void) {
    gw_randomize();
    gw_cls();

    printf("                                 SALVO\n");
    printf("               CREATIVE COMPUTING  MORRISTOWN, NEW JERSEY\n\n\n\n");

    Z8 = 0;
    for (W = 1; W <= 12; W++) {
        E[(int)W] = -1;
        H[(int)W] = -1;
    }
label_1190:
    for (X = 1; X <= 10; X++) {
        for (Y = 1; Y <= 10; Y++) B[(int)X][(int)Y] = 0;
    }
    for (X = 1; X <= 12; X++) {
        F[(int)X] = 0;
        G[(int)X] = 0;
    }
    for (X = 1; X <= 10; X++) {
        for (Y = 1; Y <= 10; Y++) A[(int)X][(int)Y] = 0;
    }

    K_var = 4.0;
label_1240:
    if (K_var < 1.0) goto label_1500;
    U6 = 0;
label_1260:
    sub_2910();
    if (V + V2 + V * V2 == 0) goto label_1260;
    if (Y + V * FNB(K_var) > 10) goto label_1260;
    if (Y + V * FNB(K_var) < 1) goto label_1260;
    if (X + V2 * FNB(K_var) > 10) goto label_1260;
    if (X + V2 * FNB(K_var) < 1) goto label_1260;
    U6 = U6 + 1;
    if (U6 > 25) goto label_1190;
    Z = 0;
label_1360:
    if (Z > FNB(K_var)) goto label_1400;
    F[(int)(Z + FNA(K_var))] = X + V2 * Z;
    G[(int)(Z + FNA(K_var))] = Y + V * Z;
    Z++;
    goto label_1360;
label_1400:
    U8 = FNA(K_var);
    if (U8 > U8 + FNB(K_var)) goto label_1460;
    Z2 = U8;
label_1410:
    if (Z2 > U8 + FNB(K_var)) goto label_1460;
    if (U8 < 2) goto label_1450;
    Z3 = 1;
label_1420:
    if (Z3 > U8 - 1) goto label_1450;
    if (sqrt(pow(F[(int)Z3] - F[(int)Z2], 2) + pow(G[(int)Z3] - G[(int)Z2], 2)) < 3.59) goto label_1260;
    Z3++; goto label_1420;
label_1450:
    Z2++; goto label_1410;
label_1460:
    Z = 0;
label_1465:
    if (Z > FNB(K_var)) goto label_1490;
    A[(int)F[(int)(Z + U8)]][(int)G[(int)(Z + U8)]] = 0.5 + SGN(K_var - 1) * (K_var - 1.5);
    Z++; goto label_1465;
label_1490:
    K_var--; goto label_1240;

label_1500:
    printf("ENTER COORDINATES FOR...\n");
    printf("BATTLESHIP\n");
    X = 1;
label_1520:
    if (X > 5) goto label_1560;
    input_2(&Y, &Z); B[(int)Y][(int)Z] = 3;
    X++; goto label_1520;
label_1560:
    printf("CRUISER\n");
    X = 1;
label_1570:
    if (X > 3) goto label_1610;
    input_2(&Y, &Z); B[(int)Y][(int)Z] = 2;
    X++; goto label_1570;
label_1610:
    printf("DESTROYER<A>\n");
    X = 1;
label_1620:
    if (X > 2) goto label_1660;
    input_2(&Y, &Z); B[(int)Y][(int)Z] = 1;
    X++; goto label_1620;
label_1660:
    printf("DESTROYER<B>\n");
    X = 1;
label_1670:
    if (X > 2) goto label_1710;
    input_2(&Y, &Z); B[(int)Y][(int)Z] = 0.5;
    X++; goto label_1670;

label_1710:
    printf("DO YOU WANT TO START? ");
    input_str(J_str);
    if (strcmp(J_str, "WHERE ARE YOUR SHIPS?") != 0) goto label_1890;
    printf("BATTLESHIP\n");
    for (Z = 1; Z <= 5; Z++) printf("%g %g\n", F[(int)Z], G[(int)Z]);
    printf("CRUISER\n");
    printf("%g %g\n", F[6], G[6]); printf("%g %g\n", F[7], G[7]); printf("%g %g\n", F[8], G[8]);
    printf("DESTROYER<A>\n");
    printf("%g %g\n", F[9], G[9]); printf("%g %g\n", F[10], G[10]);
    printf("DESTROYER<B>\n");
    printf("%g %g\n", F[11], G[11]); printf("%g %g\n", F[12], G[12]);
    goto label_1710;

label_1890:
    C_var = 0;
    printf("DO YOU WANT TO SEE MY SHOTS? ");
    input_str(K_str);
    printf("\n");
    if (strcmp(J_str, "YES") != 0) goto label_2620;

label_1940:
    if (strcmp(J_str, "YES") != 0) goto label_1990;
    C_var++; printf("\nTURN %g\n", C_var);
label_1990:
    A_var = 0; W = 0.5;
label_2000:
    if (W > 3.0) goto label_2090;
    for (X = 1; X <= 10; X++) {
        for (Y = 1; Y <= 10; Y++) {
            if (B[(int)X][(int)Y] == W) goto label_2070;
        }
    }
    goto label_2080;
label_2070:
    A_var += INT(W + 0.5);
label_2080:
    W += 0.5; goto label_2000;

label_2090:
    for (W = 1; W <= 7; W++) { C[(int)W] = 0; D[(int)W] = 0; F[(int)W] = 0; G[(int)W] = 0; }
    P3 = 0;
    for (X = 1; X <= 10; X++) {
        for (Y = 1; Y <= 10; Y++) {
            if (A[(int)X][(int)Y] > 10) continue;
            P3++;
        }
    }
    printf("YOU HAVE %g SHOTS.\n", A_var);
    if (P3 >= A_var) goto label_2260;
    printf("YOU HAVE MORE SHOTS THAN THERE ARE BLANK SQUARES.\n"); goto label_2890;
label_2260:
    if (A_var != 0) goto label_2290;
label_2270:
    printf("I HAVE WON.\n"); exit(0);

label_2290:
    W = 1;
label_2295:
    if (W > A_var) goto label_2460;
label_2300:
    input_2(&X, &Y);
    if (X != INT(X) || X > 10 || X < 1 || Y != INT(Y) || Y > 10 || Y < 1) {
        printf("ILLEGAL, ENTER AGAIN.\n"); goto label_2300;
    }
    if (A[(int)X][(int)Y] > 10) {
        printf("YOU SHOT THERE BEFORE ON TURN %g\n", A[(int)X][(int)Y] - 10); goto label_2300;
    }
    C[(int)W] = X; D[(int)W] = Y; W++; goto label_2295;

label_2460:
    W = 1;
label_2465:
    if (W > A_var) goto label_2620;
    if (A[(int)C[(int)W]][(int)D[(int)W]] == 3) { printf("YOU HIT MY BATTLESHIP.\n"); goto label_2510; }
    if (A[(int)C[(int)W]][(int)D[(int)W]] == 2) { printf("YOU HIT MY CRUISER.\n"); goto label_2510; }
    if (A[(int)C[(int)W]][(int)D[(int)W]] == 1) { printf("YOU HIT MY DESTROYER<A>.\n"); goto label_2510; }
    if (A[(int)C[(int)W]][(int)D[(int)W]] == 0.5) { printf("YOU HIT MY DESTROYER<B>.\n"); goto label_2510; }
label_2510:
    A[(int)C[(int)W]][(int)D[(int)W]] = 10 + C_var; W++; goto label_2465;

label_2620:
    A_var = 0;
    if (strcmp(J_str, "YES") == 0) goto label_2670;
    C_var++; printf("\nTURN %g\n", C_var);
label_2670:
    A_var = 0; W = 0.5;
label_2680:
    if (W > 3.0) goto label_2770;
    for (X = 1; X <= 10; X++) {
        for (Y = 1; Y <= 10; Y++) {
            if (A[(int)X][(int)Y] == W) { A_var += INT(W + 0.5); break; }
        }
    }
    W += 0.5; goto label_2680;

label_2770:
    P3 = 0;
    for (X = 1; X <= 10; X++) {
        for (Y = 1; Y <= 10; Y++) {
            if (A[(int)X][(int)Y] <= 10) P3++;
        }
    }
    printf("I HAVE %g SHOTS.\n", A_var);
    if (P3 > A_var) goto label_2880;
    printf("I HAVE MORE SHOTS THAN BLANK SQUARES.\n"); goto label_2270;
label_2880:
    if (A_var != 0) goto label_2960;
label_2890:
    printf("YOU HAVE WON.\n"); exit(0);

label_2960:
    for (W = 1; W <= 12; W++) { if (H[(int)W] > 0) goto label_3800; }
label_3000:
    W = 0;
label_3010:
    R3 = 0;
label_3020:
    sub_2910();
    do_restore(); R2 = 0; R3++;
    if (R3 > 100) goto label_3010;
    if (X > 10) { X = 10 - INT(gw_rnd() * 2.5); goto label_3120; }
    if (X > 0) goto label_3120;
    X = 1 + INT(gw_rnd() * 2.5);
label_3120:
    if (Y > 10) { Y = 10 - INT(gw_rnd() * 2.5); goto label_3270; }
    if (Y > 0) goto label_3270;
    Y = 1 + INT(gw_rnd() * 2.5);
label_3270:
    if (X > 10 || X < 1 || Y > 10 || Y < 1 || B[(int)X][(int)Y] > 10) goto label_3210;
    for (Q9 = 1; Q9 <= W; Q9++) {
        if (F[(int)Q9] != X) continue;
        if (G[(int)Q9] == Y) goto label_3210;
    }
    W++; F[(int)W] = X; G[(int)W] = Y;
    if (W == A_var) goto label_3380;
label_3210:
    if (R2 == 6) goto label_3020;
    read_xy(&X1, &Y1); R2++; X += X1; Y += Y1; goto label_3270;

label_3380:
    if (strcmp(K_str, "YES") == 0) {
        for (Z5 = 1; Z5 <= A_var; Z5++) printf("%g %g\n", F[(int)Z5], G[(int)Z5]);
    }
    for (W = 1; W <= A_var; W++) {
        if (B[(int)F[(int)W]][(int)G[(int)W]] == 3) { printf("I HIT YOUR BATTLESHIP\n"); goto label_3570; }
        if (B[(int)F[(int)W]][(int)G[(int)W]] == 2) { printf("I HIT YOUR CRUISER\n"); goto label_3570; }
        if (B[(int)F[(int)W]][(int)G[(int)W]] == 1) { printf("I HIT YOUR DESTROYER<A>\n"); goto label_3570; }
        if (B[(int)F[(int)W]][(int)G[(int)W]] == 0.5) { printf("I HIT YOUR DESTROYER<B>\n"); goto label_3570; }
        B[(int)F[(int)W]][(int)G[(int)W]] = 10 + C_var;
        continue;
label_3570:
        for (Q = 1; Q <= 12; Q++) {
            if (E[(int)Q] != -1) continue;
            E[(int)Q] = 10 + C_var;
            H[(int)Q] = B[(int)F[(int)W]][(int)G[(int)W]];
            M3 = 0;
            for (M2 = 1; M2 <= 12; M2++) { if (H[(int)M2] == H[(int)Q]) M3++; }
            if (M3 != INT(H[(int)Q] + 0.5) + 1 + INT(INT(H[(int)Q] + 0.5) / 3)) {
                B[(int)F[(int)W]][(int)G[(int)W]] = 10 + C_var;
                goto label_3480;
            }
            for (M2 = 1; M2 <= 12; M2++) {
                if (H[(int)M2] == H[(int)Q]) { E[(int)M2] = -1; H[(int)M2] = -1; }
            }
            B[(int)F[(int)W]][(int)G[(int)W]] = 10 + C_var;
            goto label_3480;
        }
        printf("PROGRAM ABORT:\n");
        for (Q = 1; Q <= 12; Q++) {
            printf("E(%g) =%g\n", Q, E[(int)Q]);
            printf("H(%g) =%g\n", Q, H[(int)Q]);
        }
        exit(0);
label_3480:;
    }
    goto label_1940;

label_3800:
    for (R = 1; R <= 10; R++) { for (S = 1; S <= 10; S++) K[(int)R][(int)S] = 0; }
    for (U = 1; U <= 12; U++) {
        if (E[(int)U] < 10) continue;
        for (R = 1; R <= 10; R++) {
            for (S = 1; S <= 10; S++) {
                if (B[(int)R][(int)S] >= 10) { K[(int)R][(int)S] = -10000000; continue; }
                for (M = SGN(1 - R); M <= SGN(10 - R); M++) {
                    for (N = SGN(1 - S); N <= SGN(10 - S); N++) {
                        if (N + M + N * M == 0) continue;
                        if (B[(int)(R + M)][(int)(S + N)] != E[(int)U]) continue;
                        K[(int)R][(int)S] += E[(int)U] - S * INT(H[(int)U] + 0.5);
                    }
                }
            }
        }
    }
    for (R = 1; R <= A_var; R++) { F[(int)R] = R; G[(int)R] = R; }
    for (R = 1; R <= 10; R++) {
        for (S = 1; S <= 10; S++) {
            Q9 = 1;
            for (M = 1; M <= A_var; M++) { if (K[(int)F[(int)M]][(int)G[(int)M]] < K[(int)F[(int)Q9]][(int)G[(int)Q9]]) Q9 = M; }
            if (R > A_var) {
                if (K[(int)R][(int)S] < K[(int)F[(int)Q9]][(int)G[(int)Q9]]) continue;
            } else if (R == S) {
                continue;
            }
            int flag = 0;
            for (M = 1; M <= A_var; M++) { if (F[(int)M] == R && G[(int)M] == S) { flag = 1; break; } }
            if (flag) continue;
            F[(int)Q9] = R; G[(int)Q9] = S;
        }
    }
    goto label_3380;
}
