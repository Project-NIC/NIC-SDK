<div align="center">

# NRF

**A unit on Nordic's nRF54 and nPM1300.**

↑ [NIC-SDK](README.md)

</div>

---

Three modules for a unit built on the nRF Connect SDK with Nordic's nPM1300 as its power:
**the PMIC**, **the light** and **the fuel gauge**; and one for its boot loader, MCUboot: **the
VBUS gate**. They stand on the SDK's own drivers, so
they are built for the unit only — no twin in Python and no test on a computer, unlike the rest
of NIC-SDK. Built against nRF Connect SDK v3.4.2 for the nRF54LM20A; **not run on hardware**.

A unit takes the files of [`nrf/`](nrf/) into its build as they are and keeps what is its own:
when it goes off, what a pattern of its light means, what a hold of its button or magnet does,
and where the gauge's state is kept.

## What the unit gives

- **The devicetree's nodes**, by these labels: `pmic`, the `nordic,npm1300` with its
  `host-int-gpios` and `pmic-int-pin`, the events' way to the processor; `pmic_charger`, its
  `nordic,npm1300-charger` with the cell's own figures — the charge's end, its current, the
  thermistor, `vbus-limit-microamp`; `pmic_regulators`, its `nordic,npm1300-regulator`.
- **Kconfig:** `CONFIG_MFD`, `CONFIG_REGULATOR`, `CONFIG_SENSOR`, `CONFIG_NPM13XX_CHARGER`;
  for the gauge `CONFIG_NRF_FUEL_GAUGE` and `CONFIG_NRF_FUEL_GAUGE_VARIANT_SECONDARY_CELL`.
  The light's steps write to the PMIC over I2C from the system's work queue: its stack raised
  to hold that, 4096 B where it was built.
- **The cell's model,** `battery_model.inc`, on the build's include path: made from the cell
  itself with Nordic's nPM PowerUP. With another cell's model the gauge's percent is wrong; the
  SDK sample's (`samples/pmic/native/npm13xx_fuel_gauge`) is a lithium-ion cell's.

## The PMIC — `nrf/pmic.[ch]`

The registers are named by the nPM1300's product specification v1.1, each with its section in
`pmic.c`.

| call | what |
|---|---|
| `pmic_init` | the events a run before left enabled and pending cleared — the processor's soft reset does not reset the PMIC — and the USB input's limit of the devicetree applied now, not only at the next plug (6.1.8) |
| `pmic_present` | its MFD and its charger ready |
| `pmic_listen` | a callback for its events, `BIT(NPM13XX_EVENT_…)`, called from the MFD's work |
| `pmic_vbus` | the cable's 5 V there |
| `pmic_measure` | one measurement: the cell's volts, amperes and °C, the charger's status and error |
| `pmic_charge` | off the cable, charging, charged, or the charger's fault |
| `pmic_reset_cause` | ERRLOG's RSTCAUSE read and cleared (7.8.1); FFh when it does not answer |
| `pmic_shphld_held` | SHPHLD held: a button, or a Hall switch and its magnet (7.4.2.6) |
| `pmic_light_to_charger`, `pmic_led` | LED0 and LED1 in the charger's own modes, or the host's and switched by it (6.5.2) |
| `pmic_ship` | ship mode — only with the cable out (7.4); returns only if it was not taken |
| `pmic_rail_on` | a regulator of the PMIC's switched on once and left on — the driver counts these calls |
| `pmic_switch_on`, `pmic_switch_off` | load switch 1 or 2 on or off by its own task, whatever an earlier run or call left (6.4.3): for a rail switched while the unit runs |
| `pmic_charge_end` | the charge's end set while the unit runs: 3.50 V or 4.10 V (6.2.14.12–13) |
| `pmic_buck2_pwm` | BUCK2 forced into PWM for a quiet rail, or back to automatic (6.3.6, 6.3.8.7–8) |

## The light — `nrf/light.[ch]`

Two colours, red on LED0 and green on LED1, both for orange, each sunk by the PMIC's driver.
A standing pattern runs until another is set; a flash or the cell's blinks show for a while, and
the pattern comes back.

| pattern | what shows |
|---|---|
| `LIGHT_OFF` | dark |
| `LIGHT_GREEN_SLOW` | green 50 ms every 10 s |
| `LIGHT_GREEN_FAST` | green 50 ms twice every 5 s |
| `LIGHT_GREEN_RED` | green and red in turn, 500 ms each |
| `LIGHT_RED_BLINK` | red 500 ms in 1 s |
| `LIGHT_RED_STEADY` | red |
| `LIGHT_ORANGE_FAST` | orange 100 ms in 200 ms |
| `LIGHT_CHARGER` | the PMIC's own, the drivers given back to it: green charging, dark charged, red its fault |

`light_flash` shows a colour for a time. `light_show_cell` tells the cell's state in blinks:
76–100 % four green, 51–75 % three orange, 26–50 % two orange, 11–25 % one red, 10 % and less red
fast for 2 s. `light_off_now` darkens at once, on the caller's thread, for the way off.

## The fuel gauge — `nrf/gauge.[ch]`

Nordic's nRF Fuel Gauge, nrfxlib's library for a secondary cell, fed as the SDK's sample
`npm13xx_fuel_gauge` feeds it: `gauge_service` once a second with the cell's voltage, current
and temperature from the charger, told the charger's state and the cable's.

- `gauge_init` takes the state the unit kept, or none, and the cell's end voltage.
- `gauge_pct`, `gauge_mv`, `gauge_temp_centi`: the last second's state of charge, voltage and
  temperature.
- `gauge_empty`: the cell under its end voltage for 10 s running — by the voltage, not by the
  gauge's 0 %, which is only as good as the cell's model.
- `gauge_state` gives the library's state for the unit to keep, `GAUGE_STATE_MAX` bytes at the
  most: on the way off and now and then, given back at the next start.

## The VBUS gate — `nrf/vbusgate/`, `nrf/patches/`

**MCUboot's serial recovery on the USB port waits for a command only with the cable there.**
MCUboot's own wait (`CONFIG_BOOT_SERIAL_WAIT_FOR_DFU`) runs at every start and has no hook, so a
unit off the cable would stand still for its seconds each time; the gate asks the nRF54LM20A's USB
regulator, VREGUSB, whether VBUS is in range (its datasheet v1.0, 5.9.1) — its event, or its state
when VBUS was there before the start — and MCUboot brings the port up and waits only then.

- `nrf/vbusgate/` — a Zephyr module built into MCUboot alone: `CONFIG_VBUS_GATE`, and
  `vbus_gate_wait_for_dfu()`, which the patch calls. The unit's `sysbuild.cmake` names it:
  `set(mcuboot_EXTRA_ZEPHYR_MODULES <NIC-SDK>/nrf/vbusgate CACHE INTERNAL "")`; its MCUboot's
  configuration sets `CONFIG_VBUS_GATE=y` beside `CONFIG_BOOT_SERIAL_CDC_ACM` and
  `CONFIG_BOOT_SERIAL_WAIT_FOR_DFU`.
- `nrf/patches/` — the patch to MCUboot's `boot/zephyr/main.c`, against the nRF Connect SDK
  v3.4.0's MCUboot, applied once in the workspace: `west patch -b <NIC-SDK>/nrf/patches -l
  <NIC-SDK>/nrf/patches/patches.yml apply`. Without `CONFIG_VBUS_GATE` it changes nothing.
