#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "compat.h"

// Hello
// A C17 translation of the original GW-BASIC program.

void get_string_input(char *buf, size_t size) {
    if (fgets(buf, size, stdin)) {
        buf[strcspn(buf, "\r\n")] = '\0';
    } else {
        buf[0] = '\0';
    }
}

void game_loop(void) {
    char N[256], B[256], C[256], D[256], E[256], G[256];

    printf("HELLO.  MY NAME IS CREATIVE COMPUTER.\n\n\n");
    printf("WHAT'S YOUR NAME? ");
    get_string_input(N, sizeof(N));
    printf("\n");

    printf("HI THERE, %s, ARE YOU ENJOYING YOURSELF HERE? ", N);

label_40:
    get_string_input(B, sizeof(B));
    printf("\n");
    if (strcmp(B, "YES") == 0) goto label_70;
    if (strcmp(B, "NO") == 0) goto label_80;

    printf("%s, I DON'T UNDERSTAND YOUR ANSWER OF '%s'.\n", N, B);
    printf("PLEASE ANSWER 'YES' OR 'NO'.  DO YOU LIKE IT HERE? ");
    goto label_40;

label_70:
    printf("I'M GLAD TO HEAR THAT, %s.\n\n", N);
    goto label_100;

label_80:
    printf("OH, I'M SORRY TO HEAR THAT, %s. MAYBE WE CAN\n", N);
    printf("BRIGHTEN UP YOUR VISIT A BIT.\n");

label_100:
    printf("\n");
    printf("SAY, %s, I CAN SOLVE ALL KINDS OF PROBLEMS EXCEPT\n", N);
    printf("THOSE DEALING WITH GREECE.  WHAT KIND OF PROBLEMS DO\n");
    printf("YOU HAVE (ANSWER SEX, HEALTH, MONEY, OR JOB)? ");

label_125:
    get_string_input(C, sizeof(C));
    printf("\n");

    if (strcmp(C, "SEX") == 0) goto label_200;
    if (strcmp(C, "HEALTH") == 0) goto label_180;
    if (strcmp(C, "MONEY") == 0) goto label_160;
    if (strcmp(C, "JOB") == 0) goto label_145;

    printf("OH, %s, YOUR ANSWER OF %s IS GREEK TO ME.\n", N, C);
    goto label_250;

label_145:
    printf("I CAN SYMPATHIZE WITH YOU %s.  I HAVE TO WORK\n", N);
    printf("VERY LONG HOURS FOR NO PAY -- AND SOME OF MY BOSSES\n");
    printf("REALLY BEAT ON MY KEYBOARD.  MY ADVICE TO YOU, %s,\n", N);
    printf("IS TO OPEN A RETAIL COMPUTER STORE.  IT'S GREAT FUN.\n");
    goto label_250;

label_160:
    printf("SORRY, %s, I'M BROKE TOO.  WHY DON'T YOU SELL\n", N);
    printf("ENCYCLOPEADIAS OR MARRY SOMEONE RICH OR STOP EATING\n");
    printf("SO YOU WON'T NEED SO MUCH MONEY?\n");
    goto label_250;

label_180:
    printf("MY ADVICE TO YOU %s IS:\n", N);
    printf("     1.  TAKE TWO ASPRIN\n");
    printf("     2.  DRINK PLENTY OF FLUIDS (ORANGE JUICE, NOT BEER!)\n");
    printf("     3.  GO TO BED (ALONE)\n");
    goto label_250;

label_200:
    printf("IS YOUR PROBLEM TOO MUCH OR TOO LITTLE? ");
    get_string_input(D, sizeof(D));
    printf("\n");

label_210:
    if (strcmp(D, "TOO MUCH") == 0) goto label_220;
    if (strcmp(D, "TOO LITTLE") == 0) goto label_230;

    printf("DON'T GET ALL SHOOK, %s, JUST ANSWER THE QUESTION\n", N);
    printf("WITH 'TOO MUCH' OR 'TOO LITTLE'.  WHICH IS IT? ");
    get_string_input(D, sizeof(D));
    goto label_210;

label_220:
    printf("YOU CALL THAT A PROBLEM?!!  I SHOULD HAVE SUCH PROBLEMS!\n");
    printf("IF IT BOTHERS YOU, %s, TAKE A COLD SHOWER.\n", N);
    goto label_250;

label_230:
    printf("WHY ARE YOU HERE IN SUFFERN, %s?  YOU SHOULD BE\n", N);
    printf("IN TOKYO OR NEW YORK OR AMSTERDAM OR SOMEPLACE WITH SOME\n");
    printf("REAL ACTION.\n");

label_250:
    printf("\n");

label_255:
    printf("ANY MORE PROBLEMS YOU WANT SOLVED, %s? ", N);
    get_string_input(E, sizeof(E));
    printf("\n");

    if (strcmp(E, "YES") == 0) goto label_280;
    if (strcmp(E, "NO") == 0) goto label_300;

    printf("JUST A SIMPLE 'YES' OR 'NO' PLEASE, %s.\n", N);
    goto label_255;

label_280:
    printf("WHAT KIND (SEX, MONEY, HEALTH, JOB)? ");
    goto label_125;

label_300:
    printf("\nTHAT WILL BE $5.00 FOR THE ADVICE, %s.\n", N);
    printf("PLEASE LEAVE THE MONEY ON THE TERMINAL.\n");
    
    // Simulate delay
    for (volatile int I = 1; I <= 2000000; I++); 

    printf("\n\n\nDID YOU LEAVE THE MONEY? ");

label_315:
    get_string_input(G, sizeof(G));
    printf("\n");

    if (strcmp(G, "YES") == 0) goto label_350;
    if (strcmp(G, "NO") == 0) goto label_370;

    printf("YOUR ANSWER OF '%s' CONFUSES ME, %s.\n", G, N);
    printf("PLEASE RESPOND WITH 'YES' OR 'NO'.\n");
    printf("DID YOU LEAVE THE MONEY? ");
    goto label_315;

label_350:
    printf("HEY, %s??? YOU LEFT NO MONEY AT ALL!\n", N);
    printf("YOU ARE CHEATING ME OUT OF MY HARD-EARNED LIVING.\n\n");
    printf("WHAT A RIP OFF, %s!!!\n\n", N);
    goto label_385;

label_370:
    printf("THAT'S HONEST, %s, BUT HOW DO YOU EXPECT\n", N);
    printf("ME TO GO ON WITH MY PSYCHOLOGY STUDIES IF MY PATIENTS\n");
    printf("DON'T PAY THEIR BILLS?\n");

label_385:
    printf("\nTAKE A WALK, %s.\n\n\n", N);
}

int main(void) {
    printf("%*sHELLO\n", 33, "");
    printf("%*sCREATIVE COMPUTING  MORRISTOWN, NEW JERSEY\n\n\n\n", 15, "");
    
    game_loop();
    return 0;
}
