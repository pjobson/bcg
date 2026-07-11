// banner.c
// Translation of the classic BASIC "BANNER" to strict C17.

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "compat.h"

typedef struct {
    char ch;
    int S[7];
} FontData;

FontData font[] = {
    {' ', {0,0,0,0,0,0,0}},
    {'A', {505,37,35,34,35,37,505}},
    {'G', {125,131,258,258,290,163,101}},
    {'E', {512,274,274,274,274,258,258}},
    {'T', {2,2,2,512,2,2,2}},
    {'W', {256,257,129,65,129,257,256}},
    {'L', {512,257,257,257,257,257,257}},
    {'S', {69,139,274,274,274,163,69}},
    {'O', {125,131,258,258,258,131,125}},
    {'N', {512,7,9,17,33,193,512}},
    {'F', {512,18,18,18,18,2,2}},
    {'K', {512,17,17,41,69,131,258}},
    {'B', {512,274,274,274,274,274,239}},
    {'D', {512,258,258,258,258,131,125}},
    {'H', {512,17,17,17,17,17,512}},
    {'M', {512,7,13,25,13,7,512}},
    {'?', {5,3,2,354,18,11,5}},
    {'U', {128,129,257,257,257,129,128}},
    {'R', {512,18,18,50,82,146,271}},
    {'P', {512,18,18,18,18,18,15}},
    {'Q', {125,131,258,258,322,131,381}},
    {'Y', {8,9,17,481,17,9,8}},
    {'V', {64,65,129,257,129,65,64}},
    {'X', {388,69,41,17,41,69,388}},
    {'Z', {386,322,290,274,266,262,260}},
    {'I', {258,258,258,512,258,258,258}},
    {'C', {125,131,258,258,258,131,69}},
    {'J', {65,129,257,257,257,129,128}},
    {'1', {0,0,261,259,512,257,257}},
    {'2', {261,387,322,290,274,267,261}},
    {'*', {69,41,17,512,17,41,69}},
    {'3', {66,130,258,274,266,150,100}},
    {'4', {33,49,41,37,35,512,33}},
    {'5', {160,274,274,274,274,274,226}},
    {'6', {194,291,293,297,305,289,193}},
    {'7', {258,130,66,34,18,10,8}},
    {'8', {69,171,274,274,274,171,69}},
    {'9', {263,138,74,42,26,10,7}},
    {'=', {41,41,41,41,41,41,41}},
    {'!', {1,1,1,384,1,1,1}},
    {'0', {57,69,131,258,131,69,57}},
    {'.', {1,1,129,449,129,1,1}}
};

void trim(char *s) {
    size_t len = strlen(s);
    while (len > 0 && (s[len - 1] == '\n' || s[len - 1] == '\r')) {
        s[len - 1] = '\0';
        len--;
    }
}

void get_input(char *buf, int size) {
    if (fgets(buf, size, stdin) != NULL) {
        trim(buf);
    } else {
        buf[0] = '\0';
    }
}

void get_input_int(int *v) {
    char buf[256];
    get_input(buf, sizeof(buf));
    *v = atoi(buf);
}

int main(void) {
    int X, Y;
    char L_str[256], M_str[256], A_str[256], O_str[256];
    int G1, T, O, U, K, T1, B, I, I1, H;
    char P;
    int J_arr[10];
    int F_U;
    int S_val;
    char X_str[256];
    
    printf("HORIZONTAL? "); get_input_int(&X);
    printf("VERTICAL? "); get_input_int(&Y);
    printf("CENTERED? "); get_input(L_str, sizeof(L_str));
    
    G1 = 0;
    if (strlen(L_str) > 0 && L_str[0] > 'P') G1 = 1;
    
    printf("CHARACTER (TYPE 'ALL' IF YOU WANT CHARACTER BEING PRINTED)? ");
    get_input(M_str, sizeof(M_str));
    
    printf("STATEMENT? ");
    get_input(A_str, sizeof(A_str));
    
    printf("SET PAGE? ");
    get_input(O_str, sizeof(O_str));
    
    for (T = 0; T < (int)strlen(A_str); T++) {
        P = A_str[T];
        if (P == ' ') {
            for (H = 1; H <= 7 * X; H++) printf("\n");
            continue;
        }
        
        for (O = 0; O < (int)(sizeof(font)/sizeof(font[0])); O++) {
            if (font[O].ch == P) {
                if (strcmp(M_str, "ALL") == 0) {
                    X_str[0] = P;
                    X_str[1] = '\0';
                } else {
                    strcpy(X_str, M_str);
                }
                
                for (U = 0; U < 7; U++) {
                    S_val = font[O].S[U];
                    F_U = 0;
                    
                    if (S_val != 0) {
                        for (K = 8; K >= 0; K--) {
                            if ((1 << K) < S_val) {
                                J_arr[9 - K] = 1;
                                S_val = S_val - (1 << K);
                                if (S_val == 1) {
                                    F_U = 9 - K;
                                    break;
                                }
                            } else {
                                J_arr[9 - K] = 0;
                            }
                        }
                    }
                    
                    for (T1 = 1; T1 <= X; T1++) {
                        int tab_val = (int)(((63.0 - 4.5 * Y) * G1) / strlen(X_str) + 1);
                        for (I = 1; I < tab_val; I++) printf(" ");
                        
                        for (B = 1; B <= F_U; B++) {
                            if (J_arr[B] == 0) {
                                for (I = 1; I <= Y; I++) {
                                    for (I1 = 1; I1 <= (int)strlen(X_str); I1++) printf(" ");
                                }
                            } else {
                                for (I = 1; I <= Y; I++) {
                                    printf("%s", X_str);
                                }
                            }
                        }
                        printf("\n");
                    }
                }
                
                for (H = 1; H <= 2 * X; H++) printf("\n");
                break;
            }
        }
    }
    
    for (H = 1; H <= 75; H++) printf("\n");
    return 0;
}
