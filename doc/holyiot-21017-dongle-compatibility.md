# Holyiot nRF52840 Dongle for MIX — compatibility investigation

> Status: **research only; not flash-ready**. This branch intentionally leaves the existing keymap, build matrix and firmware untouched.

## Goal

Add a USB-connected nRF52840 receiver as the **ZMK split central**. Keep both existing MIX halves as BLE peripherals and preserve keymap, Cirque pointing, EC11 encoders, displays and ZMK Studio where possible.

## Source of truth

- Existing repository: `Alex-MEXD/zmk-mix` (`main`).
- Current ZMK manifest: `config/west.yml` pins `zmkfirmware/zmk` to `v0.3` and imports Cirque input and nice OLED modules.
- `build.yaml`: `nice_nano_v2` + `mix_left nice_view_adapter nice_epaper`, `nice_nano_v2` + `mix_right` (Studio UART), and settings reset.
- `boards/shields/mix/Kconfig.defconfig`: **mix_right is the present central**. Both `mix_left` and `mix_right` are split shields.
- `mix_right.overlay` contains the active Cirque pointing listener/scroll processors; left overlay's listener is disabled.
- Dongle product listing: Holyiot nRF52840 wireless USB serial / BLE dongle; model **likely HOLYIOT-21017**, not yet confirmed by PCB marking/USB descriptors.
- Owner's Programmer screenshots show `Open DFU Bootloader` on nRF52840 using USB SDFU, and these displayed memory regions:

| Region | Displayed address range |
| --- | --- |
| MBR | `0x00000000–0x00000FFF` |
| SoftDevice | `0x00001000–0x00022FFF` |
| Existing Application | `0x00023000–0x00050017` |
| Bootloader | `0x000E0000–0x000FDFFF` |

These Programmer regions are **observations of the present image**, not verified linker rules for a new firmware. The apparent end of the current application is not the maximum allowed address.

The vendor's flashing instructions specifically mention SoftDevice ID `0x9D` / `s132_nrf52_5.0.0`. **Do not assume this is the correct SoftDevice for an arbitrary Zephyr/ZMK build**. A ZMK build also must match the bootloader's accepted DFU format and validation/signature policy.

## Risk and compatibility constraints

1. **Hardware match.** HOLYIOT-21017 and the third-party `yj17120` board are not interchangeable merely because they use nRF52840. Do not copy a YJ-17120 board definition blindly.
2. **Boot chain.** Preserve factory MBR/SoftDevice/OpenDFU if possible. First determine whether the existing DFU bootloader can accept an application image built with ZMK/Zephyr and what image requirements/signatures apply. Successful USB detection alone is insufficient.
3. **BLE stack.** Verify how the selected ZMK/Zephyr version uses the BLE controller versus the existing Nordic SoftDevice and whether the code can run at `0x23000` without replacing components. Never infer compatibility only from the partition addresses.
4. **Board definition.** Need accurate USB configuration, flash/code partition, settings/NVS partition, LED/reset/button pins, build board target and output format.
5. **Split migration.** Dongle becomes central; BOTH MIX halves become peripherals, which will change BLE bonds and may require pairing reset. The current `mix_right` is central; modifying only `build.yaml` is insufficient.
6. **Pointing and encoder routing.** Validate the right-half Cirque listener, scroll layers and encoder events when `mix_right` is a peripheral. Do not promise they will remain functional until tested.
7. **User configuration.** Do not overwrite `config/mix.keymap`, the existing three build targets or the `main` branch. Keep a reversible path to present keyboard behavior.

## Proposed implementation phases

1. Validate exact Holyiot PCB revision and factory bootloader/DFU rules using manufacturer data; inspect USB VID:PID if needed.
2. Confirm a viable application-only flashing and recovery route; if a bootloader replacement would be required, explicitly evaluate SWD programming access and risks first.
3. Add a compatible Holyiot board definition and dedicated ZMK dongle shield/config in the experimental branch.
4. Add opt-in separate build targets for `dongle_central`, `mix_left_peripheral` and `mix_right_peripheral`; keep original builds present.
5. Build in GitHub Actions, check the linker map and generated HEX boundaries. Confirm no overlaps with factory bootloader/SoftDevice/settings. Build success does **not** equal hardware compatibility.
6. Test USB enumeration and BLE pairing, and then verify right Cirque pointing, scrolling, both encoders, display and ZMK Studio. Provide per-device firmware and recovery instructions only after these checks.

## Current safe next step

No new firmware is ready for burning. **Do not use Erase all or Erase & write**, and do not flash a `nice_nano_v2` UF2 into the factory Open DFU Bootloader.

References:
- ZMK dongle integration: https://zmk.dev/docs/hardware-integration/dongle
- ZMK split configuration: https://zmk.dev/docs/config/split
- Holyiot-21017 manufacturer instructions: https://manuals.plus/ae/1005009100279278
- Holyiot YJ-17120 *different board* reference: https://github.com/Thunderbird2086/zmk-holyiot-boards
