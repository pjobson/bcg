#ifndef COMPAT_H
#define COMPAT_H

#include <stdio.h>
#include <stdlib.h>

/*
 * ============================================================================
 * GW-BASIC Compatibility Library
 * ============================================================================
 * This header defines functions that emulate the behavior of GW-BASIC built-ins.
 * 
 * WHY DO WE NEED THIS IN C17?
 * The standard C17 specification only provides basic input/output mechanisms 
 * like printf() and scanf(), which are stream-oriented (they process text 
 * sequentially and require the user to press 'Enter' for input). 
 * 
 * GW-BASIC games heavily rely on:
 * 1. Screen clearing (CLS)
 * 2. Absolute cursor positioning (LOCATE)
 * 3. Text colors (COLOR)
 * 4. Real-time, non-blocking keyboard input (INKEY$)
 * 5. Pausing execution (SLEEP)
 * 
 * Since strict C17 has no concept of a "terminal window" or "keyboard state", 
 * we must implement these using ANSI Escape Codes (for screen control) and 
 * OS-specific system calls (for non-blocking input), wrapped in a standard 
 * C interface.
 * ============================================================================
 */

/* Clears the terminal screen and resets cursor to top-left. */
void gw_cls(void);

/* Moves cursor to a specific row and column (1-based, like GW-BASIC). */
void gw_locate(int row, int col);

/* Sets the foreground and background colors using a 0-15 color palette. */
void gw_color(int fg, int bg);

/* 
 * Returns the ASCII value of the currently pressed key, or 0 if no key is pressed.
 * This is the C equivalent of INKEY$. 
 */
int gw_inkey(void);

/* Initializes the random number generator using the current time. (RANDOMIZE TIMER) */
void gw_randomize(void);

/* Returns a random floating-point number between 0.0 and 1.0 (RND) */
float gw_rnd(void);

/* Pauses execution for the specified number of seconds. */
void gw_sleep(float seconds);

#endif /* COMPAT_H */
