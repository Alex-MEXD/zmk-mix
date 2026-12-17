// SPDX-License-Identifier: MIT
#pragma once
#include <zephyr/bluetooth/uuid.h>

#define MIX_SERVICE BT_UUID_DECLARE_128(BT_UUID_128_ENCODE(0x4322ba00, 0xe01e, 0x4d75, 0x9ac3, 0xb8ab4137e963))
#define MIX_SAMPLE  BT_UUID_DECLARE_128(BT_UUID_128_ENCODE(0x4322ba01, 0xe01e, 0x4d75, 0x9ac3, 0xb8ab4137e963))

/* Four bytes: ASCII L/R, charge percent, little-endian millivolts. */
