// amazing.c
// Translation of the classic BASIC "AMAZING" maze generator.
// Uses an array and direct goto mapping to perfectly preserve the original generation algorithm.

#include <stdio.h>
#include <stdlib.h>
#include "compat.h"

int *W;
int *V;
int H_dim, V_dim;

int w(int r, int s) { return W[r * (V_dim + 1) + s]; }
void set_w(int r, int s, int val) { W[r * (V_dim + 1) + s] = val; }
int v_arr(int r, int s) { return V[r * (V_dim + 1) + s]; }
void set_v(int r, int s, int val) { V[r * (V_dim + 1) + s] = val; }

int main(void) {
    int Q, Z, X, I, J, C, R, S;
    int x_val;
    
    gw_randomize();
    
    printf("                            AMAZING PROGRAM\n");
    printf("               CREATIVE COMPUTING  MORRISTOWN, NEW JERSEY\n\n\n\n\n");

L100:
    printf("WHAT ARE YOUR WIDTH AND LENGTH? ");
    if (scanf("%d %d", &H_dim, &V_dim) != 2) {
        // clear input
        while (getchar() != '\n');
        goto L100;
    }

    // 102 IF H<>1 AND V<>1 THEN 110
    if (H_dim != 1 && V_dim != 1) goto L110;

// 104 PRINT "MEANINGLESS DIMENSIONS.  TRY AGAIN.":GOTO 100
    printf("MEANINGLESS DIMENSIONS.  TRY AGAIN.\n");
    goto L100;

L110:
    W = (int*)calloc((H_dim + 1) * (V_dim + 1), sizeof(int));
    V = (int*)calloc((H_dim + 1) * (V_dim + 1), sizeof(int));
    printf("\n\n\n\n");

// 160 Q=0:Z=0:X=INT(RND(1)*H+1)
    Q = 0; Z = 0; X = (int)(gw_rnd() * H_dim) + 1;
// 165 FOR I=1 TO H
    for (I = 1; I <= H_dim; I++) {
        // 170 IF I=X THEN 173
        if (I == X) {
            // 173 PRINT ".  ";
            printf(".  ");
        } else {
            // 171 PRINT ".--";:GOTO 180
            printf(".--");
        }
    }
// 190 PRINT "."
    printf(".\n");

// 195 C=1:W(X,1)=C:C=C+1
    C = 1; set_w(X, 1, C); C = C + 1;
// 200 R=X:S=1:GOTO 260
    R = X; S = 1; goto L260;

L210: // 210 IF R<>H THEN 240
    if (R != H_dim) goto L240;
// 215 IF S<>V THEN 230
    if (S != V_dim) goto L230;
// 220 R=1:S=1:GOTO 250
    R = 1; S = 1; goto L250;
L230: // 230 R=1:S=S+1:GOTO 250
    R = 1; S = S + 1; goto L250;
L240: // 240 R=R+1
    R = R + 1;
L250: // 250 IF W(R,S)=0 THEN 210
    if (w(R, S) == 0) goto L210;
L260: // 260 IF R-1=0 THEN 530
    if (R - 1 == 0) goto L530;
// 265 IF W(R-1,S)<>0 THEN 530
    if (w(R - 1, S) != 0) goto L530;
// 270 IF S-1=0 THEN 390
    if (S - 1 == 0) goto L390;
// 280 IF W(R,S-1)<>0 THEN 390
    if (w(R, S - 1) != 0) goto L390;
// 290 IF R=H THEN 330
    if (R == H_dim) goto L330;
// 300 IF W(R+1,S)<>0 THEN 330
    if (w(R + 1, S) != 0) goto L330;
// 310 X=INT(RND(1)*3+1)
    X = (int)(gw_rnd() * 3) + 1;
// 320 ON X GOTO 790,820,860
    if (X == 1) goto L790;
    if (X == 2) goto L820;
    if (X == 3) goto L860;
L330: // 330 IF S<>V THEN 340
    if (S != V_dim) goto L340;
// 334 IF Z=1 THEN 370
    if (Z == 1) goto L370;
// 338 Q=1:GOTO 350
    Q = 1; goto L350;
L340: // 340 IF W(R,S+1)<>0 THEN 370
    if (w(R, S + 1) != 0) goto L370;
L350: // 350 X=INT(RND(1)*3+1)
    X = (int)(gw_rnd() * 3) + 1;
// 360 ON X GOTO 790,820,910
    if (X == 1) goto L790;
    if (X == 2) goto L820;
    if (X == 3) goto L910;
L370: // 370 X=INT(RND(1)*2+1)
    X = (int)(gw_rnd() * 2) + 1;
// 380 ON X GOTO 790,820
    if (X == 1) goto L790;
    if (X == 2) goto L820;
L390: // 390 IF R=H THEN 470
    if (R == H_dim) goto L470;
// 400 IF W(R+1,S)<>0 THEN 470
    if (w(R + 1, S) != 0) goto L470;
// 405 IF S<>V THEN 420
    if (S != V_dim) goto L420;
// 410 IF Z=1 THEN 450
    if (Z == 1) goto L450;
// 415 Q=1:GOTO 430
    Q = 1; goto L430;
L420: // 420 IF W(R,S+1)<>0 THEN 450
    if (w(R, S + 1) != 0) goto L450;
L430: // 430 X=INT(RND(1)*3+1)
    X = (int)(gw_rnd() * 3) + 1;
// 440 ON X GOTO 790,860,910
    if (X == 1) goto L790;
    if (X == 2) goto L860;
    if (X == 3) goto L910;
L450: // 450 X=INT(RND(1)*2+1)
    X = (int)(gw_rnd() * 2) + 1;
// 460 ON X GOTO 790,860
    if (X == 1) goto L790;
    if (X == 2) goto L860;
L470: // 470 IF S<>V THEN 490
    if (S != V_dim) goto L490;
// 480 IF Z=1 THEN 520
    if (Z == 1) goto L520;
// 485 Q=1:GOTO 500
    Q = 1; goto L500;
L490: // 490 IF W(R,S+1)<>0 THEN 520
    if (w(R, S + 1) != 0) goto L520;
L500: // 500 X=INT(RND(1)*2+1)
    X = (int)(gw_rnd() * 2) + 1;
// 510 ON X GOTO 790,910
    if (X == 1) goto L790;
    if (X == 2) goto L910;
L520: // 520 GOTO 790
    goto L790;
L530: // 530 IF S-1=0 THEN 670
    if (S - 1 == 0) goto L670;
// 540 IF W(R,S-1)<>0 THEN 670
    if (w(R, S - 1) != 0) goto L670;
// 545 IF R=H THEN 610
    if (R == H_dim) goto L610;
// 547 IF W(R+1,S)<>0 THEN 610
    if (w(R + 1, S) != 0) goto L610;
// 550 IF S<>V THEN 560
    if (S != V_dim) goto L560;
// 552 IF Z=1 THEN 590
    if (Z == 1) goto L590;
// 554 Q=1:GOTO 570
    Q = 1; goto L570;
L560: // 560 IF W(R,S+1)<>0 THEN 590
    if (w(R, S + 1) != 0) goto L590;
L570: // 570 X=INT(RND(1)*3+1)
    X = (int)(gw_rnd() * 3) + 1;
// 580 ON X GOTO 820,860,910
    if (X == 1) goto L820;
    if (X == 2) goto L860;
    if (X == 3) goto L910;
L590: // 590 X=INT(RND(1)*2+1)
    X = (int)(gw_rnd() * 2) + 1;
// 600 ON X GOTO 820,860
    if (X == 1) goto L820;
    if (X == 2) goto L860;
L610: // 610 IF S<>V THEN 630
    if (S != V_dim) goto L630;
// 620 IF Z=1 THEN 660
    if (Z == 1) goto L660;
// 625 Q=1:GOTO 640
    Q = 1; goto L640;
L630: // 630 IF W(R,S+1)<>0 THEN 660
    if (w(R, S + 1) != 0) goto L660;
L640: // 640 X=INT(RND(1)*2+1)
    X = (int)(gw_rnd() * 2) + 1;
// 650 ON X GOTO 820,910
    if (X == 1) goto L820;
    if (X == 2) goto L910;
L660: // 660 GOTO 820
    goto L820;
L670: // 670 IF R=H THEN 740
    if (R == H_dim) goto L740;
// 680 IF W(R+1,S)<>0 THEN 740
    if (w(R + 1, S) != 0) goto L740;
// 685 IF S<>V THEN 700
    if (S != V_dim) goto L700;
// 690 IF Z=1 THEN 730
    if (Z == 1) goto L730;
// 695 Q=1:GOTO 830
    Q = 1; goto L830;
L700: // 700 IF W(R,S+1)<>0 THEN 730
    if (w(R, S + 1) != 0) goto L730;
// 710 X=INT(RND(1)*2+1)
    X = (int)(gw_rnd() * 2) + 1;
// 720 ON X GOTO 860,910
    if (X == 1) goto L860;
    if (X == 2) goto L910;
L730: // 730 GOTO 860
    goto L860;
L740: // 740 IF S<>V THEN 760
    if (S != V_dim) goto L760;
// 750 IF Z=1 THEN 780
    if (Z == 1) goto L780;
// 755 Q=1:GOTO 770
    Q = 1; goto L770;
L760: // 760 IF W(R,S+1)<>0 THEN 780
    if (w(R, S + 1) != 0) goto L780;
L770: // 770 GOTO 910
    goto L910;
L780: // 780 GOTO 1000
    goto L1000;
L790: // 790 W(R-1,S)=C
    set_w(R - 1, S, C);
// 800 C=C+1:V(R-1,S)=2:R=R-1
    C = C + 1; set_v(R - 1, S, 2); R = R - 1;
// 810 IF C=H*V+1 THEN 1010
    if (C == H_dim * V_dim + 1) goto L1010;
// 815 Q=0:GOTO 260
    Q = 0; goto L260;
L820: // 820 W(R,S-1)=C
    set_w(R, S - 1, C);
L830: // 830 C=C+1
    C = C + 1;
// 840 V(R,S-1)=1:S=S-1:IF C=H*V+1 THEN 1010
    set_v(R, S - 1, 1); S = S - 1; if (C == H_dim * V_dim + 1) goto L1010;
// 850 Q=0:GOTO 260
    Q = 0; goto L260;
L860: // 860 W(R+1,S)=C
    set_w(R + 1, S, C);
// 870 C=C+1:IF V(R,S)=0 THEN 880
    C = C + 1; if (v_arr(R, S) == 0) goto L880;
// 875 V(R,S)=3:GOTO 890
    set_v(R, S, 3); goto L890;
L880: // 880 V(R,S)=2
    set_v(R, S, 2);
L890: // 890 R=R+1
    R = R + 1;
// 900 IF C=H*V+1 THEN 1010
    if (C == H_dim * V_dim + 1) goto L1010;
// 905 GOTO 530
    goto L530;
L910: // 910 IF Q=1 THEN 960
    if (Q == 1) goto L960;
// 920 W(R,S+1)=C:C=C+1:IF V(R,S)=0 THEN 940
    set_w(R, S + 1, C); C = C + 1; if (v_arr(R, S) == 0) goto L940;
// 930 V(R,S)=3:GOTO 950
    set_v(R, S, 3); goto L950;
L940: // 940 V(R,S)=1
    set_v(R, S, 1);
L950: // 950 S=S+1:IF C=H*V+1 THEN 1010
    S = S + 1; if (C == H_dim * V_dim + 1) goto L1010;
// 955 GOTO 260
    goto L260;
L960: // 960 Z=1
    Z = 1;
// 970 IF V(R,S)=0 THEN 980
    if (v_arr(R, S) == 0) goto L980;
// 975 V(R,S)=3:Q=0:GOTO 1000
    set_v(R, S, 3); Q = 0; goto L1000;
L980: // 980 V(R,S)=1:Q=0:R=1:S=1:GOTO 250
    set_v(R, S, 1); Q = 0; R = 1; S = 1; goto L250;
L1000: // 1000 GOTO 210
    goto L210;

L1010: // 1010 FOR J=1 TO V
    for (J = 1; J <= V_dim; J++) {
        // 1011 PRINT "I";
        printf("I");
        // 1012 FOR I=1 TO H
        for (I = 1; I <= H_dim; I++) {
            // 1013 IF V(I,J)<2 THEN 1030
            if (v_arr(I, J) < 2) {
                // 1030 PRINT "  I";
                printf("  I");
            } else {
                // 1020 PRINT "   ";
                printf("   ");
            }
        // 1040 NEXT I
        }
        // 1041 PRINT
        printf("\n");
        // 1043 FOR I=1 TO H
        for (I = 1; I <= H_dim; I++) {
            // 1045 IF V(I,J)=0 THEN 1060
            // 1050 IF V(I,J)=2 THEN 1060
            if (v_arr(I, J) == 0 || v_arr(I, J) == 2) {
                // 1060 PRINT ":--";
                printf(":--");
            } else {
                // 1051 PRINT ":  ";
                printf(":  ");
            }
        // 1070 NEXT I
        }
        // 1071 PRINT "."
        printf(".\n");
    // 1072 NEXT J
    }

    free(W);
    free(V);
    return 0;
}
