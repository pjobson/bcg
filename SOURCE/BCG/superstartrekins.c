#include <stdio.h>
#include <string.h>
#include "compat.h"

/*
 * ============================================================================
 * SUPER STAR TREK INSTRUCTIONS - C17 Translation
 * ============================================================================
 * This simple program prints out the instructions for Super Star Trek.
 * We translate BASIC's PRINT statements into C's printf() statements.
 * Backslashes in the original text are printed directly (or modified if needed).
 * Note how we use loops and gw_cls to handle simple output formatting.
 * ============================================================================
 */

int main(void) {
    int i;
    char k_str[10];

    gw_cls();

    for (i = 1; i <= 12; i++) {
        printf("\n");
    }

    printf("          *************************************\n");
    printf("          *                                   *\n");
    printf("          *                                   *\n");
    printf("          *      * * SUPER STAR TREK * *      *\n");
    printf("          *                                   *\n");
    printf("          *                                   *\n");
    printf("          *************************************\n");
    
    for (i = 1; i <= 8; i++) {
        printf("\n");
    }

    printf("DO YOU NEED INSTRUCTIONS (Y/N)? ");
    if (scanf("%9s", k_str) == 1) {
        if (strcmp(k_str, "N") == 0 || strcmp(k_str, "n") == 0) {
            return 0; // Exit program if they answer N
        }
    }

    printf("\n");
    printf("      INSTRUCTIONS FOR 'SUPER STAR TREK'\n\n");
    printf("1. WHEN YOU SEE \\COMMAND ?\\ PRINTED, ENTER ONE OF THE LEGAL\n");
    printf("     COMMANDS (NAV,SRS,LRS,PHA,TOR,SHE,DAM,COM, OR XXX).\n");
    printf("2. IF YOU SHOULD TYPE IN AN ILLEGAL COMMAND, YOU'LL GET A SHORT\n");
    printf("     LIST OF THE LEGAL COMMANDS PRINTED OUT.\n");
    printf("3. SOME COMMANDS REQUIRE YOU TO ENTER DATA (FOR EXAMPLE, THE\n");
    printf("     'NAV' COMMAND COMES BACK WITH 'COURSE (1-9) ?'.)  IF YOU\n");
    printf("     TYPE IN ILLEGAL DATA (LIKE NEGATIVE NUMBERS), THAN COMMAND\n");
    printf("     WILL BE ABORTED\n\n");
    
    printf("     THE GALAXY IS DIVIDED INTO AN 8 X 8 QUADRANT GRID,\n");
    printf("AND EACH QUADRANT IS FURTHER DIVIDED INTO AN 8 X 8 SECTOR GRID.\n\n");
    
    printf("     YOU WILL BE ASSIGNED A STARTING POINT SOMEWHERE IN THE\n");
    printf("GALAXY TO BEGIN A TOUR OF DUTY AS COMANDER OF THE STARSHIP\n");
    printf("\\ENTERPRISE\\; YOUR MISSION: TO SEEK AND DESTROY THE FLEET OF\n");
    printf("KLINGON WARWHIPS WHICH ARE MENACING THE UNITED FEDERATION OF\n");
    printf("PLANETS.\n\n");
    
    printf("     YOU HAVE THE FOLLOWING COMMANDS AVAILABLE TO YOU AS CAPTAIN\n");
    printf("OF THE STARSHIP ENTERPRISE:\n\n");
    
    printf("\\NAV\\ COMMAND = WARP ENGINE CONTROL --\n");
    printf("     COURSE IS IN A CIRCULAR NUMERICAL      4  3  2\n");
    printf("     VECTOR ARRANGEMENT AS SHOWN             . . .\n");
    printf("     INTEGER AND REAL VALUES MAY BE           ...\n");
    printf("     USED.  (THUS COURSE 1.5 IS HALF-     5 ---*--- 1\n");
    printf("     WAY BETWEEN 1 AND 2                      ...\n");
    printf("                                             . . .\n");
    printf("     VALUES MAY APPROACH 9.0, WHICH         6  7  8\n");
    printf("     ITSELF IS EQUIVALENT TO 1.0\n");
    printf("                                            COURSE\n");
    printf("     ONE WARP FACTOR IS THE SIZE OF \n");
    printf("     ONE QUADTANT.  THEREFORE, TO GET\n");
    printf("     FROM QUADRANT 6,5 TO 5,5, YOU WOULD\n");
    printf("     USE COURSE 3, WARP FACTOR 1.\n\n");

    printf("\\SRS\\ COMMAND = SHORT RANGE SENSOR SCAN\n");
    printf("     SHOWS YOU A SCAN OF YOUR PRESENT QUADRANT.\n\n");
    printf("     SYMBOLOGY ON YOUR SENSOR SCREEN IS AS FOLLOWS:\n");
    printf("        <*> = YOUR STARSHIP'S POSITION\n");
    printf("        +K+ = KLINGON BATTLE CRUISER\n");
    printf("        >!< = FEDERATION STARBASE (REFUEL/REPAIR/RE-ARM HERE!)\n");
    printf("         *  = STAR\n\n");
    printf("     A CONDENSED 'STATUS REPORT' WILL ALSO BE PRESENTED.\n\n");

    printf("\\LRS\\ COMMAND = LONG RANGE SENSOR SCAN\n");
    printf("     SHOWS CONDITIONS IN SPACE FOR ONE QUADRANT ON EACH SIDE\n");
    printf("     OF THE ENTERPRISE (WHICH IS IN THE MIDDLE OF THE SCAN)\n");
    printf("     THE SCAN IS CODED IN THE FORM \\###\\, WHERE TH UNITS DIGIT\n");
    printf("     IS THE NUMBER OF STARS, THE TENS DIGIT IS THE NUMBER OF\n");
    printf("     STARBASES, AND THE HUNDRESDS DIGIT IS THE NUMBER OF\n");
    printf("     KLINGONS.\n\n");
    printf("     EXAMPLE - 207 = 2 KLINGONS, NO STARBASES, & 7 STARS.\n\n");

    printf("\\PHA\\ COMMAND = PHASER CONTROL.\n");
    printf("     ALLOWS YOU TO DESTROY THE KLINGON BATTLE CRUISERS BY \n");
    printf("     ZAPPING THEM WITH SUITABLY LARGE UNITS OF ENERGY TO\n");
    printf("     DEPLETE THEIR SHIELD POWER.  (REMBER, KLINGONS HAVE\n");
    printf("     PHASERS TOO!)\n\n");

    printf("\\TOR\\ COMMAND = PHOTON TORPEDO CONTROL\n");
    printf("     TORPEDO COURSE IS THE SAME AS USED IN WARP ENGINE CONTROL\n");
    printf("     IF YOU HIT THE KLINGON VESSEL, HE IS DESTROYED AND\n");
    printf("     CANNOT FIRE BACK AT YOU.  IF YOU MISS, YOU ARE SUBJECT TO\n");
    printf("     HIS PHASER FIRE.  IN EITHER CASE, YOU ARE ALSO SUBJECT TO \n");
    printf("     THE PHASER FIRE OF ALL OTHER KLINGONS IN THE QUADRANT.\n\n");
    
    printf("     THE LIBRARY-COMPUTER (\\COM\\ COMMAND) HAS AN OPTION TO \n");
    printf("     COMPUTE TORPEDO TRAJECTORY FOR YOU (OPTION 2)\n\n");

    printf("\\SHE\\ COMMAND = SHIELD CONTROL\n");
    printf("     DEFINES THE NUMBER OF ENERGY UNITS TO BE ASSIGNED TO THE\n");
    printf("     SHIELDS.  ENERGY IS TAKEN FROM TOTAL SHIP'S ENERGY.  NOTE\n");
    printf("     THAN THE STATUS DISPLAY TOTAL ENERGY INCLUDES SHIELD ENERGY\n\n");

    printf("\\DAM\\ COMMAND = DAMMAGE CONTROL REPORT\n");
    printf("     GIVES THE STATE OF REPAIR OF ALL DEVICES.  WHERE A NEGATIVE\n");
    printf("     'STATE OF REPAIR' SHOWS THAT THE DEVICE IS TEMPORARILY\n");
    printf("     DAMAGED.\n\n");

    printf("\\COM\\ COMMAND = LIBRARY-COMPUTER\n");
    printf("     THE LIBRARY-COMPUTER CONTAINS SIX OPTIONS:\n");
    printf("     OPTION 0 = CUMULATIVE GALACTIC RECORD\n");
    printf("        THIS OPTION SHOWES COMPUTER MEMORY OF THE RESULTS OF ALL\n");
    printf("        PREVIOUS SHORT AND LONG RANGE SENSOR SCANS\n");
    printf("     OPTION 1 = STATUS REPORT\n");
    printf("        THIS OPTION SHOWS THE NUMBER OF KLINGONS, STARDATES,\n");
    printf("        AND STARBASES REMAINING IN THE GAME.\n");
    printf("     OPTION 2 = PHOTON TORPEDO DATA\n");
    printf("        WHICH GIVES DIRECTIONS AND DISTANCE FROM THE ENTERPRISE\n");
    printf("        TO ALL KLINGONS IN YOUR QUADRANT\n");
    printf("     OPTION 3 = STARBASE NAV DATA\n");
    printf("        THIS OPTION GIVES DIRECTION AND DISTANCE TO ANY \n");
    printf("        STARBASE WITHIN YOUR QUADRANT\n");
    printf("     OPTION 4 = DIRECTION/DISTANCE CALCULATOR\n");
    printf("        THIS OPTION ALLOWS YOU TO ENTER COORDINATES FOR\n");
    printf("        DIRECTION/DISTANCE CALCULATIONS\n");
    printf("     OPTION 5 = GALACTIC /REGION NAME/ MAP\n");
    printf("        THIS OPTION PRINTS THE NAMES OF THE SIXTEEN MAJOR \n");
    printf("        GALACTIC REGIONS REFERRED TO IN THE GAME.\n");

    return 0;
}
