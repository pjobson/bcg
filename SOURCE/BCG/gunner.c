#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "compat.h"

// Gunner
// A C17 translation of the original GW-BASIC program.

float get_float_input(void) {
    char buf[256];
    if (fgets(buf, sizeof(buf), stdin)) {
        return strtof(buf, NULL);
    }
    return 0.0f;
}

void get_string_input(char *buf, size_t size) {
    if (fgets(buf, size, stdin)) {
        buf[strcspn(buf, "\r\n")] = '\0';
    } else {
        buf[0] = '\0';
    }
}

void game_loop(void) {
    int R = 0, Z = 0, S1 = 0, T = 0, S = 0, E = 0;
    float B = 0.0f, B2 = 0.0f, I = 0.0f, X = 0.0f;
    char Z_str[256];

label_170:
    R = (int)(40000.0f * gw_rnd() + 20000.0f);
    printf("MAXIMUM RANGE OF YOUR GUN IS %d YARDS.\n", R);
    Z = 0;
    printf("\n");
    S1 = 0;

label_200:
    T = (int)(R * (0.1f + 0.8f * gw_rnd()));
    S = 0;
    goto label_370;

label_230:
    printf("MINIMUM ELEVATION IS ONE DEGREE.\n");
    goto label_390;

label_250:
    printf("MAXIMUM ELEVATION IS 89 DEGREES.\n");
    goto label_390;

label_270:
    printf("OVER TARGET BY %d YARDS.\n", abs(E));
    goto label_390;

label_290:
    printf("SHORT OF TARGET BY %d YARDS.\n", abs(E));
    goto label_390;

label_320:
    printf("*** TARGET DESTROYED ***  %d ROUNDS OF AMMUNITION EXPENDED.\n", S);
    S1 = S1 + S;
    if (Z == 4) goto label_490;
    Z = Z + 1;
    printf("\n");
    printf("THE FORWARD OBSERVER HAS SIGHTED MORE ENEMY ACTIVITY...\n");
    goto label_200;

label_370:
    printf("DISTANCE TO THE TARGET IS %d YARDS.\n", T);
    printf("\n");

label_390:
    printf("\n");
    printf("ELEVATION? ");
    B = get_float_input();

    if (B > 89.0f) goto label_250;
    if (B < 1.0f) goto label_230;

    S = S + 1;
    if (S < 6) goto label_450;

    printf("\nBOOM !!!!   YOU HAVE JUST BEEN DESTROYED ");
    printf("BY THE ENEMY.\n\n\n\n");
    goto label_495;

label_450:
    B2 = 2.0f * B / 57.3f;
    I = R * sinf(B2);
    X = T - I;
    E = (int)X;

    if (abs(E) < 100) goto label_320;
    if (E > 100) goto label_290;
    goto label_270;

label_490:
    printf("\n\nTOTAL ROUNDS EXPENDED WERE: %d\n", S1);
    if (S1 > 18) goto label_495;
    printf("NICE SHOOTING !!\n");
    goto label_500;

label_495:
    printf("BETTER GO BACK TO FORT SILL FOR REFRESHER TRAINING!\n");

label_500:
    printf("\nTRY AGAIN (Y OR N)? ");
    get_string_input(Z_str, sizeof(Z_str));
    if (strcmp(Z_str, "Y") == 0 || strcmp(Z_str, "y") == 0) goto label_170;

    printf("\nOK.  RETURN TO BASE CAMP.\n");
}

int main(void) {
    gw_randomize();

    printf("%*sGUNNER\n", 30, "");
    printf("%*sCREATIVE COMPUTING  MORRISTOWN, NEW JERSEY\n\n\n\n", 15, "");

    printf("YOU ARE THE OFFICER-IN-CHARGE, GIVING ORDERS TO A GUN\n");
    printf("CREW, TELLING THEM THE DEGREES OF ELEVATION YOU ESTIMATE\n");
    printf("WILL PLACE A PROJECTILE ON TARGET.  A HIT WITHIN 100 YARDS\n");
    printf("OF THE TARGET WILL DESTROY IT.\n\n");

    game_loop();
    return 0;
}
