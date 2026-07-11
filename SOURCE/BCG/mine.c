#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "compat.h"

/*
 * C17 translation of mine.bas
 * 
 * Minesweeper clone. 
 * This uses non-blocking keyboard input and ANSI positioning 
 * to provide an interactive grid.
 */

// Grid sizes and constants
int maxxs = 8;
int maxys = 8;
int maxmine = 10;

int maxx = 80;
int maxy = 25;

// Board state arrays
int mine[9][9];
int vis[9][9];
int flag[9][9];

// Directional offsets for the 8 neighbors
int xoff[9] = {0,  0, +1, +1, +1,  0, -1, -1, -1};
int yoff[9] = {0, -1, -1,  0, +1, +1, +1,  0, -1};

// Global cursor and game state
int centerx, centery;
int cursorx, cursory;
int badguess, done;

int adjacent(int x, int y) {
    int i, xn, yn;
    int mines = 0;
    for (i = 1; i <= 8; i++) {
        xn = x + xoff[i];
        yn = y + yoff[i];
        if (xn >= 1 && xn <= maxxs && yn >= 1 && yn <= maxys) {
            if (mine[xn][yn]) {
                mines++;
            }
        }
    }
    return mines;
}

void visadj(int x, int y) {
    int i, xn, yn;
    for (i = 1; i <= 8; i++) {
        xn = x + xoff[i];
        yn = y + yoff[i];
        if (xn >= 1 && xn <= maxxs && yn >= 1 && yn <= maxys) {
            if (!vis[xn][yn]) {
                vis[xn][yn] = 1;
                if (adjacent(xn, yn) == 0) {
                    visadj(xn, yn);
                }
            }
        }
    }
}

void display(void) {
    int x, y, cnt;
    
    // Background yellow (14), Foreground black (0) for the board
    gw_color(0, 14);
    for (y = 1; y <= maxys; y++) {
        for (x = 1; x <= maxxs; x++) {
            gw_locate(centery + y - 1, centerx + x - 1);
            if (vis[x][y]) {
                if (mine[x][y]) {
                    printf("*");
                } else {
                    cnt = adjacent(x, y);
                    if (cnt == 0) {
                        printf(".");
                    } else {
                        printf("%d", cnt);
                    }
                }
            } else if (flag[x][y]) {
                if (badguess) {
                    printf("X");
                } else {
                    printf("M");
                }
            } else {
                printf("=");
            }
        }
    }
    fflush(stdout);
}

void clrbrd(void) {
    int x, y, n;
    for (x = 1; x <= maxxs; x++) {
        for (y = 1; y <= maxys; y++) {
            mine[x][y] = 0;
            vis[x][y] = 0;
            flag[x][y] = 0;
        }
    }
    
    for (n = 1; n <= maxmine; n++) {
        while (1) {
            x = (int)(gw_rnd() * maxxs) + 1;
            y = (int)(gw_rnd() * maxys) + 1;
            if (!mine[x][y]) break;
        }
        mine[x][y] = 1;
    }
}

void clrlin(int y, int bg_clr) {
    int i;
    gw_locate(y, 1);
    gw_color(15, bg_clr);
    for (i = 1; i <= maxx; i++) {
        printf(" ");
    }
    fflush(stdout);
}

void prtmid(int y, const char *s) {
    int x = (maxx / 2) - ((int)strlen(s) / 2);
    if (x < 1) x = 1;
    gw_locate(y, x);
    printf("%s", s);
    fflush(stdout);
}

void tbox(int sx, int sy, int ex, int ey, char c, int bg_clr, int fg_clr) {
    int x, y;
    gw_color(fg_clr, bg_clr);
    
    gw_locate(sy, sx);
    for (x = sx; x <= ex; x++) printf("%c", c);
    
    gw_locate(ey, sx);
    for (x = sx; x <= ex; x++) printf("%c", c);
    
    for (y = sy + 1; y <= ey - 1; y++) {
        gw_locate(y, sx);
        printf("%c", c);
        gw_locate(y, ex);
        printf("%c", c);
    }
    fflush(stdout);
}

void replay(void) {
    char k;
    gw_color(15, 3); // White on Cyan
    prtmid(maxy, "PLAY AGAIN (Y/N) ?");
    
    while (1) {
        k = (char)gw_inkey();
        if (k == 'y' || k == 'Y') {
            clrlin(maxy - 2, 3); // Cyan background
            clrlin(maxy, 3);
            clrbrd();
            cursorx = centerx;
            cursory = centery;
            badguess = 0;
            return;
        } else if (k == 'n' || k == 'N' || k == 27) { // 27 = ESC
            done = 1;
            return;
        }
        gw_sleep(0.05f);
    }
}

void hit(int x, int y) {
    int xi, yi, viscnt;
    
    vis[x][y] = 1;
    if (mine[x][y]) {
        for (yi = 1; yi <= maxys; yi++) {
            for (xi = 1; xi <= maxxs; xi++) {
                if (mine[xi][yi]) {
                    vis[xi][yi] = 1;
                }
            }
        }
        badguess = 1;
        display();
        
        gw_color(15, 4); // White on Red
        prtmid(maxy - 2, "*** YOU HIT A MINE ! ***");
        replay();
    } else {
        if (adjacent(x, y) == 0) {
            visadj(x, y);
        }
        viscnt = 0;
        for (yi = 1; yi <= maxys; yi++) {
            for (xi = 1; xi <= maxxs; xi++) {
                if (vis[xi][yi]) {
                    viscnt++;
                }
            }
        }
        if (maxxs * maxys - viscnt == maxmine) {
            display();
            gw_color(15, 4); // White on Red
            prtmid(maxy - 2, "*** YOU WIN ! ***");
            replay();
        }
    }
    display();
}

int main(void) {
    int k;
    int x, y;
    
    gw_randomize();
    
    gw_color(15, 3); // White on Cyan
    gw_cls();
    
    gw_color(15, 5); // White on Magenta
    prtmid(1, "******* Mine game 1.0 ********");
    
    centerx = (maxx / 2) - (maxxs / 2);
    centery = (maxy / 2) - (maxys / 2);
    
    // Draw blue border
    tbox(centerx - 1, centery - 1, centerx + maxxs, centery + maxys, ' ', 1, 0);
    
    // Restore background color 
    gw_color(15, 15);
    
    clrbrd();
    badguess = 0;
    done = 0;
    display();
    
    cursorx = centerx;
    cursory = centery;
    
    // Write instructions to the user at the bottom
    gw_color(15, 3);
    prtmid(maxy - 4, "Use W, A, S, D to move the cursor.");
    prtmid(maxy - 3, "Press SPACE to hit, F to flag, Q to quit.");

    while (!done) {
        gw_locate(cursory, cursorx);
        fflush(stdout);
        
        k = gw_inkey();
        if (k > 0) {
            x = cursorx - centerx + 1;
            y = cursory - centery + 1;
            
            if (k == 'f' || k == 'F' || k == '\t') {
                flag[x][y] = !flag[x][y];
                display();
            } else if (k == ' ' || k == '\r' || k == '\n') {
                hit(x, y);
            } else if (k == 'w' || k == 'W') {
                if (cursory > centery) cursory--;
            } else if (k == 'a' || k == 'A') {
                if (cursorx > centerx) cursorx--;
            } else if (k == 's' || k == 'S') {
                if (cursory < centery + maxys - 1) cursory++;
            } else if (k == 'd' || k == 'D') {
                if (cursorx < centerx + maxxs - 1) cursorx++;
            } else if (k == 'q' || k == 'Q' || k == 27) {
                done = 1;
            }
        } else {
            gw_sleep(0.05f); // Prevent 100% CPU usage
        }
    }
    
    // Reset terminal colors before exiting
    gw_color(7, 0);
    gw_cls();
    
    return 0;
}
