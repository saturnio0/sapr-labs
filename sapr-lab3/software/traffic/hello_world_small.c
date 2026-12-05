#include "system.h"
#include "altera_avalon_pio_regs.h"
#include <unistd.h>

#define A_GREEN  0x01                  /* LEDG3..0  */
#define A_RED    0x02                  /* LEDR8..0  */
#define A_YELLOW (A_GREEN | A_RED)     /* зелёный + красный одновременно */
#define B_GREEN  0x04                  /* LEDG7..4  */
#define B_RED    0x08                  /* LEDR17..9 */
#define B_YELLOW (B_GREEN | B_RED)

static void show(unsigned char leds, int seconds)
{
    int i;
    IOWR_ALTERA_AVALON_PIO_DATA(LEDS_BASE, leds);
    for (i = 0; i < seconds; i++)
        usleep(1000000);
}

int main(void)
{
    while (1) {
        show(A_GREEN  | B_RED,    10); /* фаза 1: едет дорога A */
        show(A_YELLOW | B_RED,     3); /* A: жёлтый */
        show(A_RED    | B_RED,     1); /* пауза безопасности */
        show(A_RED    | B_GREEN,  10); /* фаза 2: едет дорога B */
        show(A_RED    | B_YELLOW,  3); /* B: жёлтый */
        show(A_RED    | B_RED,     1); /* пауза безопасности */
    }
    return 0;
}
