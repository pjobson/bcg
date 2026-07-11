#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include "compat.h" // For BASIC compatibility functions like gw_cls(), etc. if needed.

/*
 * C17 translation of litquiz.bas
 * 
 * This program is a simple text-based quiz game. 
 * We replace the original BASIC PRINT statements with printf,
 * and the INPUT statements with scanf.
 *
 * BASIC's GOTO-based conditional jumps are mapped to standard C if-else blocks.
 * For example:
 *   43 INPUT A: IF A=3 THEN 46
 *   44 PRINT "SORRY...FIGARO WAS HIS NAME.": GOTO 50
 *   46 PRINT "VERY GOOD!  HERE'S ANOTHER."
 *   47 R=R+1
 * 
 * Becomes:
 *   scanf("%d", &a);
 *   if (a == 3) { ... } else { ... }
 */

int main(void) {
    int r = 0; // The score counter
    int a = 0; // The answer input variable

    // TAB(25) conceptually prints 25 spaces or moves to column 25. 
    // We pad with spaces to approximate this text alignment.
    printf("                         LITERATURE QUIZ\n");
    printf("               CREATIVE COMPUTING  MORRISTOWN, NEW JERSEY\n\n\n\n");
    
    printf("TEST YOUR KNOWLEDGE OF CHILDREN'S LITERATURE.\n\n");
    printf("THIS IS A MULTIPLE-CHOICE QUIZ.\n");
    printf("TYPE A 1, 2, 3, OR 4 AFTER THE QUESTION MARK.\n\n");
    printf("GOOD LUCK!\n\n\n");

    // Question 1
    printf("IN PINOCCHIO, WHAT WAS THE NAME OF THE CAT\n");
    printf("1)TIGGER, 2)CICERO, 3)FIGARO, 4)GUIPETTO\n? ");
    if (scanf("%d", &a) != 1) { a = 0; } // Handle bad input gracefully
    
    if (a == 3) {
        printf("VERY GOOD!  HERE'S ANOTHER.\n");
        r++; // Increment score
    } else {
        printf("SORRY...FIGARO WAS HIS NAME.\n");
    }
    printf("\n\n");

    // Question 2
    printf("FROM WHOSE GARDEN DID BUGS BUNNY STEAL THE CARROTS?\n");
    printf("1)MR. NIXON'S, 2)ELMER FUDD'S, 3)CLEM JUDD'S, 4)STROMBOLI'S\n? ");
    if (scanf("%d", &a) != 1) { a = 0; }
    
    if (a == 2) {
        printf("PRETTY GOOD!\n");
        r++;
    } else {
        printf("TOO BAD...IT WAS ELMER FUDD'S GARDEN.\n");
    }
    printf("\n\n");

    // Question 3
    printf("IN THE WIZARD OF OS, DOROTHY'S DOG WAS NAMED\n");
    printf("1)CICERO, 2)TRIXIA, 3)KING, 4)TOTO\n? ");
    if (scanf("%d", &a) != 1) { a = 0; }
    
    if (a == 4) {
        printf("YEA!  YOU'RE A REAL LITERATURE GIANT.\n");
        r++;
    } else {
        printf("BACK TO THE BOOKS,...TOTO WAS HIS NAME.\n");
    }
    printf("\n\n");

    // Question 4
    printf("WHO WAS THE FAIR MAIDEN WHO ATE THE POISON APPLE\n");
    printf("1)SLEEPING BEAUTY, 2)CINDERELLA, 3)SNOW WHITE, 4)WENDY\n? ");
    if (scanf("%d", &a) != 1) { a = 0; }
    
    if (a == 3) {
        printf("GOOD MEMORY!\n");
        r++;
    } else {
        printf("OH, COME ON NOW...IT WAS SNOW WHITE.\n");
    }
    printf("\n\n");

    // End-of-game score evaluation
    if (r == 4) {
        printf("WOW!  THAT'S SUPER!  YOU REALLY KNOW YOUR NURSERY\n");
        printf("YOUR NEXT QUIZ WILL BE ON 2ND CENTURY CHINESE\n");
        printf("LITERATURE (HA, HA, HA)\n");
    } else if (r < 2) {
        printf("UGH.  THAT WAS DEFINITELY NOT TOO SWIFT.  BACK TO\n");
        printf("NURSERY SCHOOL FOR YOU, MY FRIEND.\n");
    } else {
        // Score is 2 or 3
        printf("NOT BAD, BUT YOU MIGHT SPEND A LITTLE MORE TIME\n");
        printf("READING THE NURSERY GREATS.\n");
    }

    return 0; // Return success code to the operating system
}
