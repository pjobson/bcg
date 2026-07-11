#include <stdio.h>
#include <string.h>
#include "compat.h"

/* 
 * ============================================================================
 * GW-BASIC to C17 Translation: suite.bas
 * ============================================================================
 * In C17, we structure our code inside functions. The main() function is the
 * entry point of the program.
 *
 * C uses curly braces {} to define blocks of code for if-statements, instead 
 * of the 'then' ... 'endif' keywords used in basic.
 * 
 * Also, instead of the 'select case' construct, C provides the 'switch' 
 * statement. Note that 'switch' in C only works on integer and character types.
 * For floating point or string comparisons, we must use a series of 
 * if / else if / else statements along with functions like strcmp() from <string.h>.
 * ============================================================================
 */

int main(void) {
    // 1: if 1 then print "hi": print "lo"
    // In C, non-zero values (like 1) are considered 'true'.
    if (1) { 
        printf("hi\n"); 
        printf("lo\n"); 
    }

    // 2: if 1 then print "this": print "that" else print "what ?"
    if (1) { 
        printf("this\n"); 
        printf("that\n"); 
    } else { 
        printf("what ?\n"); 
    }

    // 3: if 0 then print "help": print "yours" else print "mine"
    // 0 is considered 'false' in C.
    if (0) { 
        printf("help\n"); 
        printf("yours\n"); 
    } else { 
        printf("mine\n"); 
    }

    // 4: if 1 then print "blue" else print "yellow": print "orange"
    // In GW-BASIC, a colon separates statements on the same line.
    // If it comes after the ELSE, all statements after it belong to the ELSE block.
    if (1) { 
        printf("blue\n"); 
    } else { 
        printf("yellow\n"); 
        printf("orange\n"); 
    }

    // 5: if 0 then print "brown" else print "fucia": print "azure"
    if (0) { 
        printf("brown\n"); 
    } else { 
        printf("fucia\n"); 
        printf("azure\n"); 
    }

    // 6: if 1 then print "bark": print "mark" else print "zark": print "flark" endif
    if (1) { 
        printf("bark\n"); 
        printf("mark\n"); 
    } else { 
        printf("zark\n"); 
        printf("flark\n"); 
    }

    // 7: if 0 then print "whoops": print "whapps" else print "paps": print "maps" endif
    if (0) { 
        printf("whoops\n"); 
        printf("whapps\n"); 
    } else { 
        printf("paps\n"); 
        printf("maps\n"); 
    }

    // 8-13: Multiline if-statement in BASIC translates naturally to C block
    if (1) {
        printf("this is 1\n");
        printf("this is 2\n");
    }

    // 15-25: Multiline if-else
    if (1) {
        printf("this is 3\n");
        printf("this is 4\n");
    } else {
        printf("this is 5\n");
        printf("this is 6\n");
    }

    // 27-37
    if (0) {
        printf("this is 7\n");
        printf("this is 8\n");
    } else {
        printf("this is 9\n");
        printf("this is 10\n");
    }

    // 39-57: Nested if-else statements
    // Proper indentation helps readability in C.
    if (1) {
        printf("yes\n");
        if (3) {
            printf("no\n");
        } else {
            printf("why\n");
        }
    } else {
        printf("no no\n");
        if (0) {
            printf("who\n");
        } else {
            printf("what\n");
        }
    }

    // 59: if 1 then print "wild" else if 2 then print "bite" else print "camping"
    if (1) {
        printf("wild\n");
    } else if (2) {
        printf("bite\n");
    } else {
        printf("camping\n");
    }

    // 61-65: Cascading inline if statements
    if (1) {
        printf("carp\n");
        if (1) {
            printf("bat\n");
            if (1) {
                printf("steelhead\n");
            }
        }
    }

    // 67-72: if 1 then print "adder" else ...
    if (1) {
        printf("adder\n");
    } else {
        printf("whatchacallit\n");
        printf("smack\n");
    }

    // 74-79
    if (0) {
        printf("last\n");
    } else {
        printf("yep\n");
        printf("howsit\n");
    }

    // 81-88: select 1
    // The switch statement tests the value of an integer expression.
    // The 'break' keyword is crucial; it prevents "fall-through" to the next case.
    switch (1) {
        case 1: printf("one\n"); break;
        case 2: printf("two\n"); break;
        case 3: printf("three\n"); break;
        default: printf("something\n"); break; // 'default' acts like 'other' in basic
    }

    // 90-97: select 2
    switch (2) {
        case 1: printf("one\n"); break;
        case 2: printf("two\n"); break;
        case 3: printf("three\n"); break;
        default: printf("something\n"); break;
    }

    // 99-106: select 3
    switch (3) {
        case 1: printf("one\n"); break;
        case 2: printf("two\n"); break;
        case 3: printf("three\n"); break;
        default: printf("something\n"); break;
    }

    // 108-115: select 4
    switch (4) {
        case 1: printf("one\n"); break;
        case 2: printf("two\n"); break;
        case 3: printf("three\n"); break;
        default: printf("something\n"); break;
    }

    // 117-124: select 234
    switch (234) {
        case 1: printf("one\n"); break;
        case 2: printf("two\n"); break;
        case 3: printf("three\n"); break;
        default: printf("something\n"); break;
    }

    // 126-132: select 10 (no 'other' case here)
    switch (10) {
        case 1: printf("one\n"); break;
        case 2: printf("two\n"); break;
        case 3: printf("three\n"); break;
    }
    printf("and after\n");

    // 135-142: select "fork"
    // C switch statements do not support strings. We use strcmp to compare them.
    // strcmp returns 0 if the strings are identical.
    {
        const char *sel = "fork";
        if (strcmp(sel, "knife") == 0) {
            printf("its a knife\n");
        } else if (strcmp(sel, "spoon") == 0) {
            printf("its a spoon\n");
        } else if (strcmp(sel, "fork") == 0) {
            printf("its a fork\n");
        } else {
            printf("don't know what it is\n");
        }
    }

    // 144-150: select 1.2
    // C switch statements do not support floats. We use if/else logic instead.
    {
        double sel = 1.2;
        if (sel == 1.1) {
            printf("point 1\n");
        } else if (sel == 1.2) {
            printf("point 2\n");
        } else if (sel == 1.3) {
            printf("point 3\n");
        }
    }

    // 152: Inline select statement translated to standard block
    switch (1) {
        case 1: printf("one\n"); break;
        case 2: printf("two\n"); break;
        case 3: printf("three\n"); break;
    }

    return 0; // Return 0 indicates the program executed successfully.
}
