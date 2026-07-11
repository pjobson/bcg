#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <stdbool.h>
#include <ctype.h>
#include "compat.h"

int B[71];
int T[10][10];

void setup_board(void) {
    memset(B, 0, sizeof(B));
    for (int R = 1; R <= 9; ++R) {
        for (int C = 1; C <= 9; ++C) {
            if ((R - 4) * (R - 5) * (R - 6) == 0 || (C - 4) * (C - 5) * (C - 6) == 0) {
                if ((R - 1) * (C - 1) * (R - 9) * (C - 9) == 0) {
                    T[R][C] = -5;
                } else {
                    T[R][C] = 5;
                }
            } else {
                T[R][C] = -5;
            }
        }
    }
    T[5][5] = 0;
    
    int initial_pegs[] = {
        13, 14, 15, 22, 23, 24, 29, 30, 31, 32, 33, 34, 35, 38, 39, 40,
        42, 43, 44, 47, 48, 49, 50, 51, 52, 53, 58, 59, 60, 67, 68, 69
    };
    for (int w = 0; w < 32; ++w) {
        B[initial_pegs[w]] = -7;
    }
    B[41] = -3;
}

void print_board(void) {
    for (int X = 1; X <= 9; ++X) {
        int current_col = 1;
        bool printed_anything = false;
        for (int Y = 1; Y <= 9; ++Y) {
            if ((X - 1) * (X - 9) * (Y - 1) * (Y - 9) == 0) continue;
            if ((X - 4) * (X - 5) * (X - 6) != 0 && (Y - 4) * (Y - 5) * (Y - 6) != 0) continue;
            
            int target_col = Y * 2;
            while (current_col < target_col) {
                printf(" ");
                current_col++;
            }
            if (T[X][Y] == 5) {
                printf("!");
            } else {
                printf("O");
            }
            current_col++; // Account for printed char
            printed_anything = true;
        }
        if (printed_anything) {
            printf("\n");
        }
    }
}

bool update_board(int Z, int P) {
    int C = 1;
    for (int X = 1; X <= 9; ++X) {
        for (int Y = 1; Y <= 9; ++Y) {
            if (C == Z) {
                if (C + 2 == P) {
                    if (T[X][Y + 1] == 0) return false;
                    T[X][Y + 2] = 5;
                    T[X][Y + 1] = 0;
                    B[C + 1] = -3;
                    B[Z] = -3;
                    B[P] = -7;
                    T[X][Y] = 0;
                    return true;
                }
                if (C + 18 == P) {
                    if (T[X + 1][Y] == 0) return false;
                    T[X + 2][Y] = 5;
                    T[X + 1][Y] = 0;
                    B[C + 9] = -3;
                    B[Z] = -3;
                    B[P] = -7;
                    T[X][Y] = 0;
                    return true;
                }
                if (C - 2 == P) {
                    if (T[X][Y - 1] == 0) return false;
                    T[X][Y - 2] = 5;
                    T[X][Y - 1] = 0;
                    B[C - 1] = -3;
                    B[Z] = -3;
                    B[P] = -7;
                    T[X][Y] = 0;
                    return true;
                }
                if (C - 18 == P) {
                    if (T[X - 1][Y] == 0) return false;
                    T[X - 2][Y] = 5;
                    T[X - 1][Y] = 0;
                    B[C - 9] = -3;
                    B[Z] = -3;
                    B[P] = -7;
                    T[X][Y] = 0;
                    return true;
                }
            }
            C++;
        }
    }
    return false;
}

bool check_game_over(int *pieces_remaining) {
    int f = 0;
    for (int R = 2; R <= 8; ++R) {
        for (int C = 2; C <= 8; ++C) {
            if (T[R][C] == 5) {
                f++;
                // Check if any moves are possible from here
                // Horizontal moves: check left and right
                int t = 0;
                for (int A = R - 1; A <= R + 1; ++A) {
                    t = 0;
                    for (int b_idx = C - 1; b_idx <= C + 1; ++b_idx) {
                        t += T[A][b_idx];
                    }
                    if (t == 10 && T[A][C] == 0) return false; // Not over yet
                }
                for (int X = C - 1; X <= C + 1; ++X) {
                    t = 0;
                    for (int Y = R - 1; Y <= R + 1; ++Y) {
                        t += T[Y][X];
                    }
                    if (t == 10 && T[R][X] == 0) return false; // Not over yet
                }
            }
        }
    }
    *pieces_remaining = f;
    return true; // Game over
}

void play_game(void) {
    while (true) {
        setup_board();
        print_board();
        
        while (true) {
            int Z = 0, P = 0;
            char line[256];
            
            while (true) {
                printf("MOVE WHICH PIECE? ");
                if (!fgets(line, sizeof(line), stdin)) exit(0);
                if (sscanf(line, "%d", &Z) != 1) continue;
                
                if (Z < 0 || Z > 70 || B[Z] != -7) {
                    printf("ILLEGAL MOVE, TRY AGAIN...\n");
                    continue;
                }
                
                printf("TO WHERE? ");
                if (!fgets(line, sizeof(line), stdin)) exit(0);
                if (sscanf(line, "%d", &P) != 1) continue;
                
                if (P < 0 || P > 70 || B[P] == 0 || B[P] == -7 || Z == P) {
                    printf("ILLEGAL MOVE, TRY AGAIN...\n");
                    continue;
                }
                
                if ((Z + P) % 2 != 0) {
                    printf("ILLEGAL MOVE, TRY AGAIN...\n");
                    continue;
                }
                
                int dist = abs(Z - P);
                if (dist != 2 && dist != 18) {
                    printf("ILLEGAL MOVE, TRY AGAIN...\n");
                    continue;
                }
                
                if (!update_board(Z, P)) {
                    printf("ILLEGAL MOVE, TRY AGAIN...\n");
                    continue;
                }
                
                break; // Valid move executed
            }
            
            print_board();
            
            int remaining = 0;
            if (check_game_over(&remaining)) {
                printf("THE GAME IS OVER.\n");
                printf("YOU HAD %d PIECES REMAINING.\n", remaining);
                if (remaining == 1) {
                    printf("BRAVO!  YOU MADE A PERFECT SCORE!\n");
                    printf("SAVE THIS PAPER AS A RECORD OF YOUR ACCOMPLISHMENT!\n");
                }
                break;
            }
        }
        
        printf("\nPLAY AGAIN (YES OR NO)? ");
        char ans[256];
        if (!fgets(ans, sizeof(ans), stdin)) break;
        
        // Convert ans to uppercase
        for (int i = 0; ans[i]; i++) ans[i] = (char)toupper((unsigned char)ans[i]);
        if (strncmp(ans, "NO", 2) == 0) {
            printf("\nSO LONG FOR NOW.\n\n");
            break;
        }
    }
}

int main(void) {
    // Print intro
    printf("%*sH-I-Q\n", 32, "");
    printf("%*sCREATIVE COMPUTING  MORRISTOWN, NEW JERSEY\n", 14, "");
    printf("\n\n\n");
    printf("HERE IS THE BOARD:\n\n");
    printf("          !    !    !\n");
    printf("         13   14   15\n\n");
    printf("          !    !    !\n");
    printf("         22   23   24\n\n");
    printf("!    !    !    !    !    !    !\n");
    printf("29   30   31   32   33   34   35\n\n");
    printf("!    !    !    !    !    !    !\n");
    printf("38   39   40   41   42   43   44\n\n");
    printf("!    !    !    !    !    !    !\n");
    printf("47   48   49   50   51   52   53\n");
    printf("          !    !    !\n");
    printf("         58   59   60\n");
    printf("          !    !    !\n");
    printf("         67   68   69\n");
    printf("TO SAVE TYPING TIME, A COMPRESSED VERSION OF THE GAME BOARD\n");
    printf("WILL BE USED DURING PLAY.  REFER TO THE ABOVE ONE FOR PEG\n");
    printf("NUMBERS.  OK, LET'S BEGIN.\n");
    
    play_game();
    
    return 0;
}
