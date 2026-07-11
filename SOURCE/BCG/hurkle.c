#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <stdbool.h>
#include "compat.h"

int main(void) {
    printf("%*sHURKLE\n", 32, "");
    printf("%*sCREATIVE COMPUTING  MORRISTOWN, NEW JERSEY\n\n\n\n", 14, "");

    int N = 5;
    int G = 10;

    printf("A HURKLE IS HIDING ON A %d BY %d GRID. HOMEBASE\n", G, G);
    printf("ON THE GRID IS POINT 0,0 IN THE SOUTHWEST CORNER,\n");
    printf("AND ANY POINT ON THE GRID IS DESIGNATED BY A\n");
    printf("PAIR OF WHOLE NUMBERS SEPERATED BY A COMMA. THE FIRST\n");
    printf("NUMBER IS THE HORIZONTAL POSITION AND THE SECOND NUMBER\n");
    printf("IS THE VERTICAL POSITION. YOU MUST TRY TO\n");
    printf("GUESS THE HURKLE'S GRIDPOINT. YOU GET %d TRIES.\n", N);
    printf("AFTER EACH TRY, I WILL TELL YOU THE APPROXIMATE\n");
    printf("DIRECTION TO GO TO LOOK FOR THE HURKLE.\n\n");

    while (true) {
        int A = (int)(G * gw_rnd());
        int B = (int)(G * gw_rnd());
        int K;
        bool found = false;

        for (K = 1; K <= N; K++) {
            int X, Y;
            char input_buf[256];
            
        ask_guess:
            printf("GUESS # %d ? ", K);
            if (!fgets(input_buf, sizeof(input_buf), stdin)) exit(0);
            
            // Replace comma with space if present, to parse two integers easily
            for (int i = 0; input_buf[i]; i++) {
                if (input_buf[i] == ',') input_buf[i] = ' ';
            }
            
            if (sscanf(input_buf, "%d %d", &X, &Y) != 2) {
                printf("INVALID FORMAT. USE X,Y\n");
                goto ask_guess;
            }

            if (X == A && Y == B) {
                printf("\nYOU FOUND HIM IN %d GUESSES!\n\n", K);
                printf("LET'S PLAY AGAIN, HURKLE IS HIDING.\n\n");
                found = true;
                break;
            }

            printf("GO ");
            if (Y > B) {
                printf("SOUTH");
            } else if (Y < B) {
                printf("NORTH");
            }
            if (X > A) {
                printf("WEST");
            } else if (X < A) {
                printf("EAST");
            }
            printf("\n\n");
        }

        if (!found) {
            printf("\nSORRY, THAT'S %d GUESSES.\n", N);
            printf("THE HURKLE IS AT %d,%d\n\n", A, B);
            printf("LET'S PLAY AGAIN, HURKLE IS HIDING.\n\n");
        }
    }

    return 0;
}
