#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "compat.h"

int main(void) {
    gw_randomize();
    
    printf("%33sBOXING\n", "");
    printf("%15sCREATIVE COMPUTING  MORRISTOWN, NEW JERSEY\n", "");
    printf("\n\n\n");
    
    printf("BOXING OLYMPIC STYLE (3 ROUNDS -- 2 OUT OF 3 WINS)\n");
    
    int J_score = 0;
    int L_score = 0;
    
    printf("\nWHAT IS YOUR OPPONENT'S NAME? ");
    char J_str[256];
    if (fgets(J_str, sizeof(J_str), stdin)) {
        J_str[strcspn(J_str, "\n")] = 0;
    }
    
    printf("INPUT YOUR MAN'S NAME? ");
    char L_str[256];
    if (fgets(L_str, sizeof(L_str), stdin)) {
        L_str[strcspn(L_str, "\n")] = 0;
    }
    
    printf("DIFFERENT PUNCHES ARE: (1) FULL SWING; (2) HOOK; (3) UPPERCUT; (4) JAB.\n");
    printf("WHAT IS YOUR MANS BEST? ");
    char input[256];
    int B = 0;
    if (fgets(input, sizeof(input), stdin)) B = atoi(input);
    
    printf("WHAT IS HIS VULNERABILITY? ");
    int D = 0;
    if (fgets(input, sizeof(input), stdin)) D = atoi(input);
    
    int B1, D1;
L90:
    B1 = (int)(4.0f * gw_rnd() + 1.0f);
    D1 = (int)(4.0f * gw_rnd() + 1.0f);
    if (B1 == D1) goto L90;
    
    printf("%s'S ADVANTAGE IS %d AND VULNERABILITY IS SECRET.\n\n", J_str, B1);
    
    for (int R = 1; R <= 3; R++) {
        if (J_score >= 2) goto L1040;
        if (L_score >= 2) goto L1060;
        
        int X = 0;
        int Y = 0;
        
        printf("ROUND %d BEGINS...\n", R);
        
        for (int R1 = 1; R1 <= 7; R1++) {
            int I = (int)(10.0f * gw_rnd() + 1.0f);
            if (I > 5) goto L600;
            
            printf("%s'S PUNCH? ", L_str);
            int P = 0;
            if (fgets(input, sizeof(input), stdin)) P = atoi(input);
            
            if (P == B) X = X + 2;
            
            if (P == 1) goto L340;
            if (P == 2) goto L450;
            if (P == 3) goto L520;
            
            printf("%s JABS AT %s'S HEAD ", L_str, J_str);
            if (D1 == 4) {
                X = X + 3;
                goto L950; 
            }
            int C_val = (int)(8.0f * gw_rnd() + 1.0f);
            if (C_val < 4) {
                printf("IT'S BLOCKED.\n");
                goto L950;
            }
            X = X + 3;
            goto L950;
            
L340:
            printf("%s SWINGS AND ", L_str);
            if (D1 == 4) goto L410;
            int X3 = (int)(30.0f * gw_rnd() + 1.0f);
            if (X3 < 10) goto L410;
            printf("HE MISSES \n\n");
            if (X == 1) goto L950;
            printf("\n\n");
            goto L950; 
            
L410:
            printf("HE CONNECTS!\n");
            if (X > 35) goto L980; 
            X = X + 15;
            goto L950;
            
L450:
            printf("%s GIVES THE HOOK... ", L_str);
            if (D1 == 2) goto L480;
            int H1 = (int)(2.0f * gw_rnd() + 1.0f);
            if (H1 == 1) {
                printf("BUT IT'S BLOCKED!!!!!!!!!!!!!\n");
                goto L950;
            }
            printf("CONNECTS...\n");
L480:
            X = X + 7;
            goto L950;
            
L520:
            printf("%s TRIES AN UPPERCUT ", L_str);
            if (D1 == 3) goto L570;
            int D5 = (int)(100.0f * gw_rnd() + 1.0f);
            if (D5 < 51) goto L570;
            printf("AND IT'S BLOCKED (LUCKY BLOCK!)\n");
            goto L950;
            
L570:
            printf("AND HE CONNECTS!\n");
            X = X + 4;
            goto L950;
            
L600:;
            int J7 = (int)(4.0f * gw_rnd() + 1.0f);
            if (J7 == B1) Y = Y + 2;
            
            if (J7 == 1) goto L720;
            if (J7 == 2) goto L810;
            if (J7 == 3) goto L860;
            
            printf("%s JABS AND ", J_str);
            if (D == 4) goto L700;
            int Z4 = (int)(7.0f * gw_rnd() + 1.0f);
            if (Z4 > 4) {
                printf(" BLOOD SPILLS !!!\n");
                goto L700;
            }
            printf("IT'S BLOCKED!\n");
            goto L950;
            
L700:
            Y = Y + 5;
            goto L950;
            
L720:
            printf("%s TAKES A FULL SWING AND", J_str);
            if (D == 1) goto L770;
            int R6 = (int)(60.0f * gw_rnd() + 1.0f);
            if (R6 < 30) goto L770;
            printf(" IT'S BLOCKED!\n");
            goto L950;
            
L770:
            printf(" POW!!!!! HE HITS HIM RIGHT IN THE FACE!\n");
            if (Y > 35) goto L1010;
            Y = Y + 15;
            goto L950;
            
L810:
            printf("%s GETS %s IN THE JAW (OUCH!)\n", J_str, L_str);
            Y = Y + 7;
            printf("....AND AGAIN!\n");
            Y = Y + 5;
            if (Y > 35) goto L1010;
            printf("\n");
            
L860:
            printf("%s IS ATTACKED BY AN UPPERCUT (OH,OH)...\n", L_str);
            if (D == 3) goto L890;
            int Q4 = (int)(200.0f * gw_rnd() + 1.0f);
            if (Q4 > 75) {
                printf(" BLOCKS AND HITS %s WITH A HOOK.\n", J_str);
                X = X + 5;
                goto L950;
            }
L890:
            printf("AND %s CONNECTS...\n", J_str);
            Y = Y + 8;
            goto L950;
            
L950:
            continue;
        }
        
        if (X > Y) {
            printf("\n\n%s WINS ROUND %d\n", L_str, R);
            L_score++;
        } else {
            printf("\n\n%s WINS ROUND %d\n", J_str, R);
            J_score++;
        }
    }
    
    if (J_score >= 2) goto L1040;
    if (L_score >= 2) goto L1060;
    
    goto L1080;
    
L980:
    printf("%s IS KNOCKED COLD AND %s IS THE WINNER AND CHAMP!\n", J_str, L_str);
    goto L1080;
    
L1010:
    printf("%s IS KNOCKED COLD AND %s IS THE WINNER AND CHAMP!\n", L_str, J_str);
    goto L1080;
    
L1040:
    printf("%s WINS (NICE GOING, %s).\n", J_str, J_str);
    goto L1080;
    
L1060:
    printf("%s AMAZINGLY WINS!!\n", L_str);
    goto L1080;
    
L1080:
    printf("\n\nAND NOW GOODBYE FROM THE OLYMPIC ARENA.\n\n");
    
    return 0;
}
