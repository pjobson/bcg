#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "compat.h"

// Globals from BASIC
int P[16][12]; // P[I][J] is Jth card in hand I
int Q_total[16]; // Q[I] is total of hand I
int C_deck[53]; // C is the deck
int D_deck[53]; // D is the discard pile
int T[8]; // Total for player I
float S[8]; // Total this hand for player I
float B[16]; // Bet for hand I
int R[16]; // Length of P[I][*]
float Z_bet[8]; // Temp bets

int D_idx, C_idx;
char D_str[] = "N A  2  3  4  5  6  7N 8  9 10  J  Q  K";
char I_str[] = "H,S,D,/,";
int N;
int D1;
int X;

void sub_get_card(void) {
    if (C_idx < 52) {
        X = C_deck[C_idx];
        C_idx++;
        return;
    }
    printf("RESHUFFLING\n");
    for (int d = D_idx; d >= 1; d--) {
        C_idx--;
        C_deck[C_idx] = D_deck[d];
    }
    for (int c1 = 52; c1 >= C_idx; c1--) {
        int c2 = (int)(gw_rnd() * (c1 - C_idx + 1)) + C_idx;
        int c3 = C_deck[c2];
        C_deck[c2] = C_deck[c1];
        C_deck[c1] = c3;
    }
    X = C_deck[C_idx];
    C_idx++;
}

void sub_add_card_to_total(int *Q, int X_val) {
    int X1 = X_val;
    if (X1 > 10) X1 = 10;
    int Q1 = *Q + X1;
    if (*Q >= 11) {
        *Q = Q1 - (*Q <= 21 && Q1 > 21 ? 1 : 0);
    } else {
        if (X_val > 1) {
            *Q = Q1 - 11 * (Q1 >= 11);
        } else {
            *Q = *Q + 11;
        }
    }
    if (*Q >= 33) {
        *Q = -1;
    }
}

void sub_evaluate_hand(int I) {
    int Q = 0;
    for (int Q2 = 1; Q2 <= R[I]; Q2++) {
        sub_add_card_to_total(&Q, P[I][Q2]);
    }
    Q_total[I] = Q;
}

void sub_print_card(int x) {
    int pos = 3 * x - 2;
    char sub[4];
    strncpy(sub, D_str + pos - 1, 3);
    sub[3] = '\0';
    printf("%s  ", sub);
}

void sub_print_card_alt(int x) {
    int pos = 3 * x - 1;
    char sub[3];
    strncpy(sub, D_str + pos - 1, 2);
    sub[2] = '\0';
    printf(" %s   ", sub);
}

void sub_discard_row(int I) {
    while (R[I] != 0) {
        D_idx++;
        D_deck[D_idx] = P[I][R[I]];
        R[I]--;
    }
}

void sub_add_card_to_row(int I, int *Q) {
    R[I]++;
    P[I][R[I]] = X;
    *Q = Q_total[I];
    sub_add_card_to_total(Q, X);
    Q_total[I] = *Q;
    if (*Q < 0) {
        printf("...BUSTED\n");
        sub_discard_row(I);
    }
}

int adjust_AA(int val) {
    return val + 11 * (val >= 22);
}

void sub_print_total(int I) {
    printf("\n");
    int AA = adjust_AA(Q_total[I]);
    printf("TOTAL IS %d\n", AA);
}

int sub_read_reply(int H1) {
    char H_str[100];
    while(1) {
        gw_inkey(); // flush? well gw_inkey reads one key, let's just use fgets
        fgets(H_str, sizeof(H_str), stdin);
        char c = H_str[0];
        for (int H = 1; H <= H1; H += 2) {
            if (c == I_str[H - 1]) {
                return (H + 1) / 2;
            }
        }
        char temp1[10], temp2[3];
        strncpy(temp1, I_str, H1 - 1); temp1[H1 - 1] = '\0';
        strncpy(temp2, I_str + H1 - 1, 2); temp2[2] = '\0';
        printf("TYPE %s OR %s PLEASE", temp1, temp2);
    }
}

void sub_play_hand(int I) {
    int H1 = 5;
    int H = sub_read_reply(H1);
    while (1) {
        if (H == 2) {
            sub_print_total(I);
            return;
        } else if (H == 1) { // HIT
            sub_get_card();
            printf("RECEIVED A");
            sub_print_card(X);
            int Q = Q_total[I];
            sub_add_card_to_row(I, &Q);
            if (Q < 0) {
                return;
            }
            printf("HIT");
            H1 = 3;
            H = sub_read_reply(H1);
        } else if (H == 3) { // DOUBLE DOWN
            sub_get_card();
            B[I] = B[I] * 2;
            printf("RECEIVED A");
            sub_print_card(X);
            int Q = Q_total[I];
            sub_add_card_to_row(I, &Q);
            if (Q > 0) {
                sub_print_total(I);
            }
            return;
        }
    }
}


int main(int argc, char** argv) {
    gw_randomize();
    printf("%31sBLACK JACK\n", "");
    printf("%15sCREATIVE COMPUTING  MORRISTOWN, NEW JERSEY\n", "");
    printf("\n\n\n");

    for (int I = 1; I <= 13; I++) {
        for (int J = 4 * I - 3; J <= 4 * I; J++) {
            D_deck[J] = I;
        }
    }
    D_idx = 52;
    C_idx = 53;

    char H_str[100];
    printf("DO YOU WANT INSTRUCTIONS?");
    fgets(H_str, sizeof(H_str), stdin);
    if (H_str[0] != 'N' && H_str[0] != 'n') {
        printf("THIS IS THE GAME OF 21. AS MANY AS 7 PLAYERS MAY PLAY THE\n");
        printf("GAME. ON EACH DEAL, BETS WILL BE ASKED FOR, AND THE\n");
        printf("PLAYERS' BETS SHOULD BE TYPED IN. THE CARDS WILL THEN BE\n");
        printf("DEALT, AND EACH PLAYER IN TURN PLAYS HIS HAND. THE\n");
        printf("FIRST RESPONSE SHOULD BE EITHER 'D', INDICATING THAT THE\n");
        printf("PLAYER IS DOUBLING DOWN, 'S', INDICATING THAT HE IS\n");
        printf("STANDING, 'H', INDICATING HE WANTS ANOTHER CARD, OR '/',\n");
        printf("INDICATING THAT HE WANTS TO SPLIT HIS CARDS. AFTER THE\n");
        printf("INITIAL RESPONSE, ALL FURTHER RESPONSES SHOULD BE 'S' OR\n");
        printf("'H', UNLESS THE CARDS WERE SPLIT, IN WHICH CASE DOUBLING\n");
        printf("DOWN IS AGAIN PERMITTED. IN ORDER TO COLLECT FOR\n");
        printf("BLACKJACK, THE INITIAL RESPONSE SHOULD BE 'S'.\n");
    }

input_n:
    printf("NUMBER OF PLAYERS?");
    if (!fgets(H_str, sizeof(H_str), stdin)) return 0;
    N = atoi(H_str);
    printf("\n");
    if (N < 1 || N > 7) goto input_n;

    for (int I = 1; I <= 8; I++) T[I] = 0;
    D1 = N + 1;

main_loop:
    if (2 * D1 + C_idx >= 52) {
        // reshuffle logic from line 120
        printf("RESHUFFLING\n");
        for (int d = D_idx; d >= 1; d--) {
            C_idx--;
            C_deck[C_idx] = D_deck[d];
        }
        for (int c1 = 52; c1 >= C_idx; c1--) {
            int c2 = (int)(gw_rnd() * (c1 - C_idx + 1)) + C_idx;
            int c3 = C_deck[c2];
            C_deck[c2] = C_deck[c1];
            C_deck[c1] = c3;
        }
    }
    if (C_idx == 2) C_idx--;
    for (int I = 1; I <= N; I++) Z_bet[I] = 0;
    for (int I = 1; I <= 15; I++) B[I] = 0;
    for (int I = 1; I <= 15; I++) Q_total[I] = 0;
    for (int I = 1; I <= 7; I++) S[I] = 0;
    for (int I = 1; I <= 15; I++) R[I] = 0;

input_bets:
    printf("BETS:\n");
    for (int I = 1; I <= N; I++) {
        printf("#%d?", I);
        if (!fgets(H_str, sizeof(H_str), stdin)) return 0;
        Z_bet[I] = atof(H_str);
    }
    for (int I = 1; I <= N; I++) {
        if (Z_bet[I] <= 0 || Z_bet[I] > 500) goto input_bets;
        B[I] = Z_bet[I];
    }

    printf("PLAYER");
    for (int I = 1; I <= N; I++) {
        printf("%d   ", I);
    }
    printf("DEALER\n");

    for (int J = 1; J <= 2; J++) {
        printf("     ");
        for (int I = 1; I <= D1; I++) {
            sub_get_card();
            P[I][J] = X;
            if (J == 1 || I <= N) {
                sub_print_card_alt(X);
            }
        }
        printf("\n");
    }

    for (int I = 1; I <= D1; I++) {
        R[I] = 2;
    }

    if (P[D1][1] <= 1) { // ACE is 1 maybe? "IF P(D1,1)>1 THEN 2240" means it's an Ace
        printf("ANY INSURANCE?");
        fgets(H_str, sizeof(H_str), stdin);
        if (H_str[0] == 'Y' || H_str[0] == 'y') {
        input_ins:
            printf("INSURANCE BETS\n");
            for (int I = 1; I <= N; I++) {
                printf("#%d?", I);
                fgets(H_str, sizeof(H_str), stdin);
                Z_bet[I] = atof(H_str);
            }
            for (int I = 1; I <= N; I++) {
                if (Z_bet[I] < 0 || Z_bet[I] > B[I] / 2) goto input_ins;
            }
            for (int I = 1; I <= N; I++) {
                S[I] = Z_bet[I] * (3 * (-(P[D1][2] >= 10)) - 1);
            }
        }
    }

    int L1 = 1, L2 = 1;
    if (P[D1][1] == 1 && P[D1][2] > 9) { L1 = 0; L2 = 0; }
    if (P[D1][2] == 1 && P[D1][1] > 9) { L1 = 0; L2 = 0; }
    if (L1 == 0 && L2 == 0) {
        int pos = 3 * P[D1][2] - 2;
        char sub[4];
        strncpy(sub, D_str + pos - 1, 3);
        sub[3] = '\0';
        printf("\nDEALER HAS A%s IN THE HOLE FOR BLACKJACK\n", sub);
        for (int I = 1; I <= D1; I++) {
            sub_evaluate_hand(I);
        }
        goto tally;
    }

    if (P[D1][1] == 1 || P[D1][1] >= 10) {
        printf("\nNO DEALER BLACKJACK.\n");
    }

    for (int I = 1; I <= N; I++) {
    play_player:
        printf("PLAYER %d ", I);
        int H1 = 7;
        int H = sub_read_reply(H1);
        if (H == 1) { // HIT
            sub_evaluate_hand(I);
            sub_get_card();
            printf("RECEIVED A");
            sub_print_card(X);
            int Q = Q_total[I];
            sub_add_card_to_row(I, &Q);
            if (Q < 0) {
                // busted
                continue;
            }
            while(1) {
                printf("HIT");
                H = sub_read_reply(3);
                if (H == 2) { // STAND
                    sub_print_total(I);
                    break;
                } else if (H == 1) { // HIT
                    sub_get_card();
                    printf("RECEIVED A");
                    sub_print_card(X);
                    Q = Q_total[I];
                    sub_add_card_to_row(I, &Q);
                    if (Q < 0) break;
                }
            }
        } else if (H == 2) { // STAND
            sub_evaluate_hand(I);
            if (Q_total[I] == 21) {
                printf("BLACKJACK\n");
                S[I] += 1.5 * B[I];
                B[I] = 0;
                sub_discard_row(I);
            } else {
                sub_print_total(I);
            }
        } else if (H == 3) { // DOUBLE DOWN
            sub_evaluate_hand(I);
            sub_get_card();
            B[I] = B[I] * 2;
            printf("RECEIVED A");
            sub_print_card(X);
            int Q = Q_total[I];
            sub_add_card_to_row(I, &Q);
            if (Q > 0) sub_print_total(I);
        } else if (H == 4) { // SPLIT
            int l1 = P[I][1]; if (l1 > 10) l1 = 10;
            int l2 = P[I][2]; if (l2 > 10) l2 = 10;
            if (l1 != l2) {
                printf("SPLITTING NOT ALLOWED.\n");
                goto play_player;
            }
            int I1 = I + D1;
            R[I1] = 2;
            P[I1][1] = P[I][2];
            B[I + D1] = B[I];
            sub_get_card();
            printf("FIRST HAND RECEIVES A");
            sub_print_card(X);
            P[I][2] = X;
            sub_evaluate_hand(I);
            printf("\n");
            sub_get_card();
            printf("SECOND HAND RECEIVES A");
            int old_I = I;
            I = I1;
            sub_print_card(X);
            P[I][2] = X;
            sub_evaluate_hand(I);
            printf("\n");
            I = old_I;
            if (P[I][1] != 1) {
                printf("HAND 1 ");
                sub_play_hand(I);
                printf("HAND 2 ");
                sub_play_hand(I + D1);
            }
        }
    }

    sub_evaluate_hand(D1);

    int dealer_needs_play = 0;
    for (int I = 1; I <= N; I++) {
        if (R[I] > 0 || R[I + D1] > 0) {
            dealer_needs_play = 1;
            break;
        }
    }

    if (!dealer_needs_play) {
        printf("DEALER HAD A");
        X = P[D1][2];
        sub_print_card(X);
        printf(" CONCEALED.\n");
        goto tally;
    }

    int pos = 3 * P[D1][2] - 2;
    char sub[4];
    strncpy(sub, D_str + pos - 1, 3);
    sub[3] = '\0';
    printf("DEALER HAS A%s CONCEALED ", sub);
    int AA = adjust_AA(Q_total[D1]);
    printf("FOR A TOTAL OF %d\n", AA);

    if (AA <= 16) {
    dealer_hit:
        printf("DRAWS");
        sub_get_card();
        sub_print_card_alt(X);
        int Q = Q_total[D1];
        sub_add_card_to_row(D1, &Q);
        AA = adjust_AA(Q);
        if (Q > 0 && AA < 17) goto dealer_hit;
    }

    Q_total[D1] = Q_total[D1] - (Q_total[D1] < 0 ? 1 : 0) / 2;
    if (Q_total[D1] >= 0) {
        AA = adjust_AA(Q_total[D1]);
        printf("---TOTAL IS %d\n\n", AA);
    }

tally:
    printf("\n");
    for (int I = 1; I <= N; I++) {
        int AA_val = adjust_AA(Q_total[I]);
        int AB_val = adjust_AA(Q_total[I + D1]);
        int AC_val = adjust_AA(Q_total[D1]);
        
        int sgn1 = (AA_val > AC_val) - (AA_val < AC_val);
        int sgn2 = (AB_val > AC_val) - (AB_val < AC_val);
        
        S[I] = S[I] + B[I] * sgn1 + B[I + D1] * sgn2;
        B[I + D1] = 0;
        
        printf("PLAYER %d ", I);
        int sgnS = (S[I] > 0) - (S[I] < 0);
        if (sgnS < 0) printf("LOSES  ");
        else if (sgnS == 0) printf("PUSHES ");
        else printf("WINS   ");
        
        if (S[I] == 0) {
            printf("      ");
        } else {
            printf("%g ", fabs(S[I]));
        }
        
        T[I] = T[I] + S[I];
        printf("TOTAL=%d\n", T[I]);
        
        sub_discard_row(I);
        T[D1] = T[D1] - S[I];
        
        sub_discard_row(I + D1);
    }
    printf("DEALER'S TOTAL=%d\n\n", T[D1]);
    sub_discard_row(D1);
    
    goto main_loop;

    return 0;
}
