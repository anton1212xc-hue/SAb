// Guess the number (1-100) for Xbox 360 (libxenon)
// D-Pad Up/Down = +1/-1, Left/Right = -10/+10, A = check, Start = new game
#include <stdio.h>
#include <stdlib.h>
#include <xenos/xenos.h>
#include <console/console.h>
#include <usb/usbmain.h>
#include <input/input.h>
#include <time/time.h>
#include <ppc/timebase.h>

static int pressed(int now, int *prev) {
    int r = now && !*prev;
    *prev = now;
    return r;
}

int main(void) {
    struct controller_data_s c;
    int pu = 0, pd = 0, pl = 0, pr = 0, pa = 0, ps = 0;

    xenos_init(VIDEO_MODE_AUTO);
    console_init();
    usb_init();
    usb_do_poll();

    srand((unsigned int)mftb());
    int secret = rand() % 100 + 1;
    int guess = 50, tries = 0;

    printf("=== GUESS THE NUMBER (1-100) ===\n");
    printf("Up/Down: +-1   Left/Right: +-10   A: check   Start: new game\n\n");
    printf("Current: %d\n", guess);

    while (1) {
        usb_do_poll();
        if (get_controller_data(&c, 0)) {
            int changed = 0;
            if (pressed(c.up, &pu))    { guess += 1;  changed = 1; }
            if (pressed(c.down, &pd))  { guess -= 1;  changed = 1; }
            if (pressed(c.right, &pr)) { guess += 10; changed = 1; }
            if (pressed(c.left, &pl))  { guess -= 10; changed = 1; }
            if (guess < 1) guess = 1;
            if (guess > 100) guess = 100;
            if (changed) printf("Current: %d\n", guess);

            if (pressed(c.a, &pa)) {
                tries++;
                if (guess < secret)      printf("%d - too LOW  (tries: %d)\n", guess, tries);
                else if (guess > secret) printf("%d - too HIGH (tries: %d)\n", guess, tries);
                else printf("\n*** CORRECT in %d tries! Press Start for a new game ***\n", tries);
            }
            if (pressed(c.start, &ps)) {
                secret = rand() % 100 + 1;
                guess = 50;
                tries = 0;
                printf("\n--- New game ---\nCurrent: %d\n", guess);
            }
        }
        mdelay(20);
    }
    return 0;
}
