#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <stdbool.h>
#include "compat.h"

int main(void) {
    printf("%*sKINEMA\n", 32, "");
    printf("%*sCREATIVE COMPUTING  MORRISTOWN, NEW JERSEY\n\n\n\n", 14, "");

    while (true) {
        printf("\n\n");
        int Q = 0;
        float V = 5.0f + (float)(int)(35.0f * gw_rnd());
        
        printf("A BALL IS THROWN UPWARDS AT %.0f METERS PER SECOND.\n\n", V);
        
        // Question 1: Max Height
        float A = 0.05f * V * V;
        printf("HOW HIGH WILL IT GO (IN METERS)? ");
        char input_buf[256];
        float G_ans;
        if (!fgets(input_buf, sizeof(input_buf), stdin)) exit(0);
        if (sscanf(input_buf, "%f", &G_ans) != 1) G_ans = -9999.0f;
        
        if (fabs((G_ans - A) / A) < 0.15f) {
            printf("CLOSE ENOUGH.\n");
            Q++;
        } else {
            printf("NOT EVEN CLOSE....\n");
        }
        printf("CORRECT ANSWER IS %.2f\n\n", A);
        
        // Question 2: Return Time
        A = V / 5.0f;
        printf("HOW LONG UNTIL IT RETURNS (IN SECONDS)? ");
        if (!fgets(input_buf, sizeof(input_buf), stdin)) exit(0);
        if (sscanf(input_buf, "%f", &G_ans) != 1) G_ans = -9999.0f;
        
        if (fabs((G_ans - A) / A) < 0.15f) {
            printf("CLOSE ENOUGH.\n");
            Q++;
        } else {
            printf("NOT EVEN CLOSE....\n");
        }
        printf("CORRECT ANSWER IS %.2f\n\n", A);
        
        // Question 3: Velocity after T seconds
        float T = 1.0f + (float)(int)(2.0f * V * gw_rnd()) / 10.0f;
        A = V - 10.0f * T;
        printf("WHAT WILL ITS VELOCITY BE AFTER %.1f SECONDS? ", T);
        if (!fgets(input_buf, sizeof(input_buf), stdin)) exit(0);
        if (sscanf(input_buf, "%f", &G_ans) != 1) G_ans = -9999.0f;
        
        // If A is 0, the check ABS((G-A)/A) might divide by zero.
        // We'll mimic the original logic but guard against div-by-zero.
        bool correct = false;
        if (fabs(A) < 0.0001f) {
            correct = (fabs(G_ans - A) < 0.15f);
        } else {
            correct = (fabs((G_ans - A) / A) < 0.15f);
        }

        if (correct) {
            printf("CLOSE ENOUGH.\n");
            Q++;
        } else {
            printf("NOT EVEN CLOSE....\n");
        }
        printf("CORRECT ANSWER IS %.2f\n\n", A);
        
        printf("%d RIGHT OUT OF 3.", Q);
        if (Q < 2) {
            // Loop back to start without saying "NOT BAD."
        } else {
            printf("  NOT BAD.");
        }
    }

    return 0;
}
