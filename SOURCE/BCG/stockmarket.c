// stockmarket.c
// A C17 translation of the GW-BASIC classic STOCK MARKET.
// Teaches global state management and array transformations.

#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include "compat.h"

void flush_input(void) {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF);
}

// Global variables simulating the BASIC environment
double S[6], P[6], Z_arr[6], C_arr[6];
double X = 1;
double A;
double T5, X9, N1, N2, E1, E2, I1, I2, T8, Z4, Z5, Z6, T, C_cash, D;

void sub_830(void) {
    if (N1 <= 0) {
        I1 = floor(4.99 * gw_rnd() + 1.0);
        N1 = floor(4.99 * gw_rnd() + 1.0);
        E1 = 1;
    }
    if (N2 <= 0) {
        I2 = floor(4.99 * gw_rnd() + 1.0);
        N2 = floor(4.99 * gw_rnd() + 1.0);
        E2 = 1;
    }
    N1 = N1 - 1;
    N2 = N2 - 1;
    for (int I = 1; I <= 5; I++) {
        double X1 = gw_rnd();
        if (X1 <= 0.25) {
            X1 = 0.25;
        } else if (X1 <= 0.5) {
            X1 = 0.5;
        } else if (X1 <= 0.75) {
            X1 = 0.75;
        } else {
            X1 = 0.0;
        }
        
        double W3 = 0;
        if (E1 >= 1 && floor(I1 + 0.5) == floor(I + 0.5)) { W3 = 10; E1 = 0; }
        if (E2 >= 1 && floor(I2 + 0.5) == floor(I + 0.5)) { W3 = W3 - 10; E2 = 0; }
        
        C_arr[I] = floor(A * S[I]) + X1 + floor(3.0 - 6.0 * gw_rnd() + 0.5) + W3;
        C_arr[I] = floor(100.0 * C_arr[I] + 0.5) / 100.0;
        S[I] = S[I] + C_arr[I];
        if (S[I] <= 0) {
            C_arr[I] = 0; S[I] = 0;
        } else {
            S[I] = floor(100.0 * S[I] + 0.5) / 100.0;
        }
    }
    T8 = T8 - 1;
    if (T8 < 1) {
        T8 = floor(4.99 * gw_rnd() + 1.0);
        A = floor((gw_rnd() / 10.0) * 100.0 + 0.5) / 100.0;
        if (gw_rnd() <= 0.5) A = -A;
    }
}

int main(void) {
    gw_randomize();
    gw_cls();

    A = floor((gw_rnd() / 10.0) * 100.0 + 0.5) / 100.0;
    T5 = 0; X9 = 0; N1 = 0; N2 = 0; E1 = 0; E2 = 0;
    Z5 = 0; Z6 = 0; 

    // Header
    printf("                              STOCK MARKET\n");
    printf("               CREATIVE COMPUTING  MORRISTOWN, NEW JERSEY\n\n\n\n");
    
    printf("DO YOU WANT THE INSTRUCTIONS (YES-TYPE 1, NO-TYPE 0)? ");
    double z9 = 0;
    if (scanf("%lf", &z9) != 1) { flush_input(); z9 = 0; }
    printf("\n\n");
    
    if (z9 >= 1) {
        printf("THIS PROGRAM PLAYS THE STOCK MARKET.  YOU WILL BE GIVEN\n");
        printf("$10,000 AND MAY BUY OR SELL STOCKS.  THE STOCK PRICES WILL\n");
        printf("BE GENERATED RANDOMLY AND THEREFORE THIS MODEL DOES NOT\n");
        printf("REPRESENT EXACTLY WHAT HAPPENS ON THE EXCHANGE.  A TABLE\n");
        printf("OF AVAILABLE STOCKS, THEIR PRICES, AND THE NUMBER OF SHARES\n");
        printf("IN YOUR PORTFOLIO WILL BE PRINTED.  FOLLOWING THIS, THE\n");
        printf("INITIALS OF EACH STOCK WILL BE PRINTED WITH A QUESTION\n");
        printf("MARK.  HERE YOU INDICATE A TRANSACTION.  TO BUY A STOCK\n");
        printf("TYPE +NNN, TO SELL A STOCK TYPE -NNN, WHERE NNN IS THE\n");
        printf("NUMBER OF SHARES.  A BROKERAGE FEE OF 1%% WILL BE CHARGED\n");
        printf("ON ALL TRANSACTIONS.  NOTE THAT IF A STOCK'S VALUE DROPS\n");
        printf("TO ZERO IT MAY REBOUND TO A POSITIVE VALUE AGAIN.  YOU\n");
        printf("HAVE $10,000 TO INVEST.  USE INTEGERS FOR ALL YOUR INPUTS.\n");
        printf("(NOTE:  TO GET A 'FEEL' FOR THE MARKET RUN FOR AT LEAST\n");
        printf("10 DAYS)\n");
        printf("-----GOOD LUCK!-----\n");
    }

    S[1] = 100; S[2] = 85; S[3] = 150; S[4] = 140; S[5] = 110;
    T8 = floor(4.99 * gw_rnd() + 1.0);
    if (gw_rnd() > 0.5) A = -A;
    
    sub_830();
    
    for (int I = 1; I <= 5; I++) { P[I] = 0; Z_arr[I] = 0; }
    printf("\n\n");
    C_cash = 10000;
    
    printf("STOCK\t \tINITIALS\tPRICE/SHARE\n");
    printf("INT. BALLISTIC MISSILES\t  IBM\t%g\n", S[1]);
    printf("RED CROSS OF AMERICA\t  RCA\t%g\n", S[2]);
    printf("LICHTENSTEIN, BUMRAP & JOKE\t  LBJ\t%g\n", S[3]);
    printf("AMERICAN BANKRUPT CO.\t  ABC\t%g\n", S[4]);
    printf("CENSURED BOOKS STORE\t  CBS\t%g\n", S[5]);
    printf("\n");

label_360:
    Z4 = Z5; Z5 = 0; T = 0;
    for (int I = 1; I <= 5; I++) {
        Z5 += S[I];
        T += S[I] * P[I];
    }
    Z5 = floor(100.0 * (Z5 / 5.0) + 0.5) / 100.0;
    Z6 = floor((Z5 - Z4) * 100.0 + 0.5) / 100.0;
    D = T + C_cash;
    
    if (X9 > 0) {
        printf("NEW YORK STOCK EXCHANGE AVERAGE: %g NET CHANGE %g\n\n", Z5, Z6);
    } else {
        printf("NEW YORK STOCK EXCHANGE AVERAGE: %g\n\n", Z5);
    }
    
    T = floor(100.0 * T + 0.5) / 100.0;
    printf("TOTAL STOCK ASSETS ARE   $%g\n", T);
    C_cash = floor(100.0 * C_cash + 0.5) / 100.0;
    printf("TOTAL CASH ASSETS ARE    $%g\n", C_cash);
    D = floor(100.0 * D + 0.5) / 100.0;
    printf("TOTAL ASSETS ARE         $%g\n\n", D);
    
    if (X9 != 0) {
        printf("DO YOU WISH TO CONTINUE (YES-TYPE 1, NO-TYPE 0)? ");
        double q9 = 0;
        if (scanf("%lf", &q9) != 1) { flush_input(); q9 = 1; }
        if (q9 < 1) goto label_998;
    }

label_420:
    printf("WHAT IS YOUR TRANSACTION IN\n");
    printf("IBM? "); if (scanf("%lf", &Z_arr[1]) != 1) { flush_input(); Z_arr[1] = 0; }
    printf("RCA? "); if (scanf("%lf", &Z_arr[2]) != 1) { flush_input(); Z_arr[2] = 0; }
    printf("LBJ? "); if (scanf("%lf", &Z_arr[3]) != 1) { flush_input(); Z_arr[3] = 0; }
    printf("ABC? "); if (scanf("%lf", &Z_arr[4]) != 1) { flush_input(); Z_arr[4] = 0; }
    printf("CBS? "); if (scanf("%lf", &Z_arr[5]) != 1) { flush_input(); Z_arr[5] = 0; }
    printf("\n");
    
    double P5 = 0, S5 = 0;
    for (int I = 1; I <= 5; I++) {
        Z_arr[I] = floor(Z_arr[I] + 0.5);
        if (Z_arr[I] > 0) {
            P5 += Z_arr[I] * S[I];
        } else {
            S5 -= Z_arr[I] * S[I]; // Z_arr is negative, so S5 increases
            if (-Z_arr[I] > P[I]) {
                printf("YOU HAVE OVERSOLD A STOCK; TRY AGAIN.\n");
                goto label_420;
            }
        }
    }
    
    T5 = P5 + S5;
    double B5 = floor(0.01 * T5 * 100.0 + 0.5) / 100.0;
    double C5 = C_cash - P5 - B5 + S5;
    if (C5 < 0) {
        printf("YOU HAVE USED $%g MORE THAN YOU HAVE.\n", -C5);
        goto label_420;
    }
    C_cash = C5;
    
    for (int I = 1; I <= 5; I++) {
        P[I] = P[I] + Z_arr[I];
    }
    
    sub_830();
    
    printf("\n**********     END OF DAY'S TRADING     **********\n\n\n");
    if (X9 >= 1) {
        printf("STOCK\tPRICE/SHARE\tHOLDINGS\tVALUE\tNET PRICE CHANGE\n");
        printf("IBM\t%g\t%g\t%g\t%g\n", S[1], P[1], S[1]*P[1], C_arr[1]);
        printf("RCA\t%g\t%g\t%g\t%g\n", S[2], P[2], S[2]*P[2], C_arr[2]);
        printf("LBJ\t%g\t%g\t%g\t%g\n", S[3], P[3], S[3]*P[3], C_arr[3]);
        printf("ABC\t%g\t%g\t%g\t%g\n", S[4], P[4], S[4]*P[4], C_arr[4]);
        printf("CBS\t%g\t%g\t%g\t%g\n", S[5], P[5], S[5]*P[5], C_arr[5]);
    }
    X9 = 1;
    printf("\n\n");
    goto label_360;

label_998:
    printf("HOPE YOU HAD FUN!!\n");
    return 0;
}
