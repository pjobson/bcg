// roulette.c
// A C17 translation of the GW-BASIC classic ROULETTE.
// Features string handling, loops, conditionals, and formatted output.

#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <ctype.h>
#include "compat.h"

// Define the standard roulette red numbers
int red_numbers[] = {1,3,5,7,9,12,14,16,18,19,21,23,25,27,30,32,34,36};

bool is_red(int n) {
    for (int i = 0; i < 18; i++) {
        if (n == red_numbers[i]) return true;
    }
    return false;
}

void flush_input() {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF);
}

int main(void) {
    gw_randomize();
    gw_cls();

    // Print header
    printf("                                ROULETTE\n");
    printf("               CREATIVE COMPUTING  MORRISTOWN, NEW JERSEY\n\n\n\n");
    
    char date_str[100] = {0};
    printf("ENTER THE CURRENT DATE (AS IN 'JANUARY 23, 1979') - ");
    if (fgets(date_str, sizeof(date_str), stdin)) {
        size_t len = strlen(date_str);
        if (len > 0 && date_str[len-1] == '\n') date_str[len-1] = '\0';
    }

    printf("WELCOME TO THE ROULETTE TABLE\n\n");
    printf("DO YOU WANT INSTRUCTIONS? ");
    
    char y_str[10];
    if (fgets(y_str, sizeof(y_str), stdin)) {
        if (toupper((unsigned char)y_str[0]) != 'N') {
            printf("\nTHIS IS THE BETTING LAYOUT\n");
            printf("  (*=RED)\n\n");
            printf(" 1*    2     3*\n");
            printf(" 4     5*    6 \n");
            printf(" 7*    8     9*\n");
            printf("10    11    12*\n");
            printf("---------------\n");
            printf("13    14*   15 \n");
            printf("16*   17    18*\n");
            printf("19*   20    21*\n");
            printf("22    23*   24 \n");
            printf("---------------\n");
            printf("25*   26    27*\n");
            printf("28    29    30*\n");
            printf("31    32*   33 \n");
            printf("34*   35    36*\n");
            printf("---------------\n");
            printf("    00    0    \n\n");
            printf("TYPES OF BETS\n\n");
            printf("THE NUMBERS 1 TO 36 SIGNIFY A STRAIGHT BET\n");
            printf("ON THAT NUMBER.\n");
            printf("THESE PAY OFF 35:1\n\n");
            printf("THE 2:1 BETS ARE:\n");
            printf(" 37) 1-12     40) FIRST COLUMN\n");
            printf(" 38) 13-24    41) SECOND COLUMN\n");
            printf(" 39) 25-36    42) THIRD COLUMN\n\n");
            printf("THE EVEN MONEY BETS ARE:\n");
            printf(" 43) 1-18     46) ODD\n");
            printf(" 44) 19-36    47) RED\n");
            printf(" 45) EVEN     48) BLACK\n\n");
            printf(" 49)0 AND 50)00 PAY OFF 35:1\n");
            printf(" NOTE: 0 AND 00 DO NOT COUNT UNDER ANY\n");
            printf("       BETS EXCEPT THEIR OWN.\n\n");
            printf("WHEN I ASK FOR EACH BET, TYPE THE NUMBER\n");
            printf("AND THE AMOUNT, SEPARATED BY A COMMA.\n");
            printf("FOR EXAMPLE: TO BET $500 ON BLACK, TYPE 48,500\n");
            printf("WHEN I ASK FOR A BET.\n\n");
            printf("THE MINIMUM BET IS $5, THE MAXIMUM IS $500.\n\n");
        }
    }

    int t[101] = {0}; // Bet types
    int b[101] = {0}; // Bet amounts
    int a[51] = {0};  // Duplicate check array
    
    int player = 1000;
    int dealer = 100000;
    
    while (1) {
        printf("HOW MANY BETS? ");
        int y = 0;
        if (scanf("%d", &y) != 1) {
            flush_input();
            continue;
        }
        if (y < 1) continue;
        
        // Reset duplicate checks
        memset(a, 0, sizeof(a));
        
        for (int c = 1; c <= y; c++) {
label_1680:
            printf("NUMBER %d? ", c);
            int x = 0, z = 0;
            if (scanf("%d,%d", &x, &z) != 2) {
                flush_input();
                goto label_1680;
            }
            
            b[c] = z;
            t[c] = x;
            
            if (x < 1 || x > 50) goto label_1680;
            if (z < 5 || z > 500) goto label_1680;
            
            if (a[x] != 0) {
                printf("YOU MADE THAT BET ONCE ALREADY,DUM-DUM\n");
                goto label_1680;
            }
            a[x] = 1;
        }
        
        printf("SPINNING\n\n\n");
        
        int s = 0;
        do {
            s = (int)(gw_rnd() * 100);
        } while (s == 0 || s > 38);
        
        if (s == 37) {
            printf("0\n");
        } else if (s == 38) {
            printf("00\n");
        } else {
            if (is_red(s)) {
                printf("%d RED\n", s);
            } else {
                printf("%d BLACK\n", s);
            }
        }
        printf("\n");
        
        for (int c = 1; c <= y; c++) {
            bool win = false;
            int payout = 0;
            int tc = t[c];
            
            if (tc < 37) {
                if (tc == s) { win = true; payout = 35; }
            } else if (tc == 37) {
                if (s >= 1 && s <= 12) { win = true; payout = 2; }
            } else if (tc == 38) {
                if (s >= 13 && s <= 24) { win = true; payout = 2; }
            } else if (tc == 39) {
                if (s >= 25 && s <= 36) { win = true; payout = 2; }
            } else if (tc == 40) {
                if (s < 37 && (s - 1) % 3 == 0) { win = true; payout = 2; }
            } else if (tc == 41) {
                if (s < 37 && (s - 2) % 3 == 0) { win = true; payout = 2; }
            } else if (tc == 42) {
                if (s < 37 && (s % 3) == 0) { win = true; payout = 2; }
            } else if (tc == 43) {
                if (s >= 1 && s <= 18) { win = true; payout = 1; }
            } else if (tc == 44) {
                if (s >= 19 && s <= 36) { win = true; payout = 1; }
            } else if (tc == 45) {
                if (s < 37 && s % 2 == 0) { win = true; payout = 1; }
            } else if (tc == 46) {
                if (s < 37 && s % 2 != 0) { win = true; payout = 1; }
            } else if (tc == 47) {
                if (s < 37 && is_red(s)) { win = true; payout = 1; }
            } else if (tc == 48) {
                if (s < 37 && !is_red(s)) { win = true; payout = 1; }
            } else if (tc == 49) {
                if (s == 37) { win = true; payout = 35; }
            } else if (tc == 50) {
                if (s == 38) { win = true; payout = 35; }
            }
            
            if (win) {
                printf("YOU WIN %d DOLLARS ON BET %d\n", b[c] * payout, c);
                dealer -= b[c] * payout;
                player += b[c] * payout;
            } else {
                printf("YOU LOSE %d DOLLARS ON BET %d\n", b[c], c);
                dealer += b[c];
                player -= b[c];
            }
        }
        
        printf("\nTOTALS:\tME\tYOU\n");
        printf("\t%d\t%d\n", dealer, player);
        
        if (player <= 0) {
            printf("OOPS! YOU JUST SPENT YOUR LAST DOLLAR!\n");
            printf("THANKS FOR YOUR MONEY.\n");
            printf("I'LL USE IT TO BUY A SOLID GOLD ROULETTE WHEEL\n\n");
            break;
        }
        if (dealer <= 0) {
            printf("YOU BROKE THE HOUSE!\n");
            player = 101000;
            goto make_check;
        }
        
        printf("AGAIN? ");
        flush_input(); // Clear anything lingering before reading again
        char again[10];
        if (fgets(again, sizeof(again), stdin)) {
            if (toupper((unsigned char)again[0]) == 'Y') {
                continue;
            } else {
                break;
            }
        } else {
            break;
        }
    }
    
    if (player >= 1) {
make_check:
        printf("TO WHOM SHALL I MAKE THE CHECK? ");
        char payee[100] = {0};
        if (fgets(payee, sizeof(payee), stdin)) {
            size_t len = strlen(payee);
            if (len > 0 && payee[len-1] == '\n') payee[len-1] = '\0';
        }
        
        printf("\n");
        for (int i=0; i<72; i++) printf("-");
        printf("\n");
        for(int i=0; i<49; i++) printf(" ");
        printf("CHECK NO. %d\n\n", (int)(gw_rnd()*100));
        
        for(int i=0; i<39; i++) printf(" ");
        printf("%s\n\n\n", date_str);
        
        printf("PAY TO THE ORDER OF-----%s-----$ %d\n\n\n", payee, player);
        
        for(int i=0; i<10; i++) printf(" ");
        printf("THE MEMORY BANK OF NEW YORK\n\n");
        
        for(int i=0; i<39; i++) printf(" ");
        printf("THE COMPUTER\n");
        
        for(int i=0; i<39; i++) printf(" ");
        printf("----------X-----\n\n");
        
        for (int i=0; i<62; i++) printf("-");
        printf("COME BACK SOON!\n");
    }
    
    return 0;
}
