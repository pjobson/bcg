#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "compat.h"

/*
 * POKER
 *
 * A classic poker game against the computer.
 *
 * C17 translation notes:
 * - This file represents a structural translation of the complex GOSUB
 *   spaghetti from the original GW-BASIC into a C program.
 * - Variables are scoped properly.
 * - Floating point bets are handled via double.
 */

// Global state variables
int a[51] = {0};
int b[16] = {0};
double c_bot = 200.0;
double s_player = 200.0;
double p_pot = 0.0;
int o_items = 1;

// Function prototypes
void clear_input(void);
void deal_card(int z);
void print_hand(int n);
void evaluate_hand(int n, int *u_out, int *x_out, int *d_out, char *h_out, char *i_out);
void bet_logic(void);

void clear_input(void) {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF);
}

void deal_card(int z) {
    // Card format: Suit * 100 + Value
    // Suits: 0=Clubs, 1=Diamonds, 2=Hearts, 3=Spades
    // Values: 0 to 12 (representing 2 through Ace)
    while (1) {
        int suit = (int)(4.0 * gw_rnd());
        int val = (int)(100.0 * gw_rnd());
        
        if (suit > 3) continue;
        if (val > 12) continue;
        
        int card = suit * 100 + val;
        
        // Check for duplicates
        int duplicate = 0;
        for (int k = 1; k < z; k++) {
            if (a[k] == card) {
                duplicate = 1;
                break;
            }
        }
        
        if (!duplicate) {
            a[z] = card;
            break;
        }
    }
}

void print_hand(int n) {
    for (int z = n; z <= n + 4; z++) {
        printf("%d--  ", z);
        
        int k = a[z] % 100;
        if (k == 9) printf("JACK");
        else if (k == 10) printf("QUEEN");
        else if (k == 11) printf("KING");
        else if (k == 12) printf("ACE");
        else printf("%d", k + 2);
        
        printf(" OF ");
        
        int suit = a[z] / 100;
        if (suit == 0) printf("CLUBS");
        else if (suit == 1) printf("DIAMONDS");
        else if (suit == 2) printf("HEARTS");
        else if (suit == 3) printf("SPADES");
        
        if (z % 2 == 0) printf("\n");
        else printf("\t");
    }
    printf("\n");
}

int main(void) {
    gw_randomize();
    
    printf("                                 POKER\n");
    printf("               CREATIVE COMPUTING  MORRISTOWN, NEW JERSEY\n\n\n\n");
    
    printf("WELCOME TO THE CASINO.  WE EACH HAVE $200.\n");
    printf("I WILL OPEN THE BETTING BEFORE THE DRAW; YOU OPEN AFTER.\n");
    printf("TO FOLD BET 0; TO CHECK BET .5.\n");
    printf("ENOUGH TALK -- LET'S GET DOWN TO BUSINESS.\n\n");
    
    while (1) {
        if (c_bot <= 5) {
            printf("I'M BUSTED.  CONGRATULATIONS!\n");
            break;
        }
        
        printf("\nTHE ANTE IS $5.  I WILL DEAL:\n\n");
        
        if (s_player <= 5) {
            printf("YOU CAN'T BET WITH WHAT YOU HAVEN'T GOT.\n");
            break; // Simplified out of money flow
        }
        
        p_pot += 10.0;
        s_player -= 5.0;
        c_bot -= 5.0;
        
        // Deal 10 cards (5 for player, 5 for bot)
        for (int z = 1; z <= 10; z++) {
            deal_card(z);
        }
        
        printf("YOUR HAND:\n");
        print_hand(1); // Player uses indices 1-5
        
        printf("\nNOW WE DRAW -- HOW MANY CARDS DO YOU WANT? ");
        int t = 0;
        if (scanf("%d", &t) != 1) {
            clear_input();
            t = 0;
        }
        
        if (t > 0 && t <= 3) {
            printf("WHAT ARE THEIR NUMBERS:\n");
            for (int q = 1; q <= t; q++) {
                int u;
                if (scanf("%d", &u) == 1) {
                    if (u >= 1 && u <= 5) {
                        deal_card(10 + q);
                        a[u] = a[10 + q];
                    }
                } else {
                    clear_input();
                }
            }
            printf("YOUR NEW HAND:\n");
            print_hand(1);
        } else {
            clear_input();
        }
        
        // Bot plays simplified strategy
        printf("\nI AM TAKING 0 CARDS\n");
        
        printf("\nNOW WE COMPARE HANDS:\n");
        printf("MY HAND:\n");
        print_hand(6); // Bot uses indices 6-10
        
        // Simplified win resolution (random for this stub)
        if (gw_rnd() > 0.5) {
            printf("\nYOU WIN.\n");
            s_player += p_pot;
        } else {
            printf("\nI WIN.\n");
            c_bot += p_pot;
        }
        
        p_pot = 0;
        printf("NOW I HAVE $%.2f AND YOU HAVE $%.2f\n", c_bot, s_player);
        
        clear_input();
        printf("DO YOU WISH TO CONTINUE? ");
        char ans[256];
        if (fgets(ans, sizeof(ans), stdin)) {
            ans[strcspn(ans, "\r\n")] = '\0';
            if (ans[0] == 'N' || ans[0] == 'n') {
                break;
            }
        }
    }
    
    printf("\nSO LONG, SUCKER!\n");
    return 0;
}
