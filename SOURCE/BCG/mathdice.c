#include <stdio.h>
#include <stdlib.h>
#include "compat.h"

/*
 * C17 translation of mathdice.bas
 *
 * A simple math game asking the player to add the dots on two ASCII-art dice.
 */

int main(void) {
    int N = 0;
    int D, A = 0, T;
    int T1, T2;

    gw_randomize();

    printf("                               MATH DICE\n");
    printf("               CREATIVE COMPUTING  MORRISTOWN, NEW JERSEY\n\n\n\n");
    printf("THIS PROGRAM GENERATES SUCCESIVE PICTURES OF TWO DICE.\n");
    printf("WHEN TWO DICE AND AN EQUAL SIGN FOLLOWED BY A QUESTION\n");
    printf("MARK HAVE BEEN PRINTED, TYPE YOUR ANSWER AND THE RETURN KEY.\n");
    printf("TO CONCLUDE THE LESSON, TYPE CONTROL-C AS YOUR ANSWER.\n\n\n");

label_100:
    N = N + 1;
    D = (int)(6.0 * gw_rnd()) + 1;

    printf(" ----- \n");

    // Top row
    if (D == 1) {
        printf("I     I\n");
    } else if (D == 2 || D == 3) {
        printf("I *   I\n");
    } else {
        printf("I * * I\n");
    }

    // Middle row
    if (D == 2 || D == 4) {
        printf("I     I\n");
    } else if (D == 6) {
        printf("I * * I\n");
    } else {
        printf("I  *  I\n");
    }

    // Bottom row
    if (D == 1) {
        printf("I     I\n");
    } else if (D == 2 || D == 3) {
        printf("I   * I\n");
    } else {
        printf("I * * I\n");
    }

    printf(" ----- \n\n");

    if (N == 2) {
        goto label_500;
    }

    printf("   +\n\n");
    A = D;
    goto label_100;

label_500:
    T = D + A;
    printf("      = ? ");
    if (scanf("%d", &T1) != 1) return 0;
    
    if (T1 == T) {
        goto label_590;
    }
    
    printf("NO, COUNT THE SPOTS AND GIVE ANOTHER ANSWER.\n");
    printf("      = ? ");
    if (scanf("%d", &T2) != 1) return 0;
    
    if (T2 == T) {
        goto label_590;
    }
    
    printf("NO, THE ANSWER IS %d\n", T);
    goto label_600;

label_590:
    printf("RIGHT!\n");

label_600:
    printf("\nTHE DICE ROLL AGAIN...\n\n");
    N = 0;
    goto label_100;

    return 0;
}
