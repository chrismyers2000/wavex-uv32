# Transmit power levels

WaveX gives the UV-32 six transmit power levels: **0.1W, 0.5W, 1W, 2.5W, 5W and 10W**. Each one is a value of the radio chip's power register, picked from the measurements on this page. The values were measured on **one UV-32** (BK4819 chip) with its battery 72 % or more charged, so your radio will be close to these numbers, not exactly on them.

> **10W means "as much as the radio gives".** No band reached 10 W on the test radio; on every band the 10W level is the highest output measured there (see [Maximum output](#maximum-output)).

## Contents

- [The levels WaveX uses](#the-levels-wavex-uses)
  - [Compared with the stock firmware](#compared-with-the-stock-firmware)
- [Maximum output](#maximum-output)
- [How the power register works](#how-the-power-register-works)
- [Bias: the main power control](#bias-the-main-power-control)
- [Gain: the drive into the amplifier](#gain-the-drive-into-the-amplifier)
- [How it was measured](#how-it-was-measured)
- [All the data](#all-the-data)

## The levels WaveX uses

Register 0x36 value and measured output for each level. One row per test frequency; WaveX uses the row of the nearest measured band for the frequency you transmit on.

| Level | 144 MHz | 151.82 MHz | 220 MHz | 433 MHz | 462 MHz |
|---|---:|---:|---:|---:|---:|
| **0.1W** | `0x48D7`<br>110 mW | `0x46D7`<br>102 mW | `0x00C7`<br>103 mW | `0x41D7`<br>104 mW | `0x3FD7`<br>98 mW |
| **0.5W** | `0x5BD7`<br>502 mW | `0x58D7`<br>532 mW | `0x5CC7`<br>503 mW | `0x59D7`<br>520 mW | `0x53D7`<br>490 mW |
| **1W** | `0x67D7`<br>1.00 W | `0x65D7`<br>1.02 W | `0x73D7`<br>1.01 W | `0x69D7`<br>1.04 W | `0x63D7`<br>979 mW |
| **2.5W** | `0x7FD7`<br>2.52 W | `0x80D7`<br>2.51 W | `0xA3D7`<br>2.54 W | `0x91D7`<br>2.59 W | `0x86D7`<br>2.46 W |
| **5W** | `0xA0D7`<br>5.20 W | `0xA0D7`<br>5.32 W | `0xE1D7`<br>5.07 W | `0xC4D7`<br>5.16 W | `0xB6D7`<br>4.90 W |
| **10W** | `0x9CFF`<br>5.24 W | `0xE0D7`<br>7.51 W | `0xF4C7`<br>6.34 W | `0xF8D7`<br>8.54 W | `0xF8FF`<br>8.06 W |

Which column WaveX uses:

| You transmit on | Values from |
|---|---|
| 136-148 MHz | 144 MHz |
| 148-197 MHz | 151.82 MHz |
| 197-330 MHz | 220 MHz |
| 330-450 MHz | 433 MHz |
| 450-520 MHz | 462 MHz |

### Compared with the stock firmware

The stock firmware has three levels, with one register value for each on every band. Both sets were keyed through the finished firmware on the same day and battery (each value is the median of its key-ups: 1 to 5 per setting):

<picture>
  <source media="(prefers-color-scheme: dark)" srcset="img/power/stock-vs-wavex-dark.svg">
  <img alt="Stock Low, Mid and High against the six WaveX levels, per band" src="img/power/stock-vs-wavex-light.svg">
</picture>

| | 144 MHz | 151.82 MHz | 220 MHz | 433 MHz | 462 MHz |
|---|---:|---:|---:|---:|---:|
| Stock Low `0x64D7` | 807 mW | 919 mW | 577 mW | 744 mW | 891 mW |
| Stock Mid `0x96FF` | 4.03 W | 3.66 W | 1.82 W | 2.35 W | 2.82 W |
| Stock High `0xC8FF` | 4.52 W | 5.80 W | 3.64 W | 4.70 W | 5.01 W |
| **WaveX 0.1W** | 90 mW | 87 mW | 102 mW | 93 mW | 88 mW |
| **WaveX 0.5W** | 509 mW | 459 mW | 511 mW | 466 mW | 444 mW |
| **WaveX 1W** | 1.02 W | 971 mW | 1.02 W | 931 mW | 885 mW |
| **WaveX 2.5W** | 2.27 W | 2.30 W | 2.28 W | 2.34 W | 2.22 W |
| **WaveX 5W** | 4.54 W | 4.59 W | 4.55 W | 4.66 W | 4.43 W |
| **WaveX 10W** | 4.54 W | 6.48 W | 6.43 W | 6.59 W | 6.26 W |

- **Stock Low** gave 577 mW to 919 mW depending on the band; **WaveX 1W** is within 0.6 dB of 1 W on every band.
- **Stock Mid** gave anything from 1.82 W to 4.03 W; WaveX 2.5W and 5W split that range into two steps that land in the same place on every band.
- **Stock High** left power unused on 220 MHz (+2.5 dB with WaveX 10W), 433 MHz (+1.5 dB with WaveX 10W), 462 MHz (+1.0 dB with WaveX 10W). On 144 MHz and 151.82 MHz both are at the band's ceiling and give the same output, within the meter's 0.5 dB steps.
- **0.1W and 0.5W are new**: the stock firmware could not go below Low.

These numbers are lower at the top than the main tables because the battery was weaker on the day (see [Battery charge moves the top end](#battery-charge-moves-the-top-end)).

How close each level came to its target (0 dB = exactly on target; ±1 dB is about ±25 % in watts):

<picture>
  <source media="(prefers-color-scheme: dark)" srcset="img/power/levels-error-dark.svg">
  <img alt="Measured output minus target in dB for each level and band" src="img/power/levels-error-light.svg">
</picture>

### Do the values repeat?

Every chosen register was keyed again at the end of the run. 0.1W to 2.5W came back within 0.5 dB (about ±12 % in watts). 5W and 10W depend on the battery (next section).

| Band | 0.1W | 0.5W | 1W | 2.5W |
|---|---:|---:|---:|---:|
| 144 MHz | 110 mW → 99 mW | 502 mW → 559 mW | 1.00 W → 994 mW | 2.52 W → 2.50 W |
| 151.82 MHz | 102 mW → 101 mW | 532 mW → 505 mW | 1.02 W → 1.01 W | 2.51 W → 2.53 W |
| 220 MHz | 103 mW → 113 mW | 503 mW → 503 mW | 1.01 W → 1.00 W | 2.54 W → 2.52 W |
| 433 MHz | 104 mW → 103 mW | 520 mW → 516 mW | 1.04 W → 1.03 W | 2.59 W → 2.59 W |
| 462 MHz | 98 mW → 97 mW | 490 mW → 487 mW | 979 mW → 972 mW | 2.46 W → 2.44 W |

(first reading → repeat)

### Battery charge moves the top end

The low levels do not depend on the battery, but the maximum does. The same 10W registers, with the battery at different charge (the first sweep started with a full battery and was at 72 % or more for every chosen value):

| Band | Register | First sweep | Battery 72 % | Battery about 50 % |
|---|---|---:|---:|---:|
| 144 MHz | `0x9CFF` | 5.24 W | 4.44 W | 4.28 W |
| 151.82 MHz | `0xE0D7` | 7.51 W | 6.36 W | 6.14 W |
| 220 MHz | `0xF4C7` | 6.34 W | 6.34 W | 6.11 W |
| 433 MHz | `0xF8D7` | 8.54 W | 6.45 W | 6.26 W |
| 462 MHz | `0xF8FF` | 8.06 W | 6.88 W | 5.96 W |

## Maximum output

<picture>
  <source media="(prefers-color-scheme: dark)" srcset="img/power/max-dark.svg">
  <img alt="Maximum measured output per band" src="img/power/max-light.svg">
</picture>

| Band | Maximum | Register WaveX uses (lowest that reaches the maximum) |
|---|---:|---|
| 144 MHz | 5.24 W | `0x9CFF` |
| 151.82 MHz | 7.51 W | `0xE0D7` |
| 220 MHz | 6.34 W | `0xF4C7` |
| 433 MHz | 8.54 W | `0xF8D7` |
| 462 MHz | 8.06 W | `0xF8FF` |

Past that point more bias or more gain changes nothing: the power amplifier is giving all it can.

For what the stock firmware's three values give, see [Compared with the stock firmware](#compared-with-the-stock-firmware).

## How the power register works

The BK4819 chip's register **0x36** sets the transmit power. Its two bytes do different jobs:

```
 bit  15 ............ 8 | 7 | 6 | 5  4  3 | 2  1  0
      PA bias (0-255)    | PA| ? | gain 1  | gain 2
                         | on|   | (0-7)   | (0-7)
```

- **Bias** (high byte) sets how hard the radio's power amplifier is turned on. It is the main power control.
- **Bit 7** switches the amplifier output on. With it clear, nothing is transmitted.
- **Gain 1 and gain 2** set two driver stages inside the chip, which feed the amplifier.
- **Bit 6** is set in every stock value; its job is not known.

The stock firmware used `0x64D7` (Low), `0x96FF` (Mid) and `0xC8FF` (High). `D7` is gain 1 = 2, gain 2 = 7; `FF` is both gains at 7, the most drive there is.

## Bias: the main power control

Output against the bias byte, gain byte `D7`, every 8 steps from `0x00` to `0xFF`. Dashed lines are the six levels' targets.

<picture>
  <source media="(prefers-color-scheme: dark)" srcset="img/power/bias-d7-dark.svg">
  <img alt="Output in watts against the bias byte for five frequencies" src="img/power/bias-d7-light.svg">
</picture>

- **144 and 151.82 MHz:** nothing comes out below bias `0x40`; from there the output rises steadily, then stops at the band's maximum.
- **220 MHz:** about 0.75 W comes out even at bias `0x00`. Bias only starts to matter above `0x68`. The UV-32 is not built for this band; the low levels there come from the gain bits instead (next section).
- **433 and 462 MHz:** a floor of 60-80 mW at low bias, then a steady rise.

The same sweep with gain byte `FF` (dashed) next to `D7` (solid):

<picture>
  <source media="(prefers-color-scheme: dark)" srcset="img/power/bias-d7-ff-dark.svg">
  <img alt="D7 against FF for each frequency" src="img/power/bias-d7-ff-light.svg">
</picture>

More drive (`FF`) only raises the **floor** at low bias, where signal leaks through the nearly-off amplifier. In the middle the two are within about 1 dB, and at the top they reach the same ceiling: more drive gives no more power once the amplifier is at its limit.

## Gain: the drive into the amplifier

All 64 combinations of gain 1 and gain 2, at bias `0x00` (amplifier nearly off) and bias `0x80` (half on). Bits 7 and 6 set, as in the stock values.

<picture>
  <source media="(prefers-color-scheme: dark)" srcset="img/power/gain-map-dark.svg">
  <img alt="Output for every gain 1 and gain 2 combination at bias 0x00 and 0x80" src="img/power/gain-map-light.svg">
</picture>

The gain bits are what make the lowest levels possible on 220, 433 and 462 MHz, where bias alone cannot get the output down far enough.

Bit 6 clear, at 433 MHz (same value with bit 6 set in brackets):

| Register | Output | With bit 6 set |
|---|---:|---:|
| `0x8097` | 1.64 W | 1.68 W (`0x80D7`) |
| `0x80BF` | 1.46 W | 1.50 W (`0x80FF`) |
| `0x0097` | 65 mW | 72 mW (`0x00D7`) |
| `0x00BF` | 184 mW | 200 mW (`0x00FF`) |

## How it was measured

- **Radio:** one UV-32 (BK4819), battery charged before the run; on a charger for the later part, which did not keep up: the battery fell to about 50 % by the end (the battery % of every key-up is in the data). Test firmware set register 0x36 directly and keyed a plain carrier for 1.5 s per value; one key-up per value.
- **Meter:** tinySA Ultra, firmware v1.4-345 after its LEVEL CAL, zero span on the test frequency, RBW 30 kHz, internal attenuator 0 dB. Its readings come in steps of about 0.5 dB, which is why some curves climb in small stairs. A repeat with its internal 10 dB attenuator gave the same 5.24 W at the 144 MHz ceiling, so the meter was not overloaded.
- **Attenuators:** 30 dB + 40 dB in series between radio and meter. Their loss was measured at each frequency with a steady HackRF carrier: reference straight into the tinySA, then through each attenuator. The output on this page is the tinySA reading plus that loss.

| Frequency | 30 dB attenuator | 40 dB attenuator | Both in series (used) |
|---|---:|---:|---:|
| 144 MHz | 29.0 dB | 39.0 dB | 69.1 dB |
| 220 MHz | 29.8 dB | 39.8 dB | 68.8 dB |
| 433 MHz | 30.1 dB | 40.0 dB | 69.0 dB |
| 462 MHz | 30.0 dB | 40.0 dB | 69.5 dB |

151.82 MHz uses the 144 MHz loss (69.1 dB). One 433 MHz reference reading came out 6 dB high and was repeated; the repeat agreed with the other frequencies and is the one used.

- **Frequencies:** 144, 151.82 (MURS channel 1), 220, 433 and 462 MHz.
- **Repeats:** where a register was measured more than once, the readings are averaged (in dB). Repeats agreed within 0.5 dB, except at the top end, which falls as the battery drains.
- **Shots:** 1397 key-ups in all.

## All the data

Every reading is in [`data/power_levels.csv`](data/power_levels.csv) (one row per key-up: frequency, register, bias, gain byte, raw tinySA dBm, attenuator loss, output dBm and W, kind of shot, battery %). The tables below are the same data, laid out. The key-ups through the finished firmware (six levels and the stock values) are in [`data/firmware_check.csv`](data/firmware_check.csv).

<details><summary><b>Bias sweep, every value</b> (output in watts)</summary>

| Bias | 144 D7 | 144 FF | 151.82 D7 | 151.82 FF | 220 D7 | 220 FF | 433 D7 | 433 FF | 462 D7 | 462 FF |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| `0x00` | <1 mW | <1 mW | <1 mW | <1 mW | 748 mW | 839 mW | 77 mW | 213 mW | 57 mW | 286 mW |
| `0x08` | 1 mW | <1 mW | <1 mW | <1 mW | 748 mW | 839 mW | 77 mW | 213 mW | 57 mW | 286 mW |
| `0x10` | 1 mW | <1 mW | <1 mW | <1 mW | 748 mW | 839 mW | 76 mW | 213 mW | 57 mW | 286 mW |
| `0x18` | <1 mW | <1 mW | <1 mW | <1 mW | 748 mW | 839 mW | 76 mW | 213 mW | 57 mW | 286 mW |
| `0x20` | <1 mW | <1 mW | <1 mW | <1 mW | 748 mW | 839 mW | 76 mW | 213 mW | 57 mW | 286 mW |
| `0x28` | 1 mW | <1 mW | <1 mW | <1 mW | 748 mW | 839 mW | 76 mW | 213 mW | 57 mW | 286 mW |
| `0x30` | <1 mW | <1 mW | <1 mW | <1 mW | 748 mW | 839 mW | 76 mW | 213 mW | 57 mW | 286 mW |
| `0x38` | <1 mW | 3 mW | 3 mW | 2 mW | 748 mW | 839 mW | 76 mW | 213 mW | 57 mW | 286 mW |
| `0x40` | 29 mW | 33 mW | 42 mW | 42 mW | 748 mW | 839 mW | 96 mW | 213 mW | 129 mW | 286 mW |
| `0x48` | 116 mW | 117 mW | 150 mW | 150 mW | 748 mW | 839 mW | 270 mW | 213 mW | 257 mW | 286 mW |
| `0x50` | 261 mW | 263 mW | 335 mW | 299 mW | 748 mW | 839 mW | 340 mW | 239 mW | 456 mW | 286 mW |
| `0x58` | 464 mW | 524 mW | 532 mW | 532 mW | 748 mW | 839 mW | 480 mW | 425 mW | 911 mW | 453 mW |
| `0x60` | 825 mW | 831 mW | 843 mW | 843 mW | 748 mW | 839 mW | 678 mW | 600 mW | 812 mW | 640 mW |
| `0x68` | 1.16 W | 1.17 W | 1.19 W | 1.19 W | 748 mW | 839 mW | 958 mW | 847 mW | 1.15 W | 904 mW |
| `0x70` | 1.65 W | 1.66 W | 1.68 W | 1.50 W | 839 mW | 839 mW | 1.21 W | 1.07 W | 1.44 W | 1.28 W |
| `0x78` | 2.07 W | 2.34 W | 2.12 W | 2.12 W | 1.06 W | 1.06 W | 1.52 W | 1.34 W | 1.82 W | 1.61 W |
| `0x80` | 2.93 W | 2.95 W | 2.66 W | 2.66 W | 1.33 W | 1.33 W | 1.70 W | 1.51 W | 2.02 W | 1.80 W |
| `0x88` | 3.28 W | 3.31 W | 2.99 W | 2.99 W | 1.67 W | 1.49 W | 2.14 W | 1.90 W | 2.55 W | 2.27 W |
| `0x90` | 4.13 W | 4.16 W | 3.76 W | 3.35 W | 1.88 W | 1.67 W | 2.41 W | 2.13 W | 2.86 W | 2.55 W |
| `0x98` | 4.64 W | 4.67 W | 4.22 W | 4.22 W | 2.11 W | 1.88 W | 2.70 W | 2.68 W | 3.63 W | 3.21 W |
| `0xA0` | 5.20 W | 5.24 W | 5.32 W | 4.74 W | 2.36 W | 2.36 W | 3.03 W | 3.01 W | 3.63 W | 3.60 W |
| `0xA8` | 5.20 W | 5.24 W | 5.32 W | 5.32 W | 2.65 W | 2.65 W | 3.40 W | 3.37 W | 4.07 W | 3.60 W |
| `0xB0` | 5.20 W | 5.24 W | 6.69 W | 6.69 W | 2.98 W | 2.65 W | 3.81 W | 3.79 W | 4.56 W | 4.04 W |
| `0xB8` | 5.24 W | 5.24 W | 6.69 W | 6.69 W | 3.34 W | 2.98 W | 4.28 W | 3.79 W | 5.12 W | 4.53 W |
| `0xC0` | 5.24 W | 5.24 W | 6.69 W | 6.69 W | 3.34 W | 3.34 W | 4.80 W | 4.25 W | 5.75 W | 5.08 W |
| `0xC8` | 5.24 W | 5.24 W | 6.69 W | 6.69 W | 3.75 W | 3.75 W | 5.39 W | 4.77 W | 5.70 W | 5.70 W |
| `0xD0` | 5.24 W | 5.24 W | 6.69 W | 6.69 W | 4.20 W | 3.75 W | 5.39 W | 5.35 W | 6.40 W | 6.40 W |
| `0xD8` | 5.24 W | 5.24 W | 6.69 W | 6.69 W | 4.20 W | 4.20 W | 6.04 W | 6.00 W | 6.40 W | 6.40 W |
| `0xE0` | 5.24 W | 5.24 W | 7.51 W | 7.51 W | 4.72 W | 4.72 W | 6.04 W | 6.00 W | 7.18 W | 7.18 W |
| `0xE8` | 5.20 W | 5.24 W | 7.51 W | 7.51 W | 5.29 W | 5.29 W | 6.78 W | 6.73 W | 7.18 W | 7.18 W |
| `0xF0` | 5.20 W | 5.24 W | 7.51 W | 7.51 W | 5.94 W | 5.29 W | 6.78 W | 6.73 W | 7.18 W | 7.18 W |
| `0xF8` | 5.20 W | 5.24 W | 7.51 W | 7.51 W | 5.94 W | 5.94 W | 8.54 W | 8.47 W | 7.18 W | 8.06 W |
| `0xFF` | 5.20 W | 5.24 W | 7.51 W | 7.51 W | 5.94 W | 5.94 W | 8.54 W | 8.47 W | 7.18 W | 7.18 W |

</details>

<details><summary><b>Gain map, 144 MHz, bias 0x00</b></summary>

| gain 1 \ gain 2 | 0 | 1 | 2 | 3 | 4 | 5 | 6 | 7 |
|---|---:|---:|---:|---:|---:|---:|---:|---:|
| **0** | – | – | – | – | – | – | – | – |
| **1** | – | – | – | – | – | – | <1 mW | <1 mW |
| **2** | – | – | – | – | <1 mW | <1 mW | <1 mW | <1 mW |
| **3** | – | – | – | <1 mW | <1 mW | <1 mW | <1 mW | 1 mW |
| **4** | – | – | <1 mW | <1 mW | <1 mW | <1 mW | 2 mW | 1 mW |
| **5** | – | <1 mW | <1 mW | <1 mW | 1 mW | <1 mW | 1 mW | <1 mW |
| **6** | <1 mW | <1 mW | <1 mW | <1 mW | <1 mW | <1 mW | <1 mW | <1 mW |
| **7** | <1 mW | <1 mW | <1 mW | <1 mW | <1 mW | <1 mW | <1 mW | <1 mW |

</details>

<details><summary><b>Gain map, 151.82 MHz, bias 0x00</b></summary>

| gain 1 \ gain 2 | 0 | 1 | 2 | 3 | 4 | 5 | 6 | 7 |
|---|---:|---:|---:|---:|---:|---:|---:|---:|
| **0** | – | – | – | – | – | – | – | – |
| **1** | – | – | – | – | – | – | <1 mW | <1 mW |
| **2** | – | – | – | – | <1 mW | <1 mW | <1 mW | <1 mW |
| **3** | – | – | – | <1 mW | <1 mW | <1 mW | <1 mW | <1 mW |
| **4** | – | – | <1 mW | <1 mW | <1 mW | <1 mW | <1 mW | 2 mW |
| **5** | – | <1 mW | <1 mW | <1 mW | <1 mW | <1 mW | <1 mW | 1 mW |
| **6** | <1 mW | <1 mW | <1 mW | <1 mW | <1 mW | <1 mW | <1 mW | <1 mW |
| **7** | <1 mW | <1 mW | <1 mW | <1 mW | <1 mW | <1 mW | <1 mW | <1 mW |

</details>

<details><summary><b>Gain map, 220 MHz, bias 0x00</b></summary>

| gain 1 \ gain 2 | 0 | 1 | 2 | 3 | 4 | 5 | 6 | 7 |
|---|---:|---:|---:|---:|---:|---:|---:|---:|
| **0** | – | – | – | – | – | – | <1 mW | 93 mW |
| **1** | – | 30 mW | – | – | 53 mW | 296 mW | 468 mW | 590 mW |
| **2** | – | – | <1 mW | 332 mW | 526 mW | 590 mW | 662 mW | 662 mW |
| **3** | <1 mW | 26 mW | 372 mW | 590 mW | 662 mW | 662 mW | 662 mW | 742 mW |
| **4** | 105 mW | 372 mW | 526 mW | 662 mW | 662 mW | 662 mW | 742 mW | 742 mW |
| **5** | 372 mW | 526 mW | 590 mW | 662 mW | 742 mW | 742 mW | 742 mW | 742 mW |
| **6** | 526 mW | 590 mW | 662 mW | 662 mW | 742 mW | 742 mW | 742 mW | 742 mW |
| **7** | 590 mW | 662 mW | 662 mW | 742 mW | 742 mW | 742 mW | 742 mW | 742 mW |

</details>

<details><summary><b>Gain map, 433 MHz, bias 0x00</b></summary>

| gain 1 \ gain 2 | 0 | 1 | 2 | 3 | 4 | 5 | 6 | 7 |
|---|---:|---:|---:|---:|---:|---:|---:|---:|
| **0** | – | – | – | – | – | – | – | – |
| **1** | – | – | – | – | – | – | <1 mW | 1 mW |
| **2** | – | – | – | – | <1 mW | 2 mW | 38 mW | 67 mW |
| **3** | – | – | – | <1 mW | 33 mW | 59 mW | 94 mW | 132 mW |
| **4** | – | – | <1 mW | 26 mW | 66 mW | 105 mW | 149 mW | 167 mW |
| **5** | – | <1 mW | 1 mW | 59 mW | 105 mW | 149 mW | 167 mW | 187 mW |
| **6** | <1 mW | <1 mW | 33 mW | 84 mW | 132 mW | 167 mW | 187 mW | 187 mW |
| **7** | <1 mW | 4 mW | 53 mW | 105 mW | 149 mW | 167 mW | 187 mW | 187 mW |

</details>

<details><summary><b>Gain map, 462 MHz, bias 0x00</b></summary>

| gain 1 \ gain 2 | 0 | 1 | 2 | 3 | 4 | 5 | 6 | 7 |
|---|---:|---:|---:|---:|---:|---:|---:|---:|
| **0** | – | – | – | – | – | – | – | – |
| **1** | – | – | – | – | – | – | <1 mW | <1 mW |
| **2** | – | – | – | – | <1 mW | <1 mW | 14 mW | 70 mW |
| **3** | – | – | – | <1 mW | 63 mW | 56 mW | 125 mW | 177 mW |
| **4** | – | – | <1 mW | 2 mW | 88 mW | 140 mW | 198 mW | 222 mW |
| **5** | – | <1 mW | <1 mW | 63 mW | 157 mW | 198 mW | 249 mW | 249 mW |
| **6** | – | <1 mW | 8 mW | 125 mW | 198 mW | 249 mW | 249 mW | 280 mW |
| **7** | <1 mW | <1 mW | 50 mW | 177 mW | 249 mW | 249 mW | 280 mW | 280 mW |

</details>

<details><summary><b>Gain map, 144 MHz, bias 0x80</b></summary>

| gain 1 \ gain 2 | 0 | 1 | 2 | 3 | 4 | 5 | 6 | 7 |
|---|---:|---:|---:|---:|---:|---:|---:|---:|
| **0** | <1 mW | 1 mW | 8 mW | 116 mW | 584 mW | 1.16 W | 1.85 W | 2.61 W |
| **1** | 165 mW | 328 mW | 825 mW | 1.65 W | 2.32 W | 2.32 W | 2.61 W | 2.93 W |
| **2** | 925 mW | 1.47 W | 2.07 W | 2.32 W | 2.61 W | 2.61 W | 2.61 W | 2.61 W |
| **3** | 1.65 W | 2.32 W | 2.32 W | 2.93 W | 2.61 W | 2.61 W | 2.61 W | 2.61 W |
| **4** | 2.32 W | 2.32 W | 2.61 W | 2.61 W | 2.61 W | 2.61 W | 2.61 W | 2.61 W |
| **5** | 2.32 W | 2.61 W | 2.61 W | 2.61 W | 2.61 W | 2.61 W | 2.61 W | 2.61 W |
| **6** | 2.61 W | 2.61 W | 2.61 W | 2.61 W | 2.61 W | 2.61 W | 2.61 W | 2.61 W |
| **7** | 2.61 W | 2.61 W | 2.61 W | 2.61 W | 2.61 W | 2.61 W | 2.61 W | 2.61 W |

</details>

<details><summary><b>Gain map, 151.82 MHz, bias 0x80</b></summary>

| gain 1 \ gain 2 | 0 | 1 | 2 | 3 | 4 | 5 | 6 | 7 |
|---|---:|---:|---:|---:|---:|---:|---:|---:|
| **0** | <1 mW | 1 mW | 9 mW | 133 mW | 592 mW | 1.33 W | 1.87 W | 2.10 W |
| **1** | 210 mW | 374 mW | 939 mW | 1.67 W | 2.10 W | 2.10 W | 2.36 W | 2.36 W |
| **2** | 1.18 W | 1.68 W | 1.87 W | 2.10 W | 2.36 W | 2.36 W | 2.36 W | 2.36 W |
| **3** | 1.87 W | 2.10 W | 2.10 W | 2.36 W | 2.36 W | 2.36 W | 2.36 W | 2.36 W |
| **4** | 2.10 W | 2.36 W | 2.36 W | 2.36 W | 2.36 W | 2.36 W | 2.36 W | 2.36 W |
| **5** | 2.65 W | 2.36 W | 2.36 W | 2.36 W | 2.36 W | 2.36 W | 2.36 W | 2.36 W |
| **6** | 2.36 W | 2.36 W | 2.36 W | 2.36 W | 2.36 W | 2.65 W | 2.36 W | 2.36 W |
| **7** | 2.36 W | 2.36 W | 2.36 W | 2.36 W | 2.36 W | 2.36 W | 2.36 W | 2.36 W |

</details>

<details><summary><b>Gain map, 220 MHz, bias 0x80</b></summary>

| gain 1 \ gain 2 | 0 | 1 | 2 | 3 | 4 | 5 | 6 | 7 |
|---|---:|---:|---:|---:|---:|---:|---:|---:|
| **0** | 7 mW | 9 mW | 1.31 W | 585 mW | 928 mW | 1.04 W | 1.32 W | 1.32 W |
| **1** | 742 mW | 928 mW | 1.04 W | 1.17 W | 1.31 W | 1.31 W | 1.31 W | 1.31 W |
| **2** | 1.04 W | 1.17 W | 1.31 W | 1.31 W | 1.31 W | 1.31 W | 1.31 W | 1.31 W |
| **3** | 1.31 W | 1.31 W | 1.31 W | 1.31 W | 1.31 W | 1.31 W | 1.31 W | 1.31 W |
| **4** | 1.31 W | 1.31 W | 1.31 W | 1.31 W | 1.31 W | 1.31 W | 1.31 W | 1.31 W |
| **5** | 1.31 W | 1.31 W | 1.31 W | 1.31 W | 1.31 W | 1.31 W | 1.31 W | 1.31 W |
| **6** | 1.31 W | 1.31 W | 1.31 W | 1.31 W | 1.31 W | 1.31 W | 1.31 W | 1.31 W |
| **7** | 1.31 W | 1.30 W | 1.30 W | 1.30 W | 1.30 W | 1.30 W | 1.30 W | 1.30 W |

</details>

<details><summary><b>Gain map, 433 MHz, bias 0x80</b></summary>

| gain 1 \ gain 2 | 0 | 1 | 2 | 3 | 4 | 5 | 6 | 7 |
|---|---:|---:|---:|---:|---:|---:|---:|---:|
| **0** | 17 mW | 15 mW | 33 mW | 187 mW | 745 mW | 1.18 W | 1.49 W | 1.49 W |
| **1** | 419 mW | 664 mW | 1.18 W | 1.49 W | 1.67 W | 1.87 W | 1.67 W | 1.87 W |
| **2** | 1.18 W | 1.32 W | 1.49 W | 1.67 W | 1.67 W | 1.87 W | 1.87 W | 1.67 W |
| **3** | 1.49 W | 1.87 W | 1.67 W | 1.67 W | 1.87 W | 1.67 W | 1.67 W | 1.67 W |
| **4** | 1.67 W | 1.67 W | 1.67 W | 1.87 W | 1.67 W | 1.67 W | 1.67 W | 1.67 W |
| **5** | 1.67 W | 1.67 W | 1.87 W | 1.87 W | 1.67 W | 1.67 W | 1.67 W | 1.49 W |
| **6** | 1.67 W | 1.87 W | 1.87 W | 1.67 W | 1.67 W | 1.67 W | 1.67 W | 1.49 W |
| **7** | 1.67 W | 1.87 W | 1.87 W | 1.67 W | 1.67 W | 1.67 W | 1.49 W | 1.49 W |

</details>

<details><summary><b>Gain map, 462 MHz, bias 0x80</b></summary>

| gain 1 \ gain 2 | 0 | 1 | 2 | 3 | 4 | 5 | 6 | 7 |
|---|---:|---:|---:|---:|---:|---:|---:|---:|
| **0** | 1 mW | 2 mW | 3 mW | 16 mW | 125 mW | 280 mW | 885 mW | 1.57 W |
| **1** | 35 mW | 88 mW | 222 mW | 789 mW | 1.57 W | 1.77 W | 1.98 W | 1.98 W |
| **2** | 249 mW | 626 mW | 1.25 W | 1.77 W | 1.98 W | 1.98 W | 1.98 W | 1.98 W |
| **3** | 885 mW | 1.40 W | 1.77 W | 1.98 W | 1.98 W | 1.98 W | 1.98 W | 1.98 W |
| **4** | 1.40 W | 1.77 W | 1.97 W | 1.97 W | 1.97 W | 1.97 W | 1.97 W | 1.97 W |
| **5** | 1.75 W | 1.97 W | 2.21 W | 1.97 W | 1.97 W | 1.97 W | 1.97 W | 1.97 W |
| **6** | 1.97 W | 1.97 W | 1.97 W | 1.97 W | 1.97 W | 1.97 W | 1.75 W | 1.75 W |
| **7** | 1.97 W | 1.97 W | 1.97 W | 1.97 W | 1.97 W | 1.75 W | 1.75 W | 1.75 W |

</details>
