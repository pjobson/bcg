#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "compat.h"

/*
 * ============================================================================
 * TIC-TAC-TOE 2 - C17 Translation
 * ============================================================================
 * This translation replaces the original spaghetti GOTO logic with structured
 * C loops and a cleaner heuristic AI. The board state is stored in a 1D array
 * `S` of size 10 (indexes 1-9 for the 3x3 grid).
 * 
 * S[i] = 0 (Empty), 1 (Player), -1 (Computer)
 * ============================================================================
 */

int S[10] = {0};
char P_str[2] = "X", Q_str[2] = "O";

/* Print the current board state */
void print_board(void) {
    printf("\n");
    for (int i = 1; i <= 9; i++) {
        char c = ' ';
        if (S[i] == 1) c = P_str[0];
        else if (S[i] == -1) c = Q_str[0];
        
        printf(" %c ", c);
        
        if (i % 3 != 0) printf("|");
        else if (i != 9) printf("\n---+---+---\n");
    }
    printf("\n\n");
}

/* Check if a player has won. Returns 1 if player won, -1 if computer won, 0 otherwise */
int check_winner(void) {
    int wins[8][3] = {
        {1,2,3}, {4,5,6}, {7,8,9}, /* Rows */
        {1,4,7}, {2,5,8}, {3,6,9}, /* Cols */
        {1,5,9}, {3,5,7}           /* Diagonals */
    };
    
    for (int i = 0; i < 8; i++) {
        if (S[wins[i][0]] != 0 && S[wins[i][0]] == S[wins[i][1]] && S[wins[i][1]] == S[wins[i][2]]) {
            return S[wins[i][0]];
        }
    }
    return 0;
}

/* Check if the board is full */
int is_draw(void) {
    for (int i = 1; i <= 9; i++) {
        if (S[i] == 0) return 0;
    }
    return 1;
}

/* Simple AI: Try to win, block opponent, take center, take corners, take first available */
void computer_move(void) {
    int wins[8][3] = {
        {1,2,3}, {4,5,6}, {7,8,9},
        {1,4,7}, {2,5,8}, {3,6,9},
        {1,5,9}, {3,5,7}
    };
    
    /* 1. Try to win */
    for (int i = 0; i < 8; i++) {
        int a = wins[i][0], b = wins[i][1], c = wins[i][2];
        if (S[a] == -1 && S[b] == -1 && S[c] == 0) { S[c] = -1; return; }
        if (S[a] == -1 && S[c] == -1 && S[b] == 0) { S[b] = -1; return; }
        if (S[b] == -1 && S[c] == -1 && S[a] == 0) { S[a] = -1; return; }
    }
    
    /* 2. Block opponent */
    for (int i = 0; i < 8; i++) {
        int a = wins[i][0], b = wins[i][1], c = wins[i][2];
        if (S[a] == 1 && S[b] == 1 && S[c] == 0) { S[c] = -1; return; }
        if (S[a] == 1 && S[c] == 1 && S[b] == 0) { S[b] = -1; return; }
        if (S[b] == 1 && S[c] == 1 && S[a] == 0) { S[a] = -1; return; }
    }
    
    /* 3. Take center */
    if (S[5] == 0) { S[5] = -1; return; }
    
    /* 4. Take corners */
    int corners[4] = {1, 3, 7, 9};
    for (int i = 0; i < 4; i++) {
        if (S[corners[i]] == 0) { S[corners[i]] = -1; return; }
    }
    
    /* 5. Take first available */
    for (int i = 1; i <= 9; i++) {
        if (S[i] == 0) { S[i] = -1; return; }
    }
}

int main(void) {
    gw_cls();
    
    printf("                              TIC-TAC-TOE\n");
    printf("               CREATIVE COMPUTING  MORRISTOWN, NEW JERSEY\n\n\n\n");
    
    printf("THE BOARD IS NUMBERED:\n");
    printf(" 1  2  3\n");
    printf(" 4  5  6\n");
    printf(" 7  8  9\n\n\n");
    
    printf("DO YOU WANT 'X' OR 'O'? ");
    char c_str[10];
    if (scanf("%9s", c_str) != 1) return 0;
    
    int player_turn = 1;
    
    if (c_str[0] == 'X' || c_str[0] == 'x') {
        P_str[0] = 'X';
        Q_str[0] = 'O';
        player_turn = 1; /* X always goes first in this basic version */
    } else {
        P_str[0] = 'O';
        Q_str[0] = 'X';
        player_turn = 0;
    }
    
    while (1) {
        if (player_turn) {
            int m;
            printf("\nWHERE DO YOU MOVE (0 TO QUIT)? ");
            if (scanf("%d", &m) != 1 || m == 0) {
                printf("THANKS FOR THE GAME.\n");
                break;
            }
            if (m < 1 || m > 9 || S[m] != 0) {
                printf("THAT SQUARE IS OCCUPIED OR INVALID.\n");
                continue;
            }
            S[m] = 1;
        } else {
            printf("\nTHE COMPUTER MOVES TO...\n");
            computer_move();
        }
        
        print_board();
        
        int winner = check_winner();
        if (winner == 1) {
            printf("YOU BEAT ME!! GOOD GAME.\n");
            break;
        } else if (winner == -1) {
            printf("I WIN, TURKEY!!!\n");
            break;
        } else if (is_draw()) {
            printf("IT'S A DRAW. THANK YOU.\n");
            break;
        }
        
        player_turn = !player_turn;
    }
    
    return 0;
}
