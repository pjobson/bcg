// 3dplot.c
// A translation of the classic BASIC "3D PLOT" to strict C17.

#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include "compat.h" // For BASIC compatibility functions, if needed

// In BASIC: DEF FNA(Z)=30*EXP(-Z*Z/100)
// This function computes the amplitude for the 3D surface.
double fna(double z) {
    return 30.0 * exp(-(z * z) / 100.0);
}

// Function to print spaces until the desired tab column is reached.
// BASIC's TAB(N) moves to the Nth column. We treat the cursor as 0-indexed internally.
void print_tab(int *current_col, int target_col) {
    while (*current_col < target_col) {
        putchar(' ');
        (*current_col)++;
    }
}

int main(void) {
    int col = 0;
    double x, y, y1, l, val, z_val;
    int z;
    
    // 1 PRINT TAB(32);"3D PLOT"
    print_tab(&col, 32);
    printf("3D PLOT\n");
    
    // 2 PRINT TAB(15);"CREATIVE COMPUTING  MORRISTOWN, NEW JERSEY"
    col = 0;
    print_tab(&col, 15);
    printf("CREATIVE COMPUTING  MORRISTOWN, NEW JERSEY\n");
    
    // 3 PRINT:PRINT:PRINT
    printf("\n\n\n");
    
    // 100 PRINT
    printf("\n");
    
    // 110 FOR X=-30 TO 30 STEP 1.5
    for (x = -30.0; x <= 30.0; x += 1.5) {
        // 120 L=0
        l = 0.0;
        
        // 130 Y1=5*INT(SQR(900-X*X)/5)
        // Ensure we don't take sqrt of a negative number due to precision
        val = 900.0 - (x * x);
        if (val < 0.0) {
            val = 0.0;
        }
        y1 = 5.0 * floor(sqrt(val) / 5.0);
        
        col = 0; // Track cursor position on this line
        
        // 140 FOR Y=Y1 TO -Y1 STEP -5
        for (y = y1; y >= -y1; y -= 5.0) {
            // 150 Z=INT(25+FNA(SQR(X*X+Y*Y))-.7*Y)
            z_val = 25.0 + fna(sqrt(x * x + y * y)) - 0.7 * y;
            z = (int)floor(z_val);
            
            // 160 IF Z<=L THEN 190
            if (z > (int)l) {
                // 170 L=Z
                l = (double)z;
                // 180 PRINT TAB(Z);"*";
                print_tab(&col, z);
                printf("*");
                col++; // Advance past the '*' character
            }
            // 190 NEXT Y
        }
        // 200 PRINT
        printf("\n");
        // 210 NEXT X
    }
    
    // 300 END
    return 0;
}
