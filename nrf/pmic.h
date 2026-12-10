/* NIC-SDK — Nordic's nPM1300 on a unit with the nRF Connect SDK (NRF.md): through the SDK's own
 * drivers — its MFD for the registers and the events on its interrupt, its charger as a sensor,
 * its regulators' parent for ship mode — and, where those do not reach, its registers by the
 * product specification v1.1. The devicetree gives the nodes `pmic`, `pmic_charger` and
 * `pmic_regulators`. Built against nRF Connect SDK v3.4.2, not run on hardware. */
#ifndef NIC_PMIC_H
#define NIC_PMIC_H

#include <stdbool.h>
#include <zephyr/device.h>
#include <zephyr/drivers/gpio.h>
#include <zephyr/drivers/mfd/npm13xx.h>

enum pmic_charge {
	PMIC_OFF_CABLE,          /* no VBUS */
	PMIC_CHARGING,           /* trickle, constant current or constant voltage */
	PMIC_CHARGED,            /* on the cable, the charge complete or waiting */
	PMIC_CHARGE_FAULT,       /* BCHGERRREASON not 0 */
};

#define PMIC_LED_RED   0u        /* LED0, from reset the charger's error */
#define PMIC_LED_GREEN 1u        /* LED1, from reset its charge */

int pmic_init(void);
bool pmic_present(void);                 /* its MFD and charger ready */
const struct device *pmic_charger(void); /* the charger as a sensor, for the gauge */
/* an event's callback: `events` a mask of BIT(NPM13XX_EVENT_...), called from the MFD's work */
int pmic_listen(struct gpio_callback *cb, gpio_callback_handler_t handler, uint32_t events);
bool pmic_vbus(void);
/* one measurement of the cell and the charger, one caller at a time (the fetch starts the PMIC's
 * ADC): volts, amperes discharging positive as Zephyr's sensor gives them, °C, BCHGCHARGESTATUS,
 * BCHGERRREASON */
int pmic_measure(float *v, float *i, float *t, int32_t *status, int32_t *error);
uint8_t pmic_reset_cause(void);         /* ERRLOG's RSTCAUSE read and cleared; FFh none */
bool pmic_shphld_held(void);             /* SHPHLDSTATUS, bit 0 low while SHPHLD is held: a button,
					  * or a Hall switch and its magnet */
enum pmic_charge pmic_charge(void);
/* the light: LED0 and LED1 given to the charger's own modes, or taken into the host's */
int pmic_light_to_charger(bool charger);
int pmic_led(unsigned led, bool on);     /* in the host's mode */
/* ship mode, the off: the cell parted from the board; only with the cable out (7.4). Returns only
 * if the PMIC did not take it */
int pmic_ship(void);
/* a rail switched on once and left on: a regulator of the PMIC's. The SDK's driver counts
 * these: a second call after pmic_switch_off writes nothing — for a rail switched on and off
 * while the unit runs, pmic_switch_on */
int pmic_rail_on(const struct device *rail);
/* a load switch on or off, 1 or 2, by its own task, whatever an earlier run or call left: the
 * PMIC keeps its rails through the processor's reset, and the SDK's driver lets go only what
 * it switched on and switches on only what it counts off */
int pmic_switch_on(unsigned n);
int pmic_switch_off(unsigned n);
/* the charge's end set while the unit runs, over the devicetree's: 3.50 V for LiFePO4, or
 * 4.10 V for a lithium-ion or lithium-polymer cell */
int pmic_charge_end(bool lipo);
/* BUCK2 forced into PWM, or handed back to its automatic mode: a quiet rail while it matters,
 * its ripple some 5 mVpp in PWM against 50 in the hysteresis of a light load (6.3.6) */
int pmic_buck2_pwm(bool pwm);

#endif
