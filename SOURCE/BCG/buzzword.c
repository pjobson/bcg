#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include "compat.h"

int main(void) {
    /* 
     * In C, arrays are zero-indexed, meaning the first element is at index 0.
     * We declare an array of pointers to constant strings for the 39 buzzwords.
     */
    const char *words[39] = {
        "ABILITY", "BASAL", "BEHAVIORAL", "CHILD-CENTERED",
        "DIFFERENTIATED", "DISCOVERY", "FLEXIBLE", "HETEROGENEOUS",
        "HOMOGENEOUS", "MANIPULATIVE", "MODULAR", "TAVISTOCK",
        "INDIVIDUALIZED", "LEARNING", "EVALUATIVE", "OBJECTIVE",
        "COGNITIVE", "ENRICHMENT", "SCHEDULING", "HUMANISTIC",
        "INTEGRATED", "NON-GRADED", "TRAINING", "VERTICAL AGE",
        "MOTIVATIONAL", "CREATIVE", "GROUPING", "MODIFICATION",
        "ACCOUNTABILITY", "PROCESS", "CORE CURRICULUM", "ALGORITHM",
        "PERFORMANCE", "REINFORCEMENT", "OPEN CLASSROOM", "RESOURCE",
        "STRUCTURE", "FACILITY", "ENVIRONMENT"
    };

    char input[256];

    /* Initialize random seed based on system time */
    gw_randomize();

    /* Print header, using spaces for alignment */
    printf("%26sBUZZWORD GENERATOR\n", "");
    printf("%15sCREATIVE COMPUTING  MORRISTOWN, NEW JERSEY\n", "");
    printf("\n\n\n");

    printf("THIS PROGRAM PRINTS HIGHLY ACCEPTABLE PHRASES IN\n");
    printf("'EDUCATOR-SPEAK'THAT YOU CAN WORK INTO REPORTS\n");
    printf("AND SPEECHES.  WHENEVER A QUESTION MARK IS PRINTED,\n");
    printf("TYPE A 'Y' FOR ANOTHER PHRASE OR 'N' TO QUIT.\n");
    printf("\n\n\nHERE'S THE FIRST PHRASE:\n");

    /* Main loop mimicking the GOTO structure in BASIC */
    while (true) {
        /*
         * Generate three random numbers.
         * gw_rnd() generates a float between 0.0 and 1.0 (exclusive of 1.0).
         * We multiply by 13 and convert to int to get 0 to 12.
         * The three groups of words are indices 0-12, 13-25, and 26-38.
         */
        int idx1 = (int)(13 * gw_rnd());
        int idx2 = (int)(13 * gw_rnd()) + 13;
        int idx3 = (int)(13 * gw_rnd()) + 26;

        /* Print the randomly chosen buzzwords */
        printf("%s %s %s\n\n", words[idx1], words[idx2], words[idx3]);

        /* Prompt user to continue or not */
        printf("? ");
        fflush(stdout);

        if (fgets(input, sizeof(input), stdin) == NULL) {
            break; /* Exit on EOF */
        }

        /* Check if the user typed 'Y' or 'y' (handling newlines) */
        if (input[0] == 'Y' || input[0] == 'y') {
            continue;
        } else {
            break;
        }
    }

    printf("COME BACK WHEN YOU NEED HELP WITH ANOTHER REPORT!\n");
    return 0;
}
