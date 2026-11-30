# EBYTE E73-2G4M08S1C

Generic ZMK board for the [EBYTE E73-2G4M08S1C](https://www.cdebyte.com/products/E73-2G4M08S1C)
nRF52840 module. Build target: `e73_2g4m08s1c/nrf52840/zmk`.

This board only describes the module itself - it has no keyboard-specific wiring. See
[`boards/shields/cornix`](../../shields/cornix) for the Cornix keyboard that builds on
top of it.

## Module facts

- nRF52840, QIAA package, 1MB flash / 256KB RAM.
- Integrated ceramic antenna (no external matching network needed); the `...S1CX`
  suffix variant breaks the antenna feed out to an IPEX connector instead.
- 32MHz HFXO is fitted on-module.
- **No 32.768kHz LFXO.** The XL1/XL2 pads (P0.00/P0.01) are broken out if you want to
  add one, but by default this board uses the RC-derived LF clock
  (`CONFIG_CLOCK_CONTROL_NRF_K32SRC_RC=y`), calibrated periodically against the HFXO.
  If you solder a 32.768kHz crystal to XL1/XL2, switch to `CLOCK_CONTROL_NRF_K32SRC_XTAL`.
- DC/DC converter pins (DCC/DEC4) are broken out, but the datasheet doesn't confirm the
  external inductor is populated on the module. `BOARD_ENABLE_DCDC` defaults to `n`;
  see the comment in `e73_2g4m08s1c_nrf52840_zmk.dts` before enabling it.
- Low-drive / low-frequency-only I/O: P0.02-P0.05, P0.09, P0.10, P0.28-P0.31. Avoid these
  for kscan columns/rows that need fast switching or for SPI/I2C.
- P0.09/P0.10 are also NFC1/NFC2 - using them as plain GPIO needs
  `CONFIG_NFCT_PINS_AS_GPIOS=y` set at the shield level if your PCB uses them.

## What deliberately isn't here

Flash partitions, ADC/GPIO/USB enablement and the RC clock choice are genuine module
facts and live in this board. Everything else - the WS2812 underglow SPI pin, the
battery voltage divider, EXT_POWER, kscan matrix, encoders - depends on how a specific
keyboard PCB wires the module's pins, and lives in the consuming shield instead.
