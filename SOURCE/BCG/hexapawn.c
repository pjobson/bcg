#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "compat.h"

// Hexapawn
// A C17 translation of the original GW-BASIC program.

int fnr(int x) {
    if (x == 1) return 3;
    if (x == 2) return 2;
    if (x == 3) return 1;
    if (x == 4) return 6;
    if (x == 5) return 5;
    if (x == 6) return 4;
    if (x == 7) return 9;
    if (x == 8) return 8;
    if (x == 9) return 7;
    return x;
}

void print_board(int S[]) {
    printf("\n");
    for (int I = 1; I <= 3; I++) {
        printf("          ");
        for (int J = 1; J <= 3; J++) {
            int val = S[(I - 1) * 3 + J];
            if (val == -1) printf("X");
            else if (val == 0) printf(".");
            else if (val == 1) printf("O");
        }
        printf("\n");
    }
    printf("\n");
}

void get_string_input(char *buf, size_t size) {
    if (fgets(buf, size, stdin)) {
        buf[strcspn(buf, "\r\n")] = '\0';
    } else {
        buf[0] = '\0';
    }
}

void game_loop(void) {
    int B[20][10] = {
        {0,0,0,0,0,0,0,0,0,0}, // 1-based indexing used
        {0, -1,-1,-1, 1, 0, 0, 0, 1, 1}, {0, -1,-1,-1, 0, 1, 0, 1, 0, 1},
        {0, -1, 0,-1,-1, 1, 0, 0, 0, 1}, {0,  0,-1,-1, 1,-1, 0, 0, 0, 1},
        {0, -1, 0,-1, 1, 1, 0, 0, 1, 0}, {0, -1,-1, 0, 1, 0, 1, 0, 0, 1},
        {0,  0,-1,-1, 0,-1, 1, 1, 0, 0}, {0,  0,-1,-1,-1, 1, 1, 1, 0, 0},
        {0, -1, 0,-1,-1, 0, 1, 0, 1, 0}, {0,  0,-1,-1, 0, 1, 0, 0, 0, 1},
        {0,  0,-1,-1, 0, 1, 0, 1, 0, 0}, {0, -1, 0,-1, 1, 0, 0, 0, 0, 1},
        {0,  0, 0,-1,-1,-1, 1, 0, 0, 0}, {0, -1, 0, 0, 1, 1, 1, 0, 0, 0},
        {0,  0,-1, 0,-1, 1, 1, 0, 0, 0}, {0, -1, 0, 0,-1,-1, 1, 0, 0, 0},
        {0,  0, 0,-1,-1, 1, 0, 0, 0, 0}, {0,  0,-1, 0, 1,-1, 0, 0, 0, 0},
        {0, -1, 0, 0,-1, 1, 0, 0, 0, 0}
    };
    int M[20][5] = {
        {0,0,0,0,0},
        {0, 24, 25, 36,  0}, {0, 14, 15, 36,  0}, {0, 15, 35, 36, 47}, {0, 36, 58, 59,  0},
        {0, 15, 35, 36,  0}, {0, 24, 25, 26,  0}, {0, 26, 57, 58,  0}, {0, 26, 35,  0,  0},
        {0, 47, 48,  0,  0}, {0, 35, 36,  0,  0}, {0, 35, 36,  0,  0}, {0, 36,  0,  0,  0},
        {0, 47, 58,  0,  0}, {0, 15,  0,  0,  0}, {0, 26, 47,  0,  0}, {0, 47, 58,  0,  0},
        {0, 35, 36, 47,  0}, {0, 28, 58,  0,  0}, {0, 15, 47,  0,  0}
    };
    int S[10], T[10];
    int W = 0, L = 0, X = 0, Y = 0, R = 0;
    int M1, M2;
    char A_str[256];

label_50:
    printf("INSTRUCTIONS (Y-N)? ");
    get_string_input(A_str, sizeof(A_str));
    if (A_str[0] == 'Y' || A_str[0] == 'y') goto label_2000;
    if (A_str[0] != 'N' && A_str[0] != 'n') goto label_50;

label_100:
    X = 0; Y = 0;
    S[4] = 0; S[5] = 0; S[6] = 0;
    S[1] = -1; S[2] = -1; S[3] = -1;
    S[7] = 1; S[8] = 1; S[9] = 1;
    print_board(S);

label_120:
    printf("YOUR MOVE? ");
    if (fgets(A_str, sizeof(A_str), stdin)) {
        if (sscanf(A_str, "%d,%d", &M1, &M2) != 2) {
            M1 = 0; M2 = 0;
        }
    } else {
        M1 = 0; M2 = 0;
    }

    if (M1 > 0 && M1 < 10 && M2 > 0 && M2 < 10) goto label_130;
    printf("ILLEGAL CO-ORDINATES.\n");
    goto label_120;

label_130:
    if (S[M1] == 1) goto label_150;
label_140:
    printf("ILLEGAL MOVE.\n");
    goto label_120;

label_150:
    if (S[M2] == 1) goto label_140;
    if (M2 - M1 != -3 && S[M2] != -1) goto label_140;
    if (M2 > M1) goto label_140;
    if (M2 - M1 == -3 && S[M2] != 0) goto label_140;
    if (M2 - M1 < -4) goto label_140;
    if (M1 == 7 && M2 == 3) goto label_140;

    S[M1] = 0;
    S[M2] = 1;
    print_board(S);

    if (S[1] == 1 || S[2] == 1 || S[3] == 1) goto label_820;

    // Check if computer has pieces left
    int found_cpu = 0;
    for (int I = 1; I <= 9; I++) {
        if (S[I] == -1) found_cpu = 1;
    }
    if (!found_cpu) goto label_820;

    // Check if player has pieces left? Not necessary, it's computer's turn
    // Check if computer can move
    int cpu_can_move = 0;
    for (int I = 1; I <= 9; I++) {
        if (S[I] != -1) continue;
        if (I + 3 <= 9 && S[I+3] == 0) cpu_can_move = 1; // forward
        if (fnr(I) != I && I <= 3 && S[5] == 1) cpu_can_move = 1;
        if (I == 2 && (S[4] == 1 || S[6] == 1)) cpu_can_move = 1;
        if (I == 4 && (S[8] == 1)) cpu_can_move = 1;
        if (I == 5 && (S[7] == 1 || S[9] == 1)) cpu_can_move = 1;
        if (I == 6 && (S[8] == 1)) cpu_can_move = 1;
        
        // Exact port of BASIC move validation for computer pieces:
        // 240 IF S(I)<>-1 THEN 330
        // 250 IF S(I+3)=0 THEN 350
        // 260 IF FNR(I)=I THEN 320
        // 270 IF I>3 THEN 300
        // 280 IF S(5)=1 THEN 350
        // 290 GOTO 330
        // 300 IF S(8)=1 THEN 350
        // 310 GOTO 330
        // 320 IF S(I+2)=1 OR S(I+4)=1 THEN 350
    }
    
    // Actually, I'll just use the exact logic:
    for (int I = 1; I <= 9; I++) {
        if (S[I] != -1) continue;
        if (I + 3 <= 9 && S[I+3] == 0) { cpu_can_move = 1; break; }
        if (fnr(I) == I) {
            if (I + 2 <= 9 && S[I+2] == 1) { cpu_can_move = 1; break; }
            if (I + 4 <= 9 && S[I+4] == 1) { cpu_can_move = 1; break; }
        } else {
            if (I > 3) {
                if (S[8] == 1) { cpu_can_move = 1; break; }
            } else {
                if (S[5] == 1) { cpu_can_move = 1; break; }
            }
        }
    }
    
    if (!cpu_can_move) goto label_820;

// label_350:
    for (int I = 1; I <= 19; I++) {
        for (int J = 1; J <= 3; J++) {
            for (int K = 3; K >= 1; K--) {
                T[(J-1)*3 + K] = B[I][(J-1)*3 + 4 - K];
            }
        }
        int match_b = 1;
        for (int J = 1; J <= 9; J++) {
            if (S[J] != B[I][J]) match_b = 0;
        }
        if (match_b) {
            R = 0; X = I; goto label_540;
        }
        
        int match_t = 1;
        for (int J = 1; J <= 9; J++) {
            if (S[J] != T[J]) match_t = 0;
        }
        if (match_t) {
            R = 1; X = I; goto label_540;
        }
    }

    printf("ILLEGAL BOARD PATTERN.\n");
    return;

label_540:
    int has_m = 0;
    for (int I = 1; I <= 4; I++) {
        if (M[X][I] != 0) has_m = 1;
    }
    if (!has_m) {
        printf("I RESIGN.\n");
        goto label_820;
    }

label_600:
    Y = (int)(gw_rnd() * 4.0f) + 1;
    if (M[X][Y] == 0) goto label_600;

    if (R != 0) goto label_630;
    printf("I MOVE FROM %d TO %d\n", M[X][Y] / 10, M[X][Y] % 10);
    S[M[X][Y] / 10] = 0;
    S[M[X][Y] % 10] = -1;
    goto label_640;

label_630:
    printf("I MOVE FROM %d TO %d\n", fnr(M[X][Y] / 10), fnr(M[X][Y] % 10));
    S[fnr(M[X][Y] / 10)] = 0;
    S[fnr(M[X][Y] % 10)] = -1;

label_640:
    print_board(S);
    if (S[7] == -1 || S[8] == -1 || S[9] == -1) goto label_870;

    int player_has_pieces = 0;
    for (int I = 1; I <= 9; I++) {
        if (S[I] == 1) player_has_pieces = 1;
    }
    if (!player_has_pieces) goto label_870;

    int player_can_move = 0;
    for (int I = 1; I <= 9; I++) {
        if (S[I] != 1) continue;
        if (I - 3 >= 1 && S[I-3] == 0) { player_can_move = 1; break; }
        if (fnr(I) == I) {
            if (I - 2 >= 1 && S[I-2] == -1) { player_can_move = 1; break; }
            if (I - 4 >= 1 && S[I-4] == -1) { player_can_move = 1; break; }
        } else {
            if (I < 7) {
                if (S[5] == -1) { player_can_move = 1; break; }
            } else {
                if (S[2] == -1) { player_can_move = 1; break; }
            }
        }
    }
    if (player_can_move) goto label_120;

    printf("YOU CAN'T MOVE, SO \n");
    goto label_870;

label_820:
    printf("YOU WIN.\n");
    M[X][Y] = 0; // Learn from mistake
    L = L + 1;
    printf("I HAVE WON %d AND YOU %d OUT OF %d GAMES.\n\n", W, L, L + W);
    goto label_100;

label_870:
    printf("I WIN.\n");
    W = W + 1;
    printf("I HAVE WON %d AND YOU %d OUT OF %d GAMES.\n\n", W, L, L + W);
    goto label_100;

label_2000:
    printf("\nTHIS PROGRAM PLAYS THE GAME OF HEXAPAWN.\n");
    printf("HEXAPAWN IS PLAYED WITH CHESS PAWNS ON A 3 BY 3 BOARD.\n");
    printf("THE PAWNS ARE MOVED AS IN CHESS - ONE SPACE FORWARD TO\n");
    printf("AN EMPTY SPACE OR ONE SPACE FORWARD AND DIAGONALLY TO\n");
    printf("CAPTURE AN OPPOSING MAN.  ON THE BOARD, YOUR PAWNS\n");
    printf("ARE 'O', THE COMPUTER'S PAWNS ARE 'X', AND EMPTY \n");
    printf("SQUARES ARE '.'.  TO ENTER A MOVE, TYPE THE NUMBER OF\n");
    printf("THE SQUARE YOU ARE MOVING FROM, FOLLOWED BY THE NUMBER\n");
    printf("OF THE SQUARE YOU WILL MOVE TO.  THE NUMBERS MUST BE\n");
    printf("SEPERATED BY A COMMA.\n\n");
    printf("THE COMPUTER STARTS A SERIES OF GAMES KNOWING ONLY WHEN\n");
    printf("THE GAME IS WON (A DRAW IS IMPOSSIBLE) AND HOW TO MOVE.\n");
    printf("IT HAS NO STRATEGY AT FIRST AND JUST MOVES RANDOMLY.\n");
    printf("HOWEVER, IT LEARNS FROM EACH GAME.  THUS, WINNING BECOMES\n");
    printf("MORE AND MORE DIFFICULT.  ALSO, TO HELP OFFSET YOUR\n");
    printf("INITIAL ADVANTAGE, YOU WILL NOT BE TOLD HOW TO WIN THE\n");
    printf("GAME BUT MUST LEARN THIS BY PLAYING.\n");
    printf("\nTHE NUMBERING OF THE BOARD IS AS FOLLOWS:\n");
    printf("          123\n");
    printf("          456\n");
    printf("          789\n");
    printf("\nFOR EXAMPLE, TO MOVE YOUR RIGHTMOST PAWN FORWARD,\n");
    printf("YOU WOULD TYPE 9,6 IN RESPONSE TO THE QUESTION\n");
    printf("'YOUR MOVE ?'.  SINCE I'M A GOOD SPORT, YOU'LL ALWAYS\n");
    printf("GO FIRST.\n\n");
    goto label_100;
}

int main(void) {
    gw_randomize();

    printf("%*sHEXAPAWN\n", 32, "");
    printf("%*sCREATIVE COMPUTING  MORRISTOWN, NEW JERSEY\n\n\n\n", 15, "");

    game_loop();
    return 0;
}
