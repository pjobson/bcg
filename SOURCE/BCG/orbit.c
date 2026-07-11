#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "compat.h"

/*
 * ORBIT
 *
 * A strategy game where the player tries to guess the position of an
 * invisible orbiting Romulan ship and detonate a photon bomb near it.
 *
 * C17 translation notes:
 * - Uses <math.h> for trigonometric functions (`cos`, `sqrt`, `fabs`).
 * - Floating-point angle inputs use `%lf` for `double`.
 * - The `gw_rnd` function provides a pseudo-random double in [0, 1).
 */

void clear_input(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

int main(void) {
    // Seed the random number generator
    gw_randomize();
    
    // Instructions and setup
    printf("                                 ORBIT\n");
    printf("               CREATIVE COMPUTING  MORRISTOWN, NEW JERSEY\n\n\n\n");
    
    printf("SOMEWHERE ABOVE YOUR PLANET IS A ROMULAN SHIP.\n\n");
    printf("THE SHIP IS IN A CONSTANT POLAR ORBIT.  ITS\n");
    printf("DISTANCE FROM THE CENTER OF YOUR PLANET IS FROM\n");
    printf("10,000 TO 30,000 MILES AND AT ITS PRESENT VELOCITY CAN\n");
    printf("CIRCLE YOUR PLANET ONCE EVERY 12 TO 36 HOURS.\n\n");
    printf("UNFORTUNATELY, THEY ARE USING A CLOAKING DEVICE SO\n");
    printf("YOU ARE UNABLE TO SEE THEM, BUT WITH A SPECIAL\n");
    printf("INSTRUMENT YOU CAN TELL HOW NEAR THEIR SHIP YOUR\n");
    printf("PHOTON BOMB EXPLODED.  YOU HAVE SEVEN HOURS UNTIL THEY\n");
    printf("HAVE BUILT UP SUFFICIENT POWER IN ORDER TO ESCAPE\n");
    printf("YOUR PLANET'S GRAVITY.\n\n");
    printf("YOUR PLANET HAS ENOUGH POWER TO FIRE ONE BOMB AN HOUR.\n\n");
    printf("AT THE BEGINNING OF EACH HOUR YOU WILL BE ASKED TO GIVE AN\n");
    printf("ANGLE (BETWEEN 0 AND 360) AND A DISTANCE IN UNITS OF\n");
    printf("100 MILES (BETWEEN 100 AND 300), AFTER WHICH YOUR BOMB'S\n");
    printf("DISTANCE FROM THE ENEMY SHIP WILL BE GIVEN.\n\n");
    printf("AN EXPLOSION WITHIN 5,000 MILES OF THE ROMULAN SHIP\n");
    printf("WILL DESTROY IT.\n\n");
    printf("BELOW IS A DIAGRAM TO HELP YOU VISUALIZE YOUR PLIGHT.\n\n\n");
    
    printf("                          90\n");
    printf("                    0000000000000\n");
    printf("                 0000000000000000000\n");
    printf("               000000           000000\n");
    printf("             00000                 00000\n");
    printf("            00000    XXXXXXXXXXX    00000\n");
    printf("           00000    XXXXXXXXXXXXX    00000\n");
    printf("          0000     XXXXXXXXXXXXXXX     0000\n");
    printf("         0000     XXXXXXXXXXXXXXXXX     0000\n");
    printf("        0000     XXXXXXXXXXXXXXXXXXX     0000\n");
    printf("180<== 00000     XXXXXXXXXXXXXXXXXXX     00000 ==>0\n");
    printf("        0000     XXXXXXXXXXXXXXXXXXX     0000\n");
    printf("         0000     XXXXXXXXXXXXXXXXX     0000\n");
    printf("          0000     XXXXXXXXXXXXXXX     0000\n");
    printf("           00000    XXXXXXXXXXXXX    00000\n");
    printf("            00000    XXXXXXXXXXX    00000\n");
    printf("             00000                 00000\n");
    printf("               000000           000000\n");
    printf("                 0000000000000000000\n");
    printf("                    0000000000000\n");
    printf("                         270\n\n");
    
    printf("X - YOUR PLANET\n");
    printf("O - THE ORBIT OF THE ROMULAN SHIP\n\n");
    printf("ON THE ABOVE DIAGRAM, THE ROMULAN SHIP IS CIRCLING\n");
    printf("COUNTERCLOCKWISE AROUND YOUR PLANET.  DON'T FORGET THAT\n");
    printf("WITHOUT SUFFICIENT POWER THE ROMULAN SHIP'S ALTITUDE\n");
    printf("AND ORBITAL RATE WILL REMAIN CONSTANT.\n\n");
    printf("GOOD LUCK.  THE FEDERATION IS COUNTING ON YOU.\n");
    
restart_game:
    {
        // Setup ship initial parameters
        double a = (int)(360 * gw_rnd());
        double d = (int)(200 * gw_rnd() + 200);
        double r = (int)(20 * gw_rnd() + 10);
        
        int h = 0; // Hours elapsed
        
        while (1) {
            if (h == 7) {
                printf("YOU HAVE ALLOWED THE ROMULANS TO ESCAPE.\n");
                break;
            }
            h++;
            
            // Bomb angle input
            printf("\n\nTHIS IS HOUR %d, AT WHAT ANGLE DO YOU WISH TO SEND\n", h);
            printf("YOUR PHOTON BOMB? ");
            double a1;
            if (scanf("%lf", &a1) != 1) {
                clear_input();
                h--; // Retry this hour without incrementing
                continue;
            }
            
            // Bomb distance input
            printf("HOW FAR OUT DO YOU WISH TO DETONATE IT? ");
            double d1;
            if (scanf("%lf", &d1) != 1) {
                clear_input();
                h--;
                continue;
            }
            printf("\n\n");
            
            // Ship moves
            a = a + r;
            if (a >= 360) {
                a = a - 360;
            }
            
            // Calculate absolute difference in angle
            double t = fabs(a - a1);
            if (t >= 180) {
                t = 360 - t;
            }
            
            // Calculate distance using the law of cosines
            double c = sqrt(d*d + d1*d1 - 2*d*d1*cos(t * 3.14159 / 180.0));
            
            printf("YOUR PHOTON BOMB EXPLODED %g *10^2 MILES FROM THE\n", c);
            printf("ROMULAN SHIP.\n");
            
            if (c <= 50) {
                printf("YOU HAVE SUCCESFULLY COMPLETED YOUR MISSION.\n");
                break; // Win condition
            }
        }
        
        // Clear buffer before reading string
        clear_input();
        
        printf("ANOTHER ROMULAN SHIP HAS GONE INTO ORBIT.\n");
        printf("DO YOU WISH TO TRY TO DESTROY IT? ");
        char ans[256];
        if (fgets(ans, sizeof(ans), stdin)) {
            // Trim newline
            ans[strcspn(ans, "\r\n")] = '\0';
            if (strcmp(ans, "YES") == 0) {
                goto restart_game;
            }
        }
        
        printf("GOOD BYE.\n");
    }
    
    return 0;
}
