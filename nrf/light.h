/* NIC-SDK — a unit's two-coloured light, red and green, both for orange, each sunk by one of the
 * nPM1300's LED drivers: red LED0, green LED1 (NRF.md). The patterns spare the cell: a blink of
 * 50 ms every 10 s, two of 50 ms every 5 s; fast 100 ms in 200 ms, a blink 500 ms in 1 s. The
 * charge's own light is the PMIC's: LIGHT_CHARGER gives both drivers back to the charger, green
 * while it charges, red for its fault. What a pattern means is the unit's to say. Built against
 * nRF Connect SDK v3.4.2, not run on hardware. */
#ifndef NIC_LIGHT_H
#define NIC_LIGHT_H

#include <stdint.h>

enum light {
	LIGHT_OFF,
	LIGHT_GREEN_SLOW,       /* a green blink every 10 s */
	LIGHT_GREEN_FAST,       /* two green blinks every 5 s */
	LIGHT_GREEN_RED,        /* green and red in turn, 500 ms each */
	LIGHT_RED_BLINK,        /* red 500 ms in 1 s */
	LIGHT_CHARGER,          /* the PMIC's own: green charging, dark charged, red its fault */
	LIGHT_RED_STEADY,
	LIGHT_ORANGE_FAST,      /* orange 100 ms in 200 ms */
};

enum light_colour {
	COLOUR_DARK = 0,
	COLOUR_GREEN = 1,
	COLOUR_RED = 2,
	COLOUR_ORANGE = 3,
};

int light_init(void);
void light_set(enum light pattern);              /* the standing pattern */
void light_flash(enum light_colour c, uint32_t ms); /* a colour for a while, the pattern after */
void light_show_cell(uint8_t pct);               /* the cell's state told in blinks */
void light_off_now(void);                        /* dark at once, on the caller's own thread */

#endif
