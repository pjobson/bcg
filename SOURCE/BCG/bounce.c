#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include "compat.h"

int main(void) {
    gw_randomize();
    
    printf("%33sBOUNCE\n", "");
    printf("%15sCREATIVE COMPUTING  MORRISTOWN, NEW JERSEY\n", "");
    printf("\n\n\n");
    
    float T_arr[22] = {0};
    
    printf("THIS SIMULATION LETS YOU SPECIFY THE INITIAL VELOCITY\n");
    printf("OF A BALL THROWN STRAIGHT UP, AND THE COEFFICIENT OF\n");
    printf("ELASTICITY OF THE BALL.  PLEASE USE A DECIMAL FRACTION\n");
    printf("COEFFICIENCY (LESS THAN 1).\n\n");
    printf("YOU ALSO SPECIFY THE TIME INCREMENT TO BE USED IN\n");
    printf("'STROBING' THE BALL'S FLIGHT (TRY .1 INITIALLY).\n\n");
    
    char input[256];
    float S2, V, C;

L135:
    printf("TIME INCREMENT (SEC)? ");
    if (!fgets(input, sizeof(input), stdin)) return 0;
    S2 = (float)atof(input);
    printf("\n");
    
    printf("VELOCITY (FPS)? ");
    if (!fgets(input, sizeof(input), stdin)) return 0;
    V = (float)atof(input);
    printf("\n");
    
    printf("COEFFICIENT? ");
    if (!fgets(input, sizeof(input), stdin)) return 0;
    C = (float)atof(input);
    printf("\n");
    
    printf("FEET\n\n");
    
    int S1 = (int)(70.0f / (V / (16.0f * S2)));
    if (S1 > 20) S1 = 20;
    if (S1 < 1) S1 = 1;
    for (int I = 1; I <= S1; I++) {
        T_arr[I] = V * (float)pow(C, I - 1) / 16.0f;
    }
    
    float start_H = (float)(int)(-16.0f * pow((V / 32.0f), 2) + pow(V, 2) / 32.0f + 0.5f);
    float L = 0;
    for (float H = start_H; H >= 0.0f; H -= 0.5f) {
        int current_pos = 1;
        if ((int)H == H) {
            char num_str[16];
            snprintf(num_str, sizeof(num_str), "%d", (int)H);
            printf("%s ", num_str);
            current_pos += (int)strlen(num_str) + 1;
        } else {
            // Basic doesn't print anything here, but we should align.
        }
        
        L = 0;
        
        for (int I = 1; I <= S1; I++) {
            float max_T = T_arr[I];
            for (float T = 0.0f; T <= max_T; T += S2) {
                L = L + S2;
                float eq = -16.0f * (float)pow(T, 2) + V * (float)pow(C, I - 1) * T;
                if (fabs(H - eq) <= 0.25f) {
                    int target_tab = (int)(L / S2);
                    if (target_tab > current_pos) {
                        for (int s = 0; s < target_tab - current_pos; s++) printf(" ");
                        current_pos = target_tab;
                    }
                    printf("0");
                    current_pos++;
                }
            }
            float mid_T = T_arr[I + 1] / 2.0f;
            float max_H_next = -16.0f * (float)pow(mid_T, 2) + V * (float)pow(C, I - 1) * mid_T;
            if (max_H_next < H) {
                break;
            }
        }
        printf("\n");
    }
    
    printf(" ");
    for (int I = 1; I <= (int)((L + 1.0f) / S2) + 1; I++) {
        printf(".");
    }
    printf("\n");
    
    printf(" 0");
    int current_pos = 3; // " 0" length is 2, cursor is at pos 3
    for (int I = 1; I <= (int)(L + 0.9995f); I++) {
        int target_tab = (int)(I / S2);
        if (target_tab > current_pos) {
            for (int s = 0; s < target_tab - current_pos; s++) printf(" ");
            current_pos = target_tab;
        }
        char num_str[10];
        snprintf(num_str, sizeof(num_str), "%d", I);
        printf("%s", num_str);
        current_pos += (int)strlen(num_str);
    }
    printf("\n");
    
    int seconds_tab = (int)((L + 1.0f) / (2.0f * S2)) - 2;
    if (seconds_tab > 1) {
        for (int s = 1; s < seconds_tab; s++) printf(" ");
    }
    printf("SECONDS\n\n");
    
    goto L135;
    
    return 0;
}
