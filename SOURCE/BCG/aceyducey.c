// aceyducey.c
// A translation of the classic BASIC "ACEY DUCEY" to strict C17.
// In this game, you are dealt two cards and must bet if the third card 
// will fall numerically between the first two.
// We map BASIC's linear logic and GOTOs cleanly into C structures, 
// using labels for the few cases where it closely models the original flow loop.

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "compat.h"

// Helper function to print a card value.
// In BASIC, card values 11-14 are mapped to JACK, QUEEN, KING, ACE.
void print_card(int c) {
    if (c < 11) {
        printf("%d\n", c);
    } else if (c == 11) {
        printf("JACK\n");
    } else if (c == 12) {
        printf("QUEEN\n");
    } else if (c == 13) {
        printf("KING\n");
    } else if (c == 14) {
        printf("ACE\n");
    }
}

int main(void) {
    int q; // The player's cash
    int a, b, c; // The three cards
    int m; // The player's bet
    char reply[256];
    
    gw_randomize(); // Seed random number generator
    
    // 10 PRINT TAB(26);"ACEY DUCEY CARD GAME"
    printf("                          ACEY DUCEY CARD GAME\n");
    // 20 PRINT TAB(15);"CREATIVE COMPUTING  MORRISTOWN, NEW JERSEY"
    printf("               CREATIVE COMPUTING  MORRISTOWN, NEW JERSEY\n");
    printf("\n\n");
    
    // 30 PRINT"ACEY-DUCEY IS PLAYED IN THE FOLLOWING MANNER "
    printf("ACEY-DUCEY IS PLAYED IN THE FOLLOWING MANNER \n");
    // 40 PRINT"THE DEALER (COMPUTER) DEALS TWO CARDS FACE UP"
    printf("THE DEALER (COMPUTER) DEALS TWO CARDS FACE UP\n");
    // 50 PRINT"YOU HAVE AN OPTION TO BET OR NOT BET DEPENDING"
    printf("YOU HAVE AN OPTION TO BET OR NOT BET DEPENDING\n");
    // 60 PRINT"ON WHETHER OR NOT YOU FEEL THE CARD WILL HAVE"
    printf("ON WHETHER OR NOT YOU FEEL THE CARD WILL HAVE\n");
    // 70 PRINT"A VALUE BETWEEN THE FIRST TWO."
    printf("A VALUE BETWEEN THE FIRST TWO.\n");
    // 80 PRINT"IF YOU DO NOT WANT TO BET, INPUT A 0"
    printf("IF YOU DO NOT WANT TO BET, INPUT A 0\n");

restart_game:
    // 100 N=100 (Unused variable in original)
    // 110 Q=100
    q = 100;
    
new_hand:
    // 120 PRINT "YOU NOW HAVE";Q;"DOLLARS."
    printf("YOU NOW HAVE %d DOLLARS.\n\n", q);
    
deal_cards:
    // 260 PRINT"HERE ARE YOUR NEXT TWO CARDS: "
    printf("HERE ARE YOUR NEXT TWO CARDS: \n");
    
    // 270 A=INT(14*RND(1))+2 ... 290 IF A>14 THEN 270
    do {
        a = (int)(14.0f * gw_rnd()) + 2;
    } while (a < 2 || a > 14);
    
    // 300 B=INT(14*RND(1))+2 ... 320 IF B>14 THEN 300
    do {
        b = (int)(14.0f * gw_rnd()) + 2;
    } while (b < 2 || b > 14);
    
    // 330 IF A>=B THEN 270
    if (a >= b) {
        goto deal_cards;
    }
    
    // 350-480 PRINT A
    print_card(a);
    
    // 500-630 PRINT B
    print_card(b);
    printf("\n\n");
    
ask_bet:
    // 660 INPUT"WHAT IS YOUR BET";M
    printf("WHAT IS YOUR BET? ");
    if (scanf("%d", &m) != 1) {
        // Clear bad input
        while (getchar() != '\n');
        m = 0;
    }
    
    // 670 IF M<>0 THEN 680
    if (m == 0) {
        // 675 PRINT"CHICKEN!!"
        printf("CHICKEN!!\n\n");
        // 677 GOTO 260
        goto deal_cards;
    }
    
    // 680 IF M<=Q THEN 730
    if (m > q) {
        // 690 PRINT"SORRY, MY FRIEND, BUT YOU BET TOO MUCH."
        printf("SORRY, MY FRIEND, BUT YOU BET TOO MUCH.\n");
        // 700 PRINT"YOU HAVE ONLY ";Q;" DOLLARS TO BET."
        printf("YOU HAVE ONLY %d DOLLARS TO BET.\n", q);
        // 710 GOTO 650
        printf("\n\n");
        goto ask_bet;
    }
    
    // 730 C=INT(14*RND(1))+2
    do {
        c = (int)(14.0f * gw_rnd()) + 2;
    } while (c < 2 || c > 14);
    
    // 760-890 PRINT C
    print_card(c);
    printf("\n");
    
    // 910 IF C>A THEN 930
    // 920 GOTO 970
    // 930 IF C>=B THEN 970
    // So if C > A and C < B, player wins.
    if (c > a && c < b) {
        // 950 PRINT"YOU WIN!!!"
        printf("YOU WIN!!!\n");
        // 210 Q=Q+M
        q = q + m;
        // 220 GOTO 120
        goto new_hand;
    } else {
        // 970 PRINT"SORRY, YOU LOSE"
        printf("SORRY, YOU LOSE\n");
        // 980 IF M<Q THEN 240
        if (m < q) {
            // 240 Q=Q-M
            q = q - m;
            // 250 GOTO 120
            goto new_hand;
        }
        
        // 1000 PRINT
        printf("\n\n");
        // 1010 PRINT"SORRY, FRIEND, BUT YOU BLEW YOUR WAD."
        printf("SORRY, FRIEND, BUT YOU BLEW YOUR WAD.\n\n\n");
        
        // 1020 INPUT"TRY AGAIN (YES OR NO)";A$
        printf("TRY AGAIN (YES OR NO)? ");
        scanf("%255s", reply);
        printf("\n\n");
        
        // 1030 IF A$="YES" THEN 110
        if (strcmp(reply, "YES") == 0 || strcmp(reply, "yes") == 0 || strcmp(reply, "Y") == 0 || strcmp(reply, "y") == 0) {
            goto restart_game;
        }
        
        // 1040 PRINT"O.K., HOPE YOU HAD FUN!"
        printf("O.K., HOPE YOU HAD FUN!\n");
        // 1050 END
        return 0;
    }
}
