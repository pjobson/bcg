#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "compat.h"

/*
 * ============================================================================
 * TOWERS OF HANOI - C17 Translation
 * ============================================================================
 * This translation replaces the original GOTO-heavy logic with standard C 
 * control structures: while loops, for loops, and if-else branches.
 * The board state is stored in a 2D array, T, representing 7 rows and 3 needles.
 * ============================================================================
 */

int T[8][4];
int num_disks, num_moves;
int print_col = 0;

/* Helper to emulate BASIC's TAB(X) function */
void my_tab(int target) {
    while (print_col < target) {
        printf(" ");
        print_col++;
    }
}

/* Equivalent to GOSUB 1230 in original BASIC code */
void print_board(void) {
    int k, j, v;
    for (k = 1; k <= 7; k++) {
        print_col = 0;
        int z = 10;
        for (j = 1; j <= 3; j++) {
            if (T[k][j] == 0) {
                my_tab(z);
                printf("*");
                print_col++;
            } else {
                my_tab(z - (T[k][j] / 2));
                for (v = 1; v <= T[k][j]; v++) {
                    printf("*");
                    print_col++;
                }
            }
            z += 21;
        }
        printf("\n");
    }
}

int main(void) {
    int error_count;
    int r, c, q;
    
    gw_randomize();
    gw_cls();

    printf("                                 TOWERS\n");
    printf("               CREATIVE COMPUTING  MORRISTOWN, NEW JERSEY\n\n\n\n");

L_START:
    for (r = 1; r <= 7; r++) {
        for (c = 1; c <= 3; c++) {
            T[r][c] = 0;
        }
    }
    
    printf("TOWERS OF HANOI PUZZLE.\n\n");
    printf("YOU MUST TRANSFER THE DISKS FROM THE LEFT TO THE RIGHT\n");
    printf("TOWER, ONE AT A TIME, NEVER PUTTING A LARGER DISK ON A\n");
    printf("SMALLER DISK.\n\n");
    
    error_count = 0;
    while (1) {
        printf("HOW MANY DISKS DO YOU WANT TO MOVE (7 IS MAX)? ");
        if (scanf("%d", &num_disks) != 1) return 0;
        printf("\n");
        
        if (num_disks >= 1 && num_disks <= 7) {
            break; // Valid input
        }
        
        error_count++;
        if (error_count > 2) {
            printf("ALL RIGHT, WISE GUY, IF YOU CAN'T PLAY THE GAME RIGHT, I'LL\n");
            printf("JUST TAKE MY PUZZLE AND GO HOME.  SO LONG.\n");
            return 0;
        }
        printf("SORRY, BUT I CAN'T DO THAT JOB FOR YOU.\n");
    }
    
    num_moves = 0;
    printf("IN THIS PROGRAM, WE SHALL REFER TO DISKS BY NUMERICAL CODE.\n");
    printf("3 WILL REPRESENT THE SMALLEST DISK, 5 THE NEXT SIZE,\n");
    printf("7 THE NEXT, AND SO ON, UP TO 15.  IF YOU DO THE PUZZLE WITH\n");
    printf("2 DISKS, THEIR CODE NAMES WOULD BE 13 AND 15.  WITH 3 DISKS\n");
    printf("THE CODE NAMES WOULD BE 11, 13 AND 15, ETC.  THE NEEDLES\n");
    printf("ARE NUMBERED FROM LEFT TO RIGHT, 1 TO 3.  WE WILL\n");
    printf("START WITH THE DISKS ON NEEDLE 1, AND ATTEMPT TO MOVE THEM\n");
    printf("TO NEEDLE 3.\n\n");
    printf("GOOD LUCK!\n\n");
    
    // Store disks from smallest to largest on needle 1
    int y = 7;
    int d = 15;
    for (int x = num_disks; x >= 1; x--) {
        T[y][1] = d;
        d -= 2;
        y--;
    }
    
    print_board();
    
    while (1) {
        int selected_disk = 0;
        error_count = 0;
        
        while (1) {
            printf("WHICH DISK WOULD YOU LIKE TO MOVE? ");
            if (scanf("%d", &selected_disk) != 1) return 0;
            
            if (selected_disk == 3 || selected_disk == 5 || selected_disk == 7 || 
                selected_disk == 9 || selected_disk == 11 || selected_disk == 13 || 
                selected_disk == 15) {
                break; // valid format
            }
            
            printf("ILLEGAL ENTRY... YOU MAY ONLY TYPE 3,5,7,9,11,13, OR 15.\n");
            error_count++;
            if (error_count > 1) {
                printf("STOP WASTING MY TIME.  GO BOTHER SOMEONE ELSE.\n");
                return 0;
            }
        }
        
        // Find disk location
        int disk_r = 0, disk_c = 0;
        for (r = 1; r <= 7; r++) {
            for (c = 1; c <= 3; c++) {
                if (T[r][c] == selected_disk) {
                    disk_r = r;
                    disk_c = c;
                }
            }
        }
        
        // Check if disk is covered
        int covered = 0;
        for (q = disk_r - 1; q >= 1; q--) {
            if (T[q][disk_c] != 0) {
                if (T[q][disk_c] < selected_disk) {
                    covered = 1;
                    break;
                }
            }
        }
        
        if (covered) {
            printf("THAT DISK IS BELOW ANOTHER ONE.  MAKE ANOTHER CHOICE.\n");
            continue;
        }
        
        // Ask target needle
        int needle = 0;
        error_count = 0;
        while (1) {
            printf("PLACE DISK ON WHICH NEEDLE? ");
            if (scanf("%d", &needle) != 1) return 0;
            
            if (needle == 1 || needle == 2 || needle == 3) {
                break;
            }
            
            error_count++;
            if (error_count > 1) {
                printf("I TRIED TO WARN YOU, BUT YOU WOULDN'T LISTEN.\n");
                printf("BYE BYE, BIG SHOT.\n");
                return 0;
            }
            printf("I'LL ASSUME YOU HIT THE WRONG KEY THIS TIME.  BUT WATCH IT,\n");
            printf("I ONLY ALLOW ONE MISTAKE.\n");
        }
        
        // Find first occupied spot on target needle
        int target_r = 0;
        for (r = 1; r <= 7; r++) {
            if (T[r][needle] != 0) {
                target_r = r;
                break;
            }
        }
        
        if (target_r != 0 && selected_disk > T[target_r][needle]) {
            printf("YOU CAN'T PLACE A LARGER DISK ON TOP OF A SMALLER ONE,\n");
            printf("IT MIGHT CRUSH IT!\nNOW THEN, ");
            continue;
        }
        
        // Find empty space
        int empty_r = 7;
        if (target_r != 0) {
            empty_r = target_r - 1;
        }
        
        // Move disk
        T[empty_r][needle] = selected_disk;
        T[disk_r][disk_c] = 0;
        
        print_board();
        
        num_moves++;
        
        // Check if done
        int done = 1;
        for (r = 1; r <= 7; r++) {
            for (c = 1; c <= 2; c++) {
                if (T[r][c] != 0) {
                    done = 0;
                    break;
                }
            }
        }
        
        if (done) {
            int optimal_moves = (1 << num_disks) - 1; // 2^S - 1
            if (num_moves == optimal_moves) {
                printf("\nCONGRATULATIONS!!\n\n");
            }
            printf("YOU HAVE PERFORMED THE TASK IN %d MOVES.\n", num_moves);
            
            char ans[10];
            while (1) {
                printf("\nTRY AGAIN (YES OR NO)? ");
                if (scanf("%9s", ans) != 1) return 0;
                
                if (strcmp(ans, "NO") == 0 || strcmp(ans, "no") == 0 || strcmp(ans, "N") == 0 || strcmp(ans, "n") == 0) {
                    printf("\nTHANKS FOR THE GAME!\n\n");
                    return 0;
                }
                if (strcmp(ans, "YES") == 0 || strcmp(ans, "yes") == 0 || strcmp(ans, "Y") == 0 || strcmp(ans, "y") == 0) {
                    goto L_START; // Simplest way to restart entirely without deep recursion
                }
                printf("\n'YES' OR 'NO' PLEASE\n");
            }
        } else {
            if (num_moves > 128) {
                printf("SORRY, BUT I HAVE ORDERS TO STOP IF YOU MAKE MORE THAN\n");
                printf("128 MOVES.\n");
                return 0;
            }
        }
    }

    return 0;
}
