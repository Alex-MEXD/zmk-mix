# MIX Dongle test build (Alex-MEXD customization)

This experiment ports the author's [dongle branch](https://github.com/felixm12138/zmk-mix/tree/dongle) from commit `5320a2edee50b98f04d04cc1e9404ecb65cbf2be` while **retaining** this repository's customized `config/mix.keymap` and the left-hand `nice_view_adapter nice_epaper` display build. The original `main` branch remains unchanged.

## GitHub build output

- `firmware`: left/right `.uf2` for nice_nano_v2, plus raw receiver `.hex`.
- `dongle-dfu`: packaged DFU `.zip` for Nordic Open DFU. See original README for file names and reset/pairing sequence.

This branch uses `config/mix_trackpad_config.dtsi` with the old right-hand pointer settings: sensitivity `1x`, mouse scaler `4/2`, scroll scaler `1/6`.

## Safety gate (must complete before flashing)

**DO NOT FLASH THE HOLYIOT RECEIVER YET.** The upstream recipe names PCA10059 and Holyiot-22046-USB. The user's vendor listing was a different-looking Holyiot nRF52840 USB dongle (exact board SKU unverified). Its Programmer screenshot shows an existing SoftDevice region `0x00001000–0x00022FFF`, app `0x00023000–0x00050017`, and factory Open DFU bootloader `0x000E0000–0x000FDFFF`; the vendor explicitly mentions `sd_req=0x9D`. The upstream packager describes a no-SoftDevice application linked at `0x1000` and uses default DFU `sd_req=0x00`. Therefore, a successful compile or generated ZIP is **not** proof of DFU compatibility with this specific receiver. Confirm exact model/bootloader/partition requirements and inspect resulting HEX address range and DFU init metadata **before** any Write. Never Erase All / Erase & Write a factory device.

## When compatible hardware and images are confirmed

1. On the receiver (Nordic Open DFU), use `settings_reset-nrf52840dongle_nrf52840-zmk-dfu.zip` in Programmer → Add file → Write; re-enter DFU mode.
2. Flash `mix_dongle-nrf52840dongle_nrf52840-zmk-dfu.zip` via Add file → Write.
3. On each MIX half, double-click reset so `NICENANO` appears; copy the corresponding `settings_reset-nice_nano_v2-zmk.uf2` to both halves, then enter the bootloader again.
4. Flash `mix_left-nice_nano_v2-zmk.uf2` to the left and `mix_right-nice_nano_v2-zmk.uf2` to the right.
5. Plug in the receiver first, then power on left and right. Verify keyboard, left display, Cirque trackpad, encoders and Studio. If in doubt do not modify existing hardware until a reversible recovery is ready.

## Notes

The first test build is expected to surface integration issues (notably left e-paper with new split-role layout). Do not assume peripherals are flash-ready until the full Actions build is successful and artifacts inspected.
