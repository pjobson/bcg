#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "compat.h"

/*
 * QUEEN
 *
 * A specialized chess variant where you move a Queen strictly left,
 * down, or diagonally down-left across a mathematically projected board.
 * The first to reach the lower-left square (158) wins.
 *
 * C17 translation notes:
 * - Mathematical grid projection for moves requires preserving the exact
 *   `T` and `U` parsing from BASIC (which extracted the tens and units).
 * - Control flow relies on `goto` statements to faithfully reproduce the
 *   spaghetti logic of cheating checks, random moves, and winning condition
 *   checks found in the GW-BASIC original.
 */

int s[65] = {0,
  81,  71,  61,  51,  41,  31,  21,  11,
  92,  82,  72,  62,  52,  42,  32,  22,
 103,  93,  83,  73,  63,  53,  43,  33,
 114, 104,  94,  84,  74,  64,  54,  44,
 125, 115, 105,  95,  85,  75,  65,  55,
 136, 126, 116, 106,  96,  86,  76,  66,
 147, 137, 127, 117, 107,  97,  87,  77,
 158, 148, 138, 128, 118, 108,  98,  88
};

void clear_input(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

void print_board(void) {
    printf("\n");
    for (int a = 0; a <= 7; a++) {
        for (int b = 1; b <= 8; b++) {
            printf("%d ", s[8 * a + b]);
        }
        printf("\n\n\n");
    }
    printf("\n");
}

int main(void) {
    gw_randomize();
    
    printf("                                 QUEEN\n");
    printf("               CREATIVE COMPUTING  MORRISTOWN, NEW JERSEY\n\n\n\n");
    
ask_instr:
    printf("DO YOU WANT INSTRUCTIONS? ");
    char w_str[256];
    if (!fgets(w_str, sizeof(w_str), stdin)) return 0;
    w_str[strcspn(w_str, "\r\n")] = '\0';
    
    if (strcmp(w_str, "NO") == 0 || strcmp(w_str, "no") == 0) {
        print_board();
    } else if (strcmp(w_str, "YES") == 0 || strcmp(w_str, "yes") == 0) {
        printf("WE ARE GOING TO PLAY A GAME BASED ON ONE OF THE CHESS\n");
        printf("MOVES.  OUR QUEEN WILL BE ABLE TO MOVE ONLY TO THE LEFT,\n");
        printf("DOWN, OR DIAGONALLY DOWN AND TO THE LEFT.\n\n");
        printf("THE OBJECT OF THE GAME IS TO PLACE THE QUEEN IN THE LOWER\n");
        printf("LEFT HAND SQUARE BY ALTERNATING MOVES BETWEEN YOU AND THE\n");
        printf("COMPUTER.  THE FIRST ONE TO PLACE THE QUEEN THERE WINS.\n\n");
        printf("YOU GO FIRST AND PLACE THE QUEEN IN ANY ONE OF THE SQUARES\n");
        printf("ON THE TOP ROW OR RIGHT HAND COLUMN.\n");
        printf("THAT WILL BE YOUR FIRST MOVE.\n");
        printf("WE ALTERNATE MOVES.\n");
        printf("YOU MAY FORFEIT BY TYPING '0' AS YOUR MOVE.\n");
        printf("BE SURE TO PRESS THE RETURN KEY AFTER EACH RESPONSE.\n\n\n\n");
        print_board();
    } else {
        printf("PLEASE ANSWER 'YES' OR 'NO'.\n");
        goto ask_instr;
    }

restart:
    {
        int t = 0, u = 0, m = 0;
        
    start_move:
        printf("WHERE WOULD YOU LIKE TO START? ");
        int m1;
        if (scanf("%d", &m1) != 1) {
            clear_input();
            goto start_move;
        }
        if (m1 == 0) {
            printf("\nIT LOOKS LIKE I HAVE WON BY FORFEIT.\n\n");
            goto another_game;
        }
        
        int t1 = m1 / 10;
        int u1 = m1 - 10 * t1;
        
        if (u1 == 1 || u1 == t1) {
            // Legal start
        } else {
            printf("PLEASE READ THE DIRECTIONS AGAIN.\n");
            printf("YOU HAVE BEGUN ILLEGALLY.\n\n");
            goto start_move;
        }

    computer_move:
        m = 0;
        // Known losing configurations for computer
        if (m1 == 41 || m1 == 44 || m1 == 73 || m1 == 75 || m1 == 126 || m1 == 127) {
            goto random_move;
        }
        // Player wins
        if (m1 == 158) {
            printf("\nC O N G R A T U L A T I O N S . . .\n\n");
            printf("YOU HAVE WON--VERY WELL PLAYED.\n");
            printf("IT LOOKS LIKE I HAVE MET MY MATCH.\n");
            printf("THANKS FOR PLAYING---I CAN'T WIN ALL THE TIME.\n\n");
            goto another_game;
        }
        
        // Search for a winning move
        {
            int c = 0;
            for (int k = 7; k >= 1; k--) {
                u = u1;
                t = t1 + k;
                m = 10 * t + u;
                if (m == 158 || m == 127 || m == 126 || m == 75 || m == 73) { c = 1; break; }
                
                u = u1 + k;
                t = t1 + k;
                m = 10 * t + u;
                if (m == 158 || m == 127 || m == 126 || m == 75 || m == 73) { c = 1; break; }
                
                t = t1 + 2 * k; // Evaluates U=U1+K, T=T1+2*K
                m = 10 * t + u;
                if (m == 158 || m == 127 || m == 126 || m == 75 || m == 73) { c = 1; break; }
            }
            if (c == 1) goto have_move;
        }
        
    random_move:
        {
            double z = gw_rnd();
            if (z > 0.6) {
                u = u1 + 1;
                t = t1 + 1;
            } else if (z > 0.3) {
                u = u1 + 1;
                t = t1 + 2;
            } else {
                u = u1;
                t = t1 + 1;
            }
            m = 10 * t + u;
        }

    have_move:
        printf("COMPUTER MOVES TO SQUARE %d\n", m);
        if (m == 158) {
            printf("\nNICE TRY, BUT IT LOOKS LIKE I HAVE WON.\n");
            printf("THANKS FOR PLAYING.\n\n");
            goto another_game;
        }
        
    player_move:
        printf("WHAT IS YOUR MOVE? ");
        if (scanf("%d", &m1) != 1) {
            clear_input();
            goto player_move;
        }
        if (m1 == 0) {
            printf("\nIT LOOKS LIKE I HAVE WON BY FORFEIT.\n\n");
            goto another_game;
        }
        
        if (m1 <= m) goto cheat;
        
        t1 = m1 / 10;
        u1 = m1 - 10 * t1;
        int p = u1 - u;
        
        if (p != 0) {
            if (t1 - t == p) goto computer_move;
            if (t1 - t == 2 * p) goto computer_move;
            goto cheat;
        } else {
            int l = t1 - t;
            if (l <= 0) goto cheat;
            goto computer_move;
        }
        
    cheat:
        printf("\nY O U   C H E A T . . .  TRY AGAIN ");
        goto player_move;
        
    another_game:
        clear_input();
        printf("ANYONE ELSE CARE TO TRY? ");
        if (fgets(w_str, sizeof(w_str), stdin)) {
            w_str[strcspn(w_str, "\r\n")] = '\0';
            if (strcmp(w_str, "YES") == 0 || strcmp(w_str, "yes") == 0) {
                print_board();
                goto restart;
            } else if (strcmp(w_str, "NO") == 0 || strcmp(w_str, "no") == 0) {
                printf("\nOK --- THANKS AGAIN.\n");
                return 0;
            } else {
                printf("PLEASE ANSWER 'YES' OR 'NO'.\n");
                goto another_game;
            }
        }
    }
    
    return 0;
}
