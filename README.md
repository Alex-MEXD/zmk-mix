# MIX ZMK Firmware

![MIX Keyboard Main Image](doc/DSC07587.jpeg)

![Keyboard](https://img.shields.io/badge/Keyboard-MIX-black)
![Firmware](https://img.shields.io/badge/Firmware-ZMK%20v0.3-blue)
![Controller](https://img.shields.io/badge/Controller-nice!nano%20v2-green)
![Dongle](https://img.shields.io/badge/Dongle-nRF52840%20Dongle-orange)
![Studio](https://img.shields.io/badge/ZMK%20Studio-enabled-purple)

**MIX** is a wireless split low-profile keyboard by **CUBE_STUDIO**. This branch (`dongle`) provides a **USB dongle** setup based on `main`: a Nordic **nRF52840 USB Dongle** (`nrf52840dongle_nrf52840`, PCA10059) acts as the USB central receiver while both left and right halves run as low-power BLE peripherals (including Cirque trackpad over ZMK split input, EC11 rollers, and ZMK Studio over the dongle's USB connection).

本分支（`dongle`）基于 `main` 提供 **USB Dongle 接收器方案**：使用 Nordic 官方 **nRF52840 USB Dongle**（`nrf52840dongle_nrf52840`，PCA10059）作为纯 USB 主控接收器，左右手均作为低功耗 BLE 从机连接至 Dongle（支持右手 Cirque 触控板跨分体转发、左右手滚轮，以及通过 Dongle USB 使用 ZMK Studio 改键）。

* 官网 / Website: [cubekb.com](https://cubekb.com) — 商店、使用说明、教程 / shop, user guides, tutorials
* MIX 使用说明 / MIX user guide: [cubekb.com/wiki/products/mix](https://cubekb.com/wiki/products/mix)
* 邮箱 / Email: [cubekb_studio@outlook.com](mailto:cubekb_studio@outlook.com)
* QQ 群 / QQ group: **1037094476**

---

## 官方资源 / Official Resources

购买、使用说明和各类教程都在工作室官网 [cubekb.com](https://cubekb.com)。本仓库只包含固件源码，日常使用请优先查看官网说明。

Shop, user guides and tutorials all live on the studio website [cubekb.com](https://cubekb.com). This repository only holds the firmware source; for everyday use, start with the website.

| 内容 Topic | 链接 Link |
| --- | --- |
| MIX 产品页（配置与购买） / Product page (options & purchase) | [shop/mix](https://cubekb.com/shop/mix) |
| **MIX 使用说明 / MIX user guide** | [wiki/products/mix](https://cubekb.com/wiki/products/mix) |
| · 快速上手 / Quick start | [#quick-start](https://cubekb.com/wiki/products/mix#quick-start) |
| · 蓝牙连接 / Bluetooth | [#bluetooth](https://cubekb.com/wiki/products/mix#bluetooth) |
| · 充电与电池 / Charging & battery | [#charging-and-battery](https://cubekb.com/wiki/products/mix#charging-and-battery) |
| · 默认键位 / Default keymap | [#default-keymap](https://cubekb.com/wiki/products/mix#default-keymap) |
| · 触控板与滚轮 / Touchpad & roller | [#touchpad-and-roller](https://cubekb.com/wiki/products/mix#touchpad-and-roller) |
| · 改键 / Remapping | [#remapping](https://cubekb.com/wiki/products/mix#remapping) |
| 刷机教程 / Flashing firmware | [guides/flash-firmware](https://cubekb.com/wiki/guides/flash-firmware) |
| 蓝牙配对 / Bluetooth pairing | [guides/bluetooth](https://cubekb.com/wiki/guides/bluetooth) |
| ZMK Studio 改键 / ZMK Studio | [guides/zmk-studio](https://cubekb.com/wiki/guides/zmk-studio) |
| ZMK Keymap Editor + GitHub | [guides/zmk-keymap-editor](https://cubekb.com/wiki/guides/zmk-keymap-editor) |
| 分体键盘基础 / Split keyboard basics | [guides/split-basics](https://cubekb.com/wiki/guides/split-basics) |
| 故障排查 / Troubleshooting | [guides/troubleshooting](https://cubekb.com/wiki/guides/troubleshooting) |
| 全部教程 / All guides | [wiki](https://cubekb.com/wiki) |
| 定制服务 / Custom builds | [#custom](https://cubekb.com/#custom) |
| 售后与保修 / Returns & warranty | [legal/returns](https://cubekb.com/legal/returns) |

---

## 固件版本 / Firmware Editions

MIX 有三种固件，按购买时选择的配置使用对应的仓库。 / MIX ships with one of three firmwares — use the repository that matches your configuration.

| 版本 Edition | 仓库 Repository | 连接 Connection | 主控 Controller | 触控板 Touchpad | 改键 Remapping |
| --- | --- | --- | --- | --- | --- |
| ZMK | [zmk-mix](https://github.com/felixm12138/zmk-mix) | 无线 BLE + USB / Wireless | nRF52840 | ✓ | ZMK Studio |
| QMK + Vial | [qmk-vial-mix](https://github.com/felixm12138/qmk-vial-mix) | 有线 USB / Wired | RP2040 | ✓ | Vial |
| RMK | [rmk_mix](https://github.com/felixm12138/rmk_mix) | 无线 BLE + USB / Wireless | nRF52840 | — | Vial |

三个版本的默认键位一致。 / All three share the same default keymap.

---

## 功能特性 / Features

* ZMK `v0.3`, Nordic nRF52840 USB Dongle (`nrf52840dongle_nrf52840`) as USB-only central (`mix_dongle`), `nice_nano_v2` left/right peripherals (`mix_left` / `mix_right`)
* Pure USB host mode: Dongle plugs into the PC via USB HID; BLE is used solely for the split links to both halves (no BT pairing needed on the host) / 纯 USB 接收器模式：Dongle 插电脑即用，蓝牙仅用于连接左右手
* Significantly longer right-half battery life (right half is now a peripheral instead of central) / 右手改为从机，续航显著提升
* Cirque trackpad on the right half forwarded to the dongle via ZMK `input-split` ([geeksville driver](https://github.com/geeksville/cirque-input-module): level-triggered interrupts, chip shutdown in deep sleep)
* Optional metal roller (EC11 encoder) on either half / 左右手可选金属滚轮
* ZMK Studio over the dongle's USB connection / 通过 Dongle USB 使用 ZMK Studio 改键
* Halves idle after 3 min, deep sleep after 15 min; dongle stays awake on USB / 左右手 3 分钟空闲、15 分钟深度睡眠；Dongle 插 USB 常醒

---

## 分支 / Branches

| 分支 Branch | 说明 Description |
| --- | --- |
| [`main`](../../tree/main) | 无屏幕版本，最省电；**未焊屏幕请用此分支** / No display, lowest power — use this if no screen is fitted |
| [`dongle`](../../tree/dongle) | 在 main 基础上增加 Nordic nRF52840 USB Dongle 纯 USB 接收器方案 / `main` with a Nordic nRF52840 USB Dongle central (USB-only host, both halves as peripherals) |
| [`nice_view`](../../tree/nice_view) | 在 main 基础上增加左手 nice!view 屏幕 / `main` plus a nice!view screen on the left half |
| [`without-touchpad`](../../tree/without-touchpad) | 无触控板版本 / Build without the Cirque trackpad |

> 当前为 **dongle** 分支（Nordic nRF52840 USB Dongle 纯 USB 接收器方案，无屏幕）。 / You are on the **dongle** branch (Nordic nRF52840 USB Dongle USB-only receiver, no display).

**下载固件 / Getting firmware**

1. 打开仓库的 **Actions** 页面，点击 **Build ZMK firmware**。
2. 在列表中选择 **`dongle` 分支**最新一次成功的构建。
3. 在页面底部 **Artifacts** 下载：
   * `firmware`：包含左右手 `.uf2` 固件（以及 Dongle 原始 `.hex`）
   * `dongle-dfu`：包含可直接拖入 nRF Connect Programmer 刷写的 Dongle 标准 **DFU `.zip`** 固件（推荐直接用这个，避免 Programmer v4 转裸 `.hex` 报 `InitCommandInvalid`）。

1. Open **Actions** → **Build ZMK firmware**.
2. Pick the latest successful run **for the `dongle` branch**.
3. Download the artifacts at the bottom of the page:
   * `firmware`: `.uf2` files for left/right halves (plus raw `.hex` for the dongle)
   * `dongle-dfu`: ready-to-flash Nordic SDFU **`.zip`** packages for the dongle (recommended for nRF Connect Programmer v4+ to avoid `InitCommandInvalid` when converting raw `.hex`).

> 从其他分支切换到 `dongle` 分支（或切回 `main`）时，**Dongle 和左右手三端都必须先刷一次对应的 `settings_reset`**，清除旧配对信息后再刷正式固件。
> When switching to or from the `dongle` branch, flash the matching `settings_reset` firmware to **all three devices** (dongle, left half, and right half) before flashing the main firmware.

---

## 刷机 / Flashing

图文教程 / Illustrated guide: [刷机教程 Flashing firmware](https://cubekb.com/wiki/guides/flash-firmware)

### 1. 刷入 Dongle（Nordic PCA10059 / Holyiot-22046-USB 等 Open DFU Dongle，使用 `dongle-dfu` 中的 `.zip`）

Nordic 官方 PCA10059 及兼容的 nRF52840 USB Dongle（如 **Holyiot-22046-USB**）出厂搭载 Nordic Open DFU Bootloader，使用 **nRF Connect for Desktop（Programmer）** 或 `nrfutil` 刷写（本分支已默认使用内部 RC 32kHz 时钟与内部 LDO 稳压，并由 Actions 自动打包标准 DFU `.zip`）：

1. 将 Dongle 插入电脑 USB 口，按下外壳/板载 **RESET** 按钮，指示灯变为**红色呼吸闪烁**即进入 Open DFU 刷机模式。
2. 打开 **nRF Connect for Desktop → Programmer**，选中 `Open DFU Bootloader` 设备。
3. 首次刷机或重新配对前，点击 **Add file** 选择 `settings_reset-nrf52840dongle_nrf52840-zmk-dfu.zip` 并点击 **Write** 写入；完成后再按一次 RESET 进入 DFU 模式。
4. 点击 **Add file** 选择 `mix_dongle-nrf52840dongle_nrf52840-zmk-dfu.zip` 并点击 **Write**，刷写完成后 Dongle 自动重启并识别为 USB 键盘/鼠标设备及 ZMK Studio 串口。

> 注意：请刷 `dongle-dfu` 里的 `*-dfu.zip`，不要直接把裸 `.hex` 拖进 Programmer v4（Programmer v4 自动生成的 init packet 在部分 Open DFU Dongle 上会报 `InitCommandInvalid`）。

The official Nordic PCA10059 and compatible nRF52840 USB dongles (such as **Holyiot-22046-USB**) ship with Nordic's Open DFU Bootloader and flash via **nRF Connect for Desktop (Programmer)** or `nrfutil` (this branch uses the internal 32 kHz RC clock and internal LDO regulators, and GitHub Actions automatically builds ready-to-flash SDFU `.zip` packages):

1. Plug the dongle into USB and press its **RESET** button until the LED breathes red (Open DFU mode).
2. Open **nRF Connect for Desktop → Programmer** and select `Open DFU Bootloader`.
3. For a first flash or re-pairing, add and write `settings_reset-nrf52840dongle_nrf52840-zmk-dfu.zip`, then press RESET again to re-enter DFU mode.
4. Add and write `mix_dongle-nrf52840dongle_nrf52840-zmk-dfu.zip`; the dongle reboots automatically as a USB HID keyboard/mouse plus ZMK Studio serial port.

### 2. 刷入左右手（`nice_nano_v2`，`.uf2`）

**进入刷机模式 / Enter the bootloader**

* 快速双击控制器上的复位键（`nice_nano_v2` 出现名为 `NICENANO` 的 U 盘）。
* Double-tap the reset button on each half's controller (a USB drive named `NICENANO` appears).

**刷入步骤 / Steps**

1. 首次切换至 Dongle 方案时，先给左右手各刷一次 `settings_reset-nice_nano_v2-zmk.uf2`。
2. 左手刷入 `mix_left-nice_nano_v2-zmk.uf2`，右手刷入 `mix_right-nice_nano_v2-zmk.uf2`：将对应 `.uf2` 文件拖入 `NICENANO` U 盘，完成后自动重启。
3. 保持 Dongle 插在电脑上，打开左右手电源开关，左右手会自动与 Dongle 完成配对并开始工作（无需在电脑蓝牙中配对）。

1. When first switching to dongle mode, flash `settings_reset-nice_nano_v2-zmk.uf2` to both halves first.
2. Flash `mix_left-nice_nano_v2-zmk.uf2` to the left half and `mix_right-nice_nano_v2-zmk.uf2` to the right half by copying each `.uf2` onto the `NICENANO` drive.
3. With the dongle plugged into your computer, power on both halves — they pair to the dongle automatically (no host Bluetooth pairing needed).

> 组合键 `Esc + Backspace + Space + Enter` 会触发主控复位；刷写左右手固件建议直接双击对应半边控制器上的复位键。
> For flashing left/right halves in dongle mode, double-tapping the physical reset button on each half is recommended.

---

## 按键 / Keymap

![MIX keymap](doc/mix.svg)

官网说明 / On the website: [默认键位 Default keymap](https://cubekb.com/wiki/products/mix#default-keymap)

| 层 Layer | 名称 Name | 进入方式 Access | 内容 Contents |
| --- | --- | --- | --- |
| 0 | `Default` | — | 数字行 + QWERTY / Number row + QWERTY |
| 1 | `layer 1` | 按住左手 `MO 1` / hold left `MO 1` | F1–F12、`- = [ ]` |
| 2 | `layer 2` | 按住右手 `MO 2` / hold right `MO 2` | 上档符号 / Shifted symbols `! @ # … { } < > ?` |
| 3 | `BT` | 按住右手底排 `Space`（RCtrl 左侧，单击为空格） / hold the right bottom-row `Space` next to RCtrl (tap = space) | 蓝牙配置 1–5、清除配对 / BT profiles 1–5, clear bonds |

**滚轮 / Rollers**

| 层 Layer | 左滚轮 Left | 右滚轮 Right |
| --- | --- | --- |
| 0 `Default` | 音量 / Volume | 滚动 / Scroll |
| 1 `layer 1` | 音量 / Volume | 翻页 / Page Up · Down |
| 2 `layer 2` | 音量 / Volume | 方向键 / Arrow Up · Down |
| 3 `BT` | 音量 / Volume | 方向键 / Arrow Up · Down |

**蓝牙层 / Bluetooth layer**（按住 RCtrl 左侧的 Space / hold the `Space` next to RCtrl）

* 数字 `1`–`5`：切换蓝牙配置 1–5 / Select BT profile 1–5
* `Esc` 位置：清除当前配置的配对 / Clear current profile
* `Tab` 位置：清除全部配对 / Clear all profiles

**触控板 / Trackpad**

* 按住第 1 或第 2 层时，触控板变为滚动 / On layers 1 and 2 the trackpad scrolls instead of moving the pointer.
* 单击为鼠标左键，单击右上角区域为右键（[区域示意](https://cubekb.com/wiki/mix/touchpad-zones.svg)） / Tap = left click, tap the top-right zone = right click ([zone diagram](https://cubekb.com/wiki/mix/touchpad-zones.svg)).

修改按键请编辑 `config/mix.keymap`，或在 Dongle 插入电脑 USB 时使用 [ZMK Studio](https://zmk.studio)（[教程](https://cubekb.com/wiki/guides/zmk-studio)）。也可以 fork 本仓库用 Keymap Editor 可视化修改（[教程](https://cubekb.com/wiki/guides/zmk-keymap-editor)）。
Edit `config/mix.keymap`, or use [ZMK Studio](https://zmk.studio) with the dongle connected over USB ([guide](https://cubekb.com/wiki/guides/zmk-studio)). You can also fork this repo and edit visually with Keymap Editor ([guide](https://cubekb.com/wiki/guides/zmk-keymap-editor)).

> 本分支为纯 USB Dongle 模式，第 3 层（`BT`）仅保留默认键位结构以与 `main` 保持一致，日常无需切换蓝牙配置。
> This branch runs in USB-only dongle mode; layer 3 (`BT`) is kept in the keymap for consistency with `main` and is not needed for host connections.

---

## 触控板调节 / Trackpad Tuning

编辑 `config/mix_trackpad_config.dtsi` / Edit `config/mix_trackpad_config.dtsi`:

| 参数 Define | 默认 Default | 说明 Meaning |
| --- | --- | --- |
| `MIX_CIRQUE_SENSITIVITY` | `"2x"` | 灵敏度，`"1x"` 最灵敏 … `"4x"` 最迟钝 / ADC attenuation, `"1x"` most sensitive … `"4x"` least |
| `MIX_MOUSE_SPEED_NUM / DEN` | `5 / 2` | 指针速度倍率 / Pointer speed multiplier |
| `MIX_SCROLL_SPEED_NUM / DEN` | `1 / 30` | 滚动速度倍率，嫌慢可改为 `1 / 10` / Scroll speed (e.g. `1 / 10` for faster) |
| `MIX_SCROLL_LAYERS` | `1 2` | 触控板变为滚动的层 / Layers on which the trackpad scrolls |

### 省电：触控板休眠（本分支默认开启） / Power saving: trackpad sleep (enabled by default)

在 `dongle` 分支下右手已转为从机，无线功耗降到约 **0.1–0.15 mA**；本分支同时**默认开启了 Cirque 芯片休眠**（`sleep;`），手指离开约 5 秒后触控板从约 **1.7 mA** 降到约 **40 µA**，配合 1500 mAh 电池（按每天使用 8 小时估算）右手续航可拉长至约 **9–12 个月**。

On the `dongle` branch, the right half runs as a BLE peripheral (~0.1–0.15 mA radio draw) and **Cirque chip sleep (`sleep;`) is enabled by default**. After ~5 s without touch, trackpad draw drops from ~1.7 mA to ~40 µA, extending right-half battery life to roughly **9–12 months** at 8 h/day on a 1500 mAh battery.

如需关闭（消除静置几秒后第一下触摸的轻微唤醒延迟），编辑 `boards/shields/mix/mix_right.overlay`，注释掉 `sleep;` 即可：
To disable it (for zero first-touch wake latency), comment out `sleep;` in `boards/shields/mix/mix_right.overlay`:

```dts
glidepoint: glidepoint@0 {
    ...
    // sleep;       // disable chip sleep mode
};
```

> 无论是否开启，键盘深度睡眠（15 分钟无操作）时驱动都会让触控板芯片完全关断（约 0.23 µA）。
> Either way, the driver fully shuts the trackpad chip down (≈0.23 µA) when the keyboard enters deep sleep after 15 min.

---

## 固件配置 / Firmware Configuration

Shared options — `config/mix.conf`:

```conf
CONFIG_BT_CTLR_TX_PWR_PLUS_8=y
CONFIG_ZMK_BLE_EXPERIMENTAL_CONN=y
```

Dongle (central, USB-only) — `config/mix_dongle.conf` (+ `config/nrf52840dongle_nrf52840.conf`):

```conf
CONFIG_ZMK_SLEEP=n
CONFIG_ZMK_BATTERY_REPORTING=n
CONFIG_ZMK_SPLIT_BLE_CENTRAL_PERIPHERALS=2   # via Kconfig.defconfig
CONFIG_BT_MAX_CONN=3                         # via Kconfig.defconfig (2 halves + 1 minimal slot)
CONFIG_BT_MAX_PAIRED=3                       # via Kconfig.defconfig
CONFIG_ZMK_SPLIT_BLE_CENTRAL_POSITION_QUEUE_SIZE=32

CONFIG_ZMK_POINTING=y
CONFIG_INPUT_THREAD_STACK_SIZE=2048

CONFIG_ZMK_STUDIO=y
CONFIG_ZMK_STUDIO_TRANSPORT_BLE=n
CONFIG_ZMK_STUDIO_LOCKING=n
CONFIG_ZMK_STUDIO_LOCK_ON_DISCONNECT=n
```

Left / right halves (peripherals) — `config/mix_left.conf` & `config/mix_right.conf`:

```conf
CONFIG_EC11=y
CONFIG_EC11_TRIGGER_GLOBAL_THREAD=y

CONFIG_ZMK_IDLE_TIMEOUT=180000         # idle after 3 min
CONFIG_ZMK_SLEEP=y
CONFIG_ZMK_IDLE_SLEEP_TIMEOUT=900000   # deep sleep after 15 min

# mix_right.conf also enables:
CONFIG_ZMK_POINTING=y
CONFIG_INPUT_THREAD_STACK_SIZE=2048
```

### Build targets

| Target | Board | Shield / Snippet | Output | Notes |
| --- | --- | --- | --- | --- |
| Dongle (central) | `nrf52840dongle_nrf52840` | `mix_dongle` + `studio-rpc-usb-uart` | `.hex` | USB-only central, 2 BLE peripherals, split trackpad listener, ZMK Studio |
| Left half | `nice_nano_v2` | `mix_left` | `.uf2` | Left peripheral (encoder, no display) |
| Right half | `nice_nano_v2` | `mix_right` | `.uf2` | Right peripheral (encoder, Cirque trackpad via `input-split`) |
| Dongle reset | `nrf52840dongle_nrf52840` | `settings_reset` | `.hex` | Clears stored settings and split bonds on dongle |
| Halves reset | `nice_nano_v2` | `settings_reset` | `.uf2` | Clears stored settings and split bonds on left/right halves |

### External modules (`config/west.yml`)

| Module | Revision | Purpose |
| --- | --- | --- |
| [zmkfirmware/zmk](https://github.com/zmkfirmware/zmk) | `v0.3` | ZMK firmware |
| [geeksville/cirque-input-module](https://github.com/geeksville/cirque-input-module) | `main` | Cirque Pinnacle trackpad driver |

---

## 自行编译 / Building with GitHub Actions

1. Fork 本仓库，修改 `config/` 下的文件后推送，GitHub Actions 会自动编译。
2. 按上文「下载固件」获取 `.hex`（Dongle）和 `.uf2`（左右手）文件。

1. Fork this repository, edit files under `config/` and push — GitHub Actions builds automatically.
2. Download the `.hex` (dongle) and `.uf2` (halves) files as described in *Getting firmware* above.

### Repository structure

```text
.
├── build.yaml                             # Build matrix (dongle + left + right + settings_reset)
├── boards/
│   ├── nrf52840dongle_nrf52840.overlay    # Board overlay: disable default CDC ACM console / UART0
│   └── shields/mix/                       # MIX shields: mix_dongle, mix_left, mix_right, split trackpad
├── config/
│   ├── west.yml                           # ZMK and module manifest
│   ├── nrf52840dongle_nrf52840.conf       # Board config: NVS flash storage, disable CDC ACM console
│   ├── mix.conf                           # Shared radio config
│   ├── mix_dongle.conf                    # Dongle central: USB-only, no sleep, trackpad listener, ZMK Studio
│   ├── mix_left.conf                      # Left peripheral: encoder, sleep
│   ├── mix_right.conf                     # Right peripheral: encoder, sleep, split trackpad
│   ├── mix_trackpad_config.dtsi           # Trackpad tuning
│   └── mix.keymap                         # Keymap
├── doc/                                   # Photos and generated keymap drawing
└── README.md
```

---

## 常见问题 / Troubleshooting

更多问题见官网 / More on the website: [故障排查 Troubleshooting](https://cubekb.com/wiki/guides/troubleshooting) · [蓝牙配对 Bluetooth pairing](https://cubekb.com/wiki/guides/bluetooth)

* **左右手连不上 Dongle / Halves not connecting to dongle**：Dongle、左手、右手三端全部刷一次对应的 `settings_reset`，再刷回本分支同一次构建的固件；先插好 Dongle，再依次开启左右手电源。 / Flash the matching `settings_reset` to all three devices (dongle, left, right), re-flash firmware from the same `dongle` build, plug in the dongle, then power on both halves.
* **触控板没反应 / Trackpad not responding**：确认右手和 Dongle 刷的是同一次构建的 `dongle` 分支固件（触控板事件经由 `input-split` 转发至 Dongle）。 / Make sure both the right half and dongle run firmware from the same `dongle` branch build (trackpad events are forwarded over `input-split`).
* **触控板太快或太慢 / Trackpad too fast or slow**：见「触控板调节」。 / See *Trackpad Tuning*.

---

## 社区与支持 / Community & Support

* 官网 / Website: [cubekb.com](https://cubekb.com) — 商店、使用说明、教程 / shop, user guides, tutorials
* MIX 使用说明 / MIX user guide: [cubekb.com/wiki/products/mix](https://cubekb.com/wiki/products/mix)
* 邮箱 / Email: [cubekb_studio@outlook.com](mailto:cubekb_studio@outlook.com)
* QQ 群 / QQ group: **1037094476**

欢迎加群或发邮件交流编译、固件和改装问题。 / Join the group or email us for build help, firmware discussion and customization.

---

## 致谢 / Credits

* [ZMK Firmware](https://github.com/zmkfirmware/zmk)
* [geeksville/cirque-input-module](https://github.com/geeksville/cirque-input-module), a fork of [petejohanson/cirque-input-module](https://github.com/petejohanson/cirque-input-module)

Please refer to each upstream project for its license and documentation.
