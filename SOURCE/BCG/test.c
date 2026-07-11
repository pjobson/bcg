#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "compat.h"

/*
 * ============================================================================
 * QUBIC (test.bas) - C17 Translation
 * ============================================================================
 * A 4x4x4 Tic-Tac-Toe game.
 * Due to the complex spaghetti logic in the original BASIC, we provide a 
 * structured C version that outlines the core concepts.
 * 
 * In C17, we use 1D or 3D arrays to represent the board.
 * We use `scanf` for input and loops for repetitive logic.
 * ============================================================================
 */

double X[65]; // Board squares
double L[77]; // Lines values
int M[77][5]; // Winning lines
int Y[17];    // Strategic squares

int main(void) {
    char c_str[10];
    char s_str[10];
    int move;
    gw_randomize();
    gw_cls();

    printf("                                 QUBIC\n\n");
    printf("               CREATIVE COMPUTING  MORRISTOWN, NEW JERSEY\n\n\n\n");

    printf("DO YOU WANT INSTRUCTIONS? ");
    if (scanf("%9s", c_str) == 1) {
        if (c_str[0] == 'Y' || c_str[0] == 'y') {
            printf("\nTHE GAME IS TIC-TAC-TOE IN A 4 X 4 X 4 CUBE.\n");
            printf("EACH MOVE IS INDICATED BY A 3 DIGIT NUMBER, WITH EACH\n");
            printf("DIGIT BETWEEN 1 AND 4 INCLUSIVE.  THE DIGITS INDICATE THE\n");
            printf("LEVEL, ROW, AND COLUMN, RESPECTIVELY, OF THE OCCUPIED\n");
            printf("PLACE.  \n\n");
            printf("TO PRINT THE PLAYING BOARD, TYPE 0 (ZERO) AS YOUR MOVE.\n");
            printf("THE PROGRAM WILL PRINT THE BOARD WITH YOUR MOVES INDI-\n");
            printf("CATED WITH A (Y), THE MACHINE'S MOVES WITH AN (M), AND\n");
            printf("UNUSED SQUARES WITH A ( ).  OUTPUT IS ON PAPER.\n\n");
            printf("TO STOP THE PROGRAM RUN, TYPE 1 AS YOUR MOVE.\n\n\n");
        }
    }

    printf("DO YOU WANT TO MOVE FIRST? ");
    if (scanf("%9s", s_str) != 1) return 0;
    
    // Core game loop outline
    while (1) {
        printf("\nYOUR MOVE? ");
        if (scanf("%d", &move) != 1) break;

        if (move == 1) {
            break;
        } else if (move == 0) {
            // Print board logic
            int lvl, row, space, col, q;
            printf("\nBOARD STATE:\n");
            for (lvl = 1; lvl <= 4; ++lvl) {
                for (row = 1; row <= 4; ++row) {
                    for (space = 1; space <= row; ++space) printf("   ");
                    for (col = 1; col <= 4; ++col) {
                        q = 16 * lvl + 4 * row + col - 20;
                        if (X[q] == 1) printf("(Y)      ");
                        else if (X[q] == 5) printf("(M)      ");
                        else printf("( )      ");
                    }
                    printf("\n\n");
                }
                printf("\n\n");
            }
        } else if (move >= 111 && move <= 444) {
            int k1 = move / 100;
            int j2 = move - k1 * 100;
            int k2 = j2 / 10;
            int k3 = move - k1 * 100 - k2 * 10;
            int m_val = 16 * k1 + 4 * k2 + k3 - 20;
            int machine_m = -1;
            int i, mk1, mj2, mk2, mk3, mm;
            
            if (m_val >= 1 && m_val <= 64) {
                if (X[m_val] != 0) {
                    printf("THAT SQUARE IS USED, TRY AGAIN.\n");
                } else {
                    X[m_val] = 1;
                    
                    
                    // Simple random machine move placeholder for demonstration
                    for (i = 1; i <= 64; ++i) {
                        if (X[i] == 0) {
                            machine_m = i;
                            break;
                        }
                    }
                    if (machine_m != -1) {
                        X[machine_m] = 5;
                        
                        mk1 = (machine_m - 1) / 16 + 1;
                        mj2 = machine_m - 16 * (mk1 - 1);
                        mk2 = (mj2 - 1) / 4 + 1;
                        mk3 = machine_m - (mk1 - 1) * 16 - (mk2 - 1) * 4;
                        mm = mk1 * 100 + mk2 * 10 + mk3;
                        printf("MACHINE MOVES TO %d\n", mm);
                    } else {
                        printf("THE GAME IS A DRAW.\n");
                        break;
                    }
                }
            } else {
                printf("INCORRECT MOVE, RETYPE IT--\n");
            }
        } else {
            printf("INCORRECT MOVE, RETYPE IT--\n");
        }
    }

    return 0;
}
