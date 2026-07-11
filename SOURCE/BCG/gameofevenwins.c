#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "compat.h"

// Game of Even Wins
// A C17 translation of the original GW-BASIC program.

void game_loop(void) {
    int R[2][6];
    int L = 0, B = 0, I = 0, A = 0, P = 0, E1 = 0, L1 = 0, E = 0, M = 0;
    
    // Initialize learning matrix
    // R stores the number of chips the computer should take for a given state.
    for (I = 0; I <= 5; I++) {
        R[1][I] = 4;
        R[0][I] = 4;
    }

label_70:
    A = 0;
    B = 0;
    // Calculate initial number of chips: an odd number between 9 and 21.
    P = (int)(((13.0 * gw_rnd() + 9.0) / 2.0)) * 2 + 1;

label_100:
    if (P == 1) goto label_530;
    printf("THERE ARE %d CHIPS ON THE BOARD.\n", P);

label_120:
    E1 = E;
    L1 = L;
    
    // E tracks if the user's chips (A) are even or odd
    E = A % 2;
    // L tracks the chips left modulo 6
    L = P % 6;

    if (R[E][L] >= P) goto label_320;
    M = R[E][L];
    if (M <= 0) goto label_370;
    
    P = P - M;
    if (M == 1) goto label_510;
    printf("COMPUTER TAKES %d CHIPS LEAVING %d ... YOUR MOVE? ", M, P);

label_220:
    B = B + M;

label_230:
    // Read user input
    {
        char input_buf[256];
        if (fgets(input_buf, sizeof(input_buf), stdin)) {
            M = (int)strtol(input_buf, NULL, 10);
        } else {
            M = 0;
        }
    }

    if (M < 1) goto label_450;
    if (M > 4) goto label_460;
    if (M > P) goto label_460;
    if (M == P) goto label_360;
    
    P = P - M;
    A = A + M;
    goto label_100;

label_320:
    if (P == 1) goto label_550;
    printf("COMPUTER TAKES %d CHIPS.\n", P);

label_340:
    R[E][L] = P;
    B = B + P;

label_360:
    if (B % 2 == 0) goto label_420;

label_370:
    printf("GAME OVER ... YOU WIN!!!\n\n");
    if (R[E][L] == 1) goto label_480;
    R[E][L] = R[E][L] - 1;
    goto label_70;

label_420:
    printf("GAME OVER ... I WIN!!!\n\n");
    goto label_70;

label_450:
    if (M == 0) goto label_570;

label_460:
    printf("%d IS AN ILLEGAL MOVE ... YOUR MOVE? ", M);
    goto label_230;

label_480:
    if (R[E1][L1] == 1) goto label_70;
    R[E1][L1] = R[E1][L1] - 1;
    goto label_70;

label_510:
    printf("COMPUTER TAKES 1 CHIP LEAVING %d ... YOUR MOVE? ", P);
    goto label_220;

label_530:
    printf("THERE IS 1 CHIP ON THE BOARD.\n");
    goto label_120;

label_550:
    printf("COMPUTER TAKES 1 CHIP.\n");
    goto label_340;

label_570:
    return;
}

int main(void) {
    char A_str[256];

    gw_randomize();

    printf("%*sGAME OF EVEN WINS\n", 28, "");
    printf("%*sCREATIVE COMPUTING  MORRISTOWN, NEW JERSEY\n\n\n", 15, "");

    printf("DO YOU WANT INSTRUCTIONS (YES OR NO)? ");
    if (fgets(A_str, sizeof(A_str), stdin)) {
        A_str[strcspn(A_str, "\r\n")] = 0;
        if (strcmp(A_str, "NO") == 0 || strcmp(A_str, "no") == 0) {
            goto start_game;
        }
    }

    printf("\nTHE GAME IS PLAYED AS FOLLOWS:\n\n");
    printf("AT THE BEGINNING OF THE GAME, A RANDOM NUMBER OF CHIPS ARE\n");
    printf("PLACED ON THE BOARD.  THE NUMBER OF CHIPS ALWAYS STARTS\n");
    printf("AS AN ODD NUMBER.  ON EACH TURN, A PLAYER MUST TAKE ONE,\n");
    printf("TWO, THREE, OR FOUR CHIPS.  THE WINNER IS THE PLAYER WHO\n");
    printf("FINISHES WITH A TOTAL NUMBER OF CHIPS THAT IS EVEN.\n");
    printf("THE COMPUTER STARTS OUT KNOWING ONLY THE RULES OF THE\n");
    printf("GAME.  IT GRADUALLY LEARNS TO PLAY WELL.  IT SHOULD BE\n");
    printf("DIFFICULT TO BEAT THE COMPUTER AFTER TWENTY GAMES IN A ROW.\n");
    printf("TRY IT!!!!\n\n");
    printf("TO QUIT AT ANY TIME, TYPE A '0' AS YOUR MOVE.\n\n");

start_game:
    game_loop();
    return 0;
}
