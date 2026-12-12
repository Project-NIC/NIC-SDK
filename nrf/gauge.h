/* NIC-SDK — the fuel gauge of a unit on the nPM1300: Nordic's nRF Fuel Gauge, nrfxlib's library
 * for a secondary cell, fed once a second with the cell's voltage, current and temperature from
 * the PMIC's charger and told the charger's state and the cable's, the way of the SDK's sample
 * npm13xx_fuel_gauge; its state is the unit's to keep — on the way off and now and then — and to
 * give back at the start (NRF.md). The cell's model is the unit's: `battery_model.inc`, made from
 * the cell itself by Nordic's nPM PowerUP, found on the build's include path; with another
 * cell's model the percent is wrong. Built against nRF Connect SDK v3.4.2, not run on hardware. */
#ifndef NIC_GAUGE_H
#define NIC_GAUGE_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#define GAUGE_STATE_MAX 1024u    /* room for the library's state, nrf_fuel_gauge_state_size */

/* the state kept by the unit, or NULL for none; the cell's end voltage, mV */
int gauge_init(const uint8_t *state, size_t len, uint16_t empty_mv);
bool gauge_present(void);          /* the PMIC answered and the library runs */
void gauge_service(void);          /* once a second */
uint8_t gauge_pct(void);           /* the state of charge, 0–100 */
uint16_t gauge_mv(void);           /* the cell's voltage */
int16_t gauge_temp_centi(void);    /* the cell's temperature by its NTC, 0.01 °C */
/* the cell empty: under its end voltage for ten seconds running — by its voltage, not by the
 * gauge's 0 %, which is only as good as the cell's model */
bool gauge_empty(void);
/* the library's state for the store; its length, 0 when there is none */
size_t gauge_state(uint8_t *buf, size_t size);

#endif
