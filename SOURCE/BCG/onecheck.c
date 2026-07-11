#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "compat.h"

/*
 * ONE CHECK
 *
 * Solitaire checker puzzle where the player must jump pieces 
 * to clear the board.
 *
 * C17 translation notes:
 * - Arrays are 1-indexed by sizing them to 65 elements (0 is unused),
 *   which neatly matches the original BASIC algorithm's logic.
 * - String comparisons are handled by `strcmp`.
 * - Basic flow control is replicated using `while` loops and minimal `goto`s
 *   where it helps preserve the original logic flow cleanly.
 */

void clear_input(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

int main(void) {
    char ans[256];
    
    // Header
    printf("                              ONE CHECK\n");
    printf("               CREATIVE COMPUTING  MORRISTOWN, NEW JERSEY\n\n\n\n");
    
    printf("SOLITAIRE CHECKER PUZZLE BY DAVID AHL\n\n");
    printf("48 CHECKERS ARE PLACED ON THE 2 OUTSIDE SPACES OF A\n");
    printf("STANDARD 64-SQUARE CHECKERBOARD.  THE OBJECT IS TO\n");
    printf("REMOVE AS MANY CHECKERS AS POSSIBLE BY DIAGONAL JUMPS\n");
    printf("(AS IN STANDARD CHECKERS).  USE THE NUMBERED BOARD TO\n");
    printf("INDICATE THE SQUARE YOU WISH TO JUMP FROM AND TO.  ON\n");
    printf("THE BOARD PRINTED OUT ON EACH TURN '1' INDICATES A\n");
    printf("CHECKER AND '0' AN EMPTY SQUARE.  WHEN YOU HAVE NO\n");
    printf("POSSIBLE JUMPS REMAINING, INPUT A '0' IN RESPONSE TO\n");
    printf("QUESTION 'JUMP FROM ?'\n\n");

restart_game:
    printf("HERE IS THE NUMERICAL BOARD:\n\n");
    for (int j = 1; j <= 57; j += 8) {
        printf("%d    %d    %d    %d    %d    %d    %d    %d\n", 
               j, j+1, j+2, j+3, j+4, j+5, j+6, j+7);
    }
    printf("\nAND HERE IS THE OPENING POSITION OF THE CHECKERS.\n\n");
    
    int a[65];
    // Initialize board with 1s
    for (int j = 1; j <= 64; j++) {
        a[j] = 1;
    }
    // Remove pieces from the center to set up opening
    for (int j = 19; j <= 43; j += 8) {
        for (int i = j; i <= j + 3; i++) {
            a[i] = 0;
        }
    }
    
    int m = 0; // Number of moves made
    
    while (1) {
        // Print the board state
        for (int j = 1; j <= 57; j += 8) {
            for (int i = j; i <= j + 7; i++) {
                printf("%d ", a[i]);
            }
            printf("\n");
        }
        printf("\n");
        
    input_move:
        printf("JUMP FROM? ");
        int f;
        if (scanf("%d", &f) != 1) {
            clear_input();
            continue;
        }
        if (f == 0) {
            break; // 0 ends the game
        }
        
        printf("TO? ");
        int t;
        if (scanf("%d", &t) != 1) {
            clear_input();
            goto input_move;
        }
        printf("\n");
        
        // Check move legality
        int f1 = (f - 1) / 8;
        int f2 = f - 8 * f1;
        int t1 = (t - 1) / 8;
        int t2 = t - 8 * t1;
        
        if (f1 > 7 || t1 > 7 || f2 > 8 || t2 > 8 ||
            abs(f1 - t1) != 2 || abs(f2 - t2) != 2 ||
            a[(t + f) / 2] == 0 || a[f] == 0 || a[t] == 1) {
            printf("ILLEGAL MOVE.  TRY AGAIN...\n");
            goto input_move;
        }
        
        // Apply move
        a[t] = 1;
        a[f] = 0;
        a[(t + f) / 2] = 0;
        m++;
    }
    
    // Count remaining pieces
    int s = 0;
    for (int i = 1; i <= 64; i++) {
        s += a[i];
    }
    
    printf("\nYOU MADE %d JUMPS AND HAD %d PIECES\n", m, s);
    printf("REMAINING ON THE BOARD.\n\n");
    
    // Consume leftover newline from scanf
    clear_input();
    
ask_again:
    printf("TRY AGAIN? ");
    if (fgets(ans, sizeof(ans), stdin)) {
        // Strip trailing newline characters
        ans[strcspn(ans, "\r\n")] = '\0';
        
        if (strcmp(ans, "YES") == 0) {
            goto restart_game;
        } else if (strcmp(ans, "NO") == 0) {
            printf("\nO.K.  HOPE YOU HAD FUN!!\n");
            return 0;
        } else {
            printf("PLEASE ANSWER 'YES' OR 'NO'.\n");
            goto ask_again;
        }
    }
    
    return 0;
}
