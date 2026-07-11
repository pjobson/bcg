#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "compat.h"

float D[6];
char *L_str_arr[6] = {"", "SUPERB", "GOOD", "FAIR", "POOR", "AWFUL"};

int Z_var = 0;
int Z1 = 0;
float C = 0;
float L = 1;
int A = 0;
char A_str[256];
char B_str[256];

float fn_A(void) {
    return (float)((int)(gw_rnd() * 2.0f + 1.0f));
}

float fn_D(void) {
    return 4.5f + L / 6.0f - (D[1] + D[2]) * 2.5f + 4.0f * D[4] + 2.0f * D[5] - (D[3] * D[3]) / 120.0f - (float)A;
}

float fn_C(void) {
    return fn_D() * gw_rnd();
}

void get_yes_no(void) {
L1930:
    if (!fgets(A_str, sizeof(A_str), stdin)) exit(0);
    A_str[strcspn(A_str, "\n")] = 0;
    if (strcmp(A_str, "YES") == 0 || strcmp(A_str, "yes") == 0) {
        Z1 = 1;
        return;
    }
    if (strcmp(A_str, "NO") == 0 || strcmp(A_str, "no") == 0) {
        Z1 = 2;
        return;
    }
    printf("INCORRECT ANSWER - - PLEASE TYPE 'YES' OR 'NO'.\n");
    goto L1930;
}

void do_job(void) {
    float B_val = 3.0f / (float)A * gw_rnd();
    if (B_val < 0.37f) C = 0.5f;
    else if (B_val < 0.5f) C = 0.4f;
    else if (B_val < 0.63f) C = 0.3f;
    else if (B_val < 0.87f) C = 0.2f;
    else C = 0.1f;
    
    int T = (int)(10.0f * C + 0.2f);
    printf("THE %s%s DID A %s JOB.\n", A_str, B_str, L_str_arr[T]);
    
    if (T < 4) goto L1900;
    if (T == 5) goto L1870;
    
    if ((int)fn_A() == 1) goto L1830;
    goto L1850;

L1870:
    if (strcmp(A_str, "TOREAD") == 0) goto L1890;
    printf("%d OF THE HORSES OF THE %s%s KILLED.\n", (int)fn_A(), A_str, B_str);
L1890:
    printf("%d OF THE %s%s KILLED.\n", (int)fn_A(), A_str, B_str);
    goto L1900;

L1830:
    printf("ONE OF THE %s%s WAS KILLED.\n", A_str, B_str);
    goto L1900;
    
L1850:
    printf("NO %s%s WERE KILLED.\n", A_str, B_str);

L1900:
    printf("\n");
}

int main(void) {
    gw_randomize();
    
    printf("%34sBULL\n", "");
    printf("%15sCREATIVE COMPUTING  MORRISTOWN, NEW JERSEY\n", "");
    printf("\n\n\n");
    
    L = 1;
    
    printf("DO YOU WANT INSTRUCTIONS? ");
    char Z_str[256];
    if (fgets(Z_str, sizeof(Z_str), stdin)) {
        Z_str[strcspn(Z_str, "\n")] = 0;
    }
    if (strcmp(Z_str, "NO") == 0 || strcmp(Z_str, "no") == 0) goto L400;
    
    printf("HELLO, ALL YOU BLOODLOVERS AND AFICIONADOS.\n");
    printf("HERE IS YOUR BIG CHANCE TO KILL A BULL.\n\n");
    printf("ON EACH PASS OF THE BULL, YOU MAY TRY\n");
    printf("0 - VERONICA (DANGEROUS INSIDE MOVE OF THE CAPE)\n");
    printf("1 - LESS DANGEROUS OUTSIDE MOVE OF THE CAPE\n");
    printf("2 - ORDINARY SWIRL OF THE CAPE.\n\n");
    printf("INSTEAD OF THE ABOVE, YOU MAY TRY TO KILL THE BULL\n");
    printf("ON ANY TURN: 4 (OVER THE HORNS), 5 (IN THE CHEST).\n");
    printf("BUT IF I WERE YOU,\n");
    printf("I WOULDN'T TRY IT BEFORE THE SEVENTH PASS.\n\n");
    printf("THE CROWD WILL DETERMINE WHAT AWARD YOU DESERVE\n");
    printf("(POSTHUMOUSLY IF NECESSARY).\n");
    printf("THE BRAVER YOU ARE, THE BETTER THE AWARD YOU RECIEVE.\n\n");
    printf("THE BETTER THE JOB THE PICADORES AND TOREADORES DO,\n");
    printf("THE BETTER YOUR CHANCES ARE.\n");

L400:
    printf("\n\n");
    for (int i = 0; i < 6; i++) D[i] = 0;
    D[5] = 1;
    D[4] = 1;
    
    A = (int)(gw_rnd() * 5.0f + 1.0f);
    printf("YOU HAVE DRAWN A %s BULL.\n", L_str_arr[A]);
    
    if (A > 4) goto L530;
    if (A < 2) goto L550;
    goto L570;

L530:
    printf("YOU'RE LUCKY.\n");
    goto L570;
L550:
    printf("GOOD LUCK.  YOU'LL NEED IT.\n\n");

L570:
    printf("\n");
    strcpy(A_str, "PICADO");
    strcpy(B_str, "RES");
    do_job();
    D[1] = C;
    
    strcpy(A_str, "TOREAD");
    strcpy(B_str, "ORES");
    do_job();
    D[2] = C;
    
    printf("\n\n");

L660:
    if (Z_var == 1) goto L1310;
    D[3] = D[3] + 1;
    printf("PASS NUMBER %d\n", (int)D[3]);
    
    if (D[3] < 3) goto L760;
    printf("HERE COMES THE BULL.  TRY FOR A KILL? ");
    get_yes_no();
    if (Z1 == 1) goto L1130;
    
    printf("CAPE MOVE? ");
    goto L800;

L760:
    printf("THE BULL IS CHARGING AT YOU!  YOU ARE THE MATADOR--\n");
    printf("DO YOU WANT TO KILL THE BULL? ");
    get_yes_no();
    if (Z1 == 1) goto L1130;
    printf("WHAT MOVE DO YOU MAKE WITH THE CAPE? ");

L800:;
    char input[256];
    float E;
    if (fgets(input, sizeof(input), stdin)) E = (float)atof(input);
    else E = 0;
    
    if (E != (int)fabs(E)) goto L830;
    if (E < 3) goto L850;
L830:
    printf("DON'T PANIC, YOU IDIOT!  PUT DOWN A CORRECT NUMBER\n");
    goto L800;
L850:
    float M = 0;
    if (E == 0) M = 3;
    else if (E == 1) M = 2;
    else M = 0.5f;
    
    L = L + M;
    float F = (6.0f - A + M / 10.0f) * gw_rnd() / ((D[1] + D[2] + D[3] / 10.0f) * 5.0f);
    if (F < 0.51f) goto L660;
    
L960:
    printf("THE BULL HAS GORED YOU!\n");
L970:
    if ((int)fn_A() == 1) goto L980; else goto L1010;
L980:
    printf("YOU ARE DEAD.\n");
    D[4] = 1.5f;
    goto L1310;
L1010:
    printf("YOU ARE STILL ALIVE.\n\n");
    printf("DO YOU RUN FROM THE RING? ");
    get_yes_no();
    if (Z1 == 2) goto L1070;
    printf("COWARD\n");
    D[4] = 0;
    goto L1310;
L1070:
    printf("YOU ARE BRAVE.  STUPID, BUT BRAVE.\n");
    if ((int)fn_A() == 1) {
        D[4] = 2;
        goto L660; 
    }
    printf("YOU ARE GORED AGAIN!\n");
    goto L970;

L1130:
    Z_var = 1;
    printf("\n\nIT IS THE MOMENT OF TRUTH.\n\n");
    printf("HOW DO YOU TRY TO KILL THE BULL? ");
    int H = 0;
    if (fgets(input, sizeof(input), stdin)) H = atoi(input);
    if (H == 4) goto L1230;
    if (H == 5) goto L1230;
    printf("YOU PANICKED.  THE BULL GORED YOU.\n");
    goto L970;

L1230:;
    float K = (6.0f - A) * 10.0f * gw_rnd() / ((D[1] + D[2]) * 5.0f * D[3]);
    
    if (0 == 4) goto L1290;
    
    if (K > 0.2f) goto L960;
L1260:
    printf("YOU KILLED THE BULL!\n");
    D[5] = 2;
    goto L1320;
L1290:
    if (K > 0.8f) goto L960;
    goto L1260;

L1310:
    printf("\n");
L1320:
    printf("\n\n");
    if (D[4] != 0) goto L1390;
    printf("THE CROWD BOOS FOR TEN MINUTES.  IF YOU EVER DARE TO SHOW\n");
    printf("YOUR FACE IN A RING AGAIN, THEY SWEAR THEY WILL KILL YOU--\n");
    printf("UNLES THE BULL DOES FIRST.\n");
    goto L1580;

L1390:
    if (D[4] != 2) goto L1430;
    printf("THE CROWD CHEERS WILDLY!\n");
    goto L1450;
L1430:
    if (D[5] != 2) goto L1450;
    printf("THE CROWD CHEERS!\n\n");

L1450:
    printf("THE CROWD AWARDS YOU\n");
    float fnc_val = fn_C();
    if (fnc_val < 2.4f) goto L1570;
    if (fnc_val < 4.9f) goto L1550;
    if (fnc_val < 7.4f) goto L1520;
    
    printf("OLE!  YOU ARE 'MUY HOMBRE'!! OLE!  OLE!\n");
    goto L1580;

L1520:
    printf("BOTH EARS OF THE BULL!\n");
    printf("OLE!\n");
    goto L1580;
    
L1550:
    printf("ONE EAR OF THE BULL.\n");
    goto L1580;

L1570:
    printf("NOTHING AT ALL.\n");

L1580:
    printf("\nADIOS\n\n\n\n");

    return 0;
}
