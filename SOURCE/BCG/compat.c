#define _DEFAULT_SOURCE
#include "compat.h"
#include <time.h>
#include <string.h>

/*
 * ============================================================================
 * GW-BASIC Compatibility Implementation
 * ============================================================================
 * This file implements the functions declared in compat.h.
 * 
 * C17 LEARNING NOTES:
 * 1. Platform Independence: Pure C17 cannot detect key presses without waiting
 *    for the Enter key. To solve this, we use conditional compilation 
 *    (#ifdef _WIN32) to compile Windows-specific code on Windows, and POSIX 
 *    code on Linux/Mac. This allows the program to compile cleanly anywhere.
 * 2. ANSI Escape Codes: We use standard printf() to send special byte sequences
 *    starting with the Escape character (\x1b). Modern terminals intercept these
 *    bytes to change colors or move the cursor instead of printing them.
 * ============================================================================
 */

#ifdef _WIN32
    /* Windows-specific headers for console I/O and sleep */
    #include <windows.h>
    #include <conio.h>
#else
    /* POSIX (Linux/Mac) specific headers for terminal control */
    #include <unistd.h>
    #include <termios.h>
    #include <fcntl.h>
#endif

void gw_cls(void) {
    /* 
     * \x1b is the ESC character.
     * [2J clears the entire screen.
     * [H moves the cursor to the "Home" position (top-left).
     * We call fflush(stdout) to force the C runtime to send these bytes to the
     * terminal immediately, bypassing the standard line-buffering.
     */
    printf("\x1b[2J\x1b[H");
    fflush(stdout); 
}

void gw_locate(int row, int col) {
    /* ANSI escape sequences are 1-based, just like GW-BASIC LOCATE. */
    if (row < 1) row = 1;
    if (col < 1) col = 1;
    
    /* [%d;%dH moves cursor to row, col. */
    printf("\x1b[%d;%dH", row, col);
    fflush(stdout);
}

void gw_color(int fg, int bg) {
    /* Map GW-BASIC's 16-color palette to ANSI 4-bit color codes. */
    int ansi_fg, ansi_bg;

    /* Foreground colors: 30-37 are normal, 90-97 are bright */
    if (fg < 8) {
        ansi_fg = 30 + fg;
    } else {
        ansi_fg = 90 + (fg - 8);
    }

    /* Background colors: 40-47 are normal, 100-107 are bright */
    if (bg < 8) {
        ansi_bg = 40 + bg;
    } else {
        ansi_bg = 100 + (bg - 8);
    }

    /* [%d;%dm sets graphics mode (colors) */
    printf("\x1b[%d;%dm", ansi_fg, ansi_bg);
    fflush(stdout);
}

int gw_inkey(void) {
#ifdef _WIN32
    /* On Windows, _kbhit() checks if a key is pressed, _getch() reads it. */
    if (_kbhit()) {
        return _getch();
    }
    return 0;
#else
    /* 
     * On Linux, we must temporarily disable Canonical mode (which buffers 
     * input until Enter is pressed) and Echo mode (which prints typed chars).
     */
    struct termios oldt, newt;
    int ch;
    int oldf;

    /* Get current terminal attributes */
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    
    /* Disable canonical mode and echo */
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    
    /* Set file status flags to non-blocking */
    oldf = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, oldf | O_NONBLOCK);

    ch = getchar();

    /* Restore original terminal settings */
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    fcntl(STDIN_FILENO, F_SETFL, oldf);

    if(ch != EOF) {
        return ch;
    }
    return 0;
#endif
}

void gw_randomize(void) {
    /* Seed the random number generator using the current timestamp. */
    srand((unsigned int)time(NULL));
}

float gw_rnd(void) {
    /* 
     * rand() returns an integer from 0 to RAND_MAX. 
     * We divide by RAND_MAX to get a float between 0.0 and 1.0. 
     * Note: We explicitly cast to (float) to prevent integer division, 
     * which would always result in 0.
     */
    return (float)rand() / (float)RAND_MAX;
}

void gw_sleep(float seconds) {
#ifdef _WIN32
    /* Windows Sleep takes milliseconds as a DWORD (unsigned 32-bit int) */
    Sleep((DWORD)(seconds * 1000.0f));
#else
    /* POSIX usleep takes microseconds */
    usleep((useconds_t)(seconds * 1000000.0f));
#endif
}
