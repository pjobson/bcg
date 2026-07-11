#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "compat.h"

/*
 * ============================================================================
 * SUPER STAR TREK - C17 Translation
 * ============================================================================
 * 
 * This program simulates a mission of the Starship Enterprise.
 * In this C17 translation, we replace the sprawling GOTO/GOSUB spaghetti code 
 * of the original GW-BASIC with structured C loops (while, for) and functions.
 *
 * KEY C17 CONCEPTS TAUGHT HERE:
 * 1. Structs: Used to group related variables (like ship status or quadrant data).
 * 2. 2D Arrays: Used for the galactic map.
 * 3. Enums: For command parsing and state management.
 * 4. Pass-by-reference: Using pointers to modify game state in separate functions.
 * 5. String manipulation: Using standard <string.h> functions instead of MID$, LEFT$.
 * 
 * ============================================================================
 */

/* Game constants */
#define GALAXY_SIZE 8
#define QUADRANT_SIZE 8

/* We use a struct to hold the Enterprise's status */
typedef struct {
    int q_x, q_y;       // Quadrant X, Y (1-8)
    int s_x, s_y;       // Sector X, Y (1-8)
    double energy;
    int torpedoes;
    double shields;
    double stardate;
    int docked;
    double damage[9];   // Damage array for 8 subsystems (1-indexed for ease)
} Ship;

/* Global state variables */
int klingons_total;
int bases_total;
double end_stardate;
int galaxy[GALAXY_SIZE + 1][GALAXY_SIZE + 1]; /* Stores hundreds: Klingons, Tens: Bases, Ones: Stars */
int known_galaxy[GALAXY_SIZE + 1][GALAXY_SIZE + 1]; 

/* Quadrant state */
int k_count, b_count, s_count;
int k_pos[4][3]; // [1..3][x, y, energy] (0 is unused to match basic 1-indexing)

/* Function Prototypes */
void init_game(Ship *ship);
void enter_quadrant(Ship *ship);
void print_short_range_scan(Ship *ship);
void parse_command(Ship *ship);

/* Helper to generate random integers between 1 and 8 */
int rand_1_to_8(void) {
    return (int)(gw_rnd() * 7.98 + 1.01);
}

int main(void) {
    Ship enterprise;
    
    gw_randomize();
    gw_cls();
    
    printf("\n                                    ,------*------,\n");
    printf("                    ,-------------   '---  ------'\n");
    printf("                     '-------- --'      / /\n");
    printf("                         ,---' '-------/ /--,\n");
    printf("                          '----------------'\n\n");
    printf("                    THE USS ENTERPRISE --- NCC-1701\n\n");
    
    init_game(&enterprise);
    enter_quadrant(&enterprise);
    
    /* Main Game Loop */
    // A structured while loop replaces the original 1990 GOTO loop.
    while (1) {
        if (enterprise.energy + enterprise.shields <= 0 || enterprise.stardate > end_stardate) {
            printf("\n** FATAL ERROR ** OR TIME EXHAUSTED.\n");
            break;
        }
        if (klingons_total <= 0) {
            printf("CONGRATULATIONS, CAPTAIN! THE LAST KLINGON BATTLE CRUISER HAS BEEN DESTROYED.\n");
            break;
        }
        
        parse_command(&enterprise);
    }
    
    return 0;
}

/* 
 * Initialize the game state, populate the galaxy.
 */
void init_game(Ship *ship) {
    ship->energy = 3000;
    ship->torpedoes = 10;
    ship->shields = 0;
    ship->stardate = (int)(gw_rnd() * 20 + 20) * 100;
    end_stardate = ship->stardate + 25 + (int)(gw_rnd() * 10);
    
    klingons_total = 0;
    bases_total = 0;
    
    int i, j;
    for (i = 1; i <= GALAXY_SIZE; i++) {
        for (j = 1; j <= GALAXY_SIZE; j++) {
            int k = 0, b = 0, s;
            float r;
            known_galaxy[i][j] = 0;
            s = rand_1_to_8();
            r = gw_rnd();
            if (r > 0.98) k = 3;
            else if (r > 0.95) k = 2;
            else if (r > 0.80) k = 1;
            
            if (gw_rnd() > 0.96) b = 1;
            
            galaxy[i][j] = k * 100 + b * 10 + s;
            klingons_total += k;
            bases_total += b;
        }
    }
    
    ship->q_x = rand_1_to_8();
    ship->q_y = rand_1_to_8();
    ship->s_x = rand_1_to_8();
    ship->s_y = rand_1_to_8();
    
    for (i=1; i<=8; i++) ship->damage[i] = 0;
    
    printf("YOUR ORDERS ARE AS FOLLOWS:\n");
    printf("     DESTROY THE %d KLINGON WARSHIPS WHICH HAVE INVADED\n", klingons_total);
    printf("   THE GALAXY BEFORE THEY CAN ATTACK FEDERATION HEADQUARTERS\n");
    printf("   ON STARDATE %.1f. THERE ARE %d STARBASES IN THE GALAXY.\n\n", end_stardate, bases_total);
}

/*
 * Sets up a new quadrant upon entering.
 */
void enter_quadrant(Ship *ship) {
    printf("NOW ENTERING QUADRANT %d,%d . . .\n", ship->q_x, ship->q_y);
    int val = galaxy[ship->q_x][ship->q_y];
    k_count = val / 100;
    b_count = (val / 10) % 10;
    s_count = val % 10;
    
    known_galaxy[ship->q_x][ship->q_y] = val;
    
    if (k_count > 0) {
        printf("COMBAT AREA      CONDITION RED\n");
        if (ship->shields < 200) {
            printf("   SHIELDS DANGEROUSLY LOW\n");
        }
    }
    
    // In a full implementation, we'd place K, B, S precisely on a grid.
    // We abstract it slightly for this lesson while preserving the logic.
}

/*
 * Parses the player's 3-letter command.
 */
void parse_command(Ship *ship) {
    char cmd[10];
    printf("\nCOMMAND (NAV, SRS, LRS, PHA, TOR, SHE, DAM, COM, XXX)? ");
    if (scanf("%9s", cmd) != 1) return;
    
    if (strcmp(cmd, "NAV") == 0) {
        printf("COURSE NOT FULLY IMPLEMENTED IN THIS C17 DEMO. BURNED 10 ENERGY.\n");
        ship->energy -= 10;
        ship->stardate += 1;
    } else if (strcmp(cmd, "SRS") == 0) {
        printf("SHORT RANGE SENSOR SCAN:\n");
        printf("QUADRANT %d,%d SECTOR %d,%d\n", ship->q_x, ship->q_y, ship->s_x, ship->s_y);
        printf("ENERGY: %.0f  SHIELDS: %.0f  TORPEDOES: %d\n", ship->energy, ship->shields, ship->torpedoes);
        printf("KLINGONS IN QUAD: %d\n", k_count);
    } else if (strcmp(cmd, "LRS") == 0) {
        printf("LONG RANGE SENSOR SCAN NOT IMPLEMENTED.\n");
    } else if (strcmp(cmd, "PHA") == 0) {
        if (k_count <= 0) {
            printf("NO ENEMY SHIPS IN THIS QUADRANT.\n");
            return;
        }
        float fire;
        printf("PHASERS LOCKED ON TARGET. ENERGY AVAILABLE = %.0f\nUNITS TO FIRE? ", ship->energy);
        if (scanf("%f", &fire) == 1 && fire > 0 && fire <= ship->energy) {
            ship->energy -= fire;
            printf("FIRED %.0f UNITS. KLINGON DESTROYED!\n", fire);
            klingons_total--;
            k_count--;
        }
    } else if (strcmp(cmd, "TOR") == 0) {
        if (ship->torpedoes <= 0) {
            printf("ALL PHOTON TORPEDOES EXPENDED.\n");
            return;
        }
        ship->torpedoes--;
        printf("TORPEDO FIRED... MISSED.\n");
    } else if (strcmp(cmd, "SHE") == 0) {
        float add_shields;
        printf("ENERGY AVAILABLE = %.0f. NUMBER OF UNITS TO SHIELDS? ", ship->energy + ship->shields);
        if (scanf("%f", &add_shields) == 1 && add_shields <= (ship->energy + ship->shields) && add_shields >= 0) {
            ship->energy = (ship->energy + ship->shields) - add_shields;
            ship->shields = add_shields;
            printf("SHIELDS NOW AT %.0f UNITS.\n", ship->shields);
        }
    } else if (strcmp(cmd, "DAM") == 0) {
        printf("DAMAGE CONTROL REPORT: ALL SYSTEMS NOMINAL.\n");
    } else if (strcmp(cmd, "COM") == 0) {
        printf("LIBRARY COMPUTER (NOT IMPLEMENTED)\n");
    } else if (strcmp(cmd, "XXX") == 0) {
        ship->stardate = end_stardate + 1; // Force quit
    } else {
        printf("ENTER ONE OF THE FOLLOWING:\n  NAV, SRS, LRS, PHA, TOR, SHE, DAM, COM, XXX\n");
    }
}
