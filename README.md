<div align="center">

<img src="assets/wavex-logo.png" width="140" alt="WaveX logo">

# WaveX — custom firmware for the Baofeng UV-32

**A new operating system for a $30 handheld radio.** Typed repeater offsets, auto tone, FM radio that pauses when someone calls you, radio-to-radio texting, satellites, APRS, GPS, a spectrum scope, Bluetooth with a PC app, firmware updates over the air, and Pac-Man.

Flash it from your browser. No software to install. The factory loader is never touched.

[![Build](../../actions/workflows/build.yml/badge.svg)](../../actions/workflows/build.yml)
![Version](https://img.shields.io/badge/firmware-6.8-2EB7FF)
![Size](https://img.shields.io/badge/size-117%20of%20120%20KB-orange)
![MCU](https://img.shields.io/badge/MCU-Cortex--M0%20FT32F072-blue)
![License](https://img.shields.io/badge/license-GPL--3.0-green)
![Views](https://komarev.com/ghpvc/?username=uv32-wavex-wavex-uv32&label=views&color=8a2be2)

**[⚡ Flash it now](https://uv32-wavex.github.io/wavex-uv32/)** · **[🔵 Bluetooth Link app](https://uv32-wavex.github.io/wavex-uv32/link.html)** · **[📖 Features](docs/FEATURES.md)** · **[🛠 Hardware notes](docs/HARDWARE.md)**

<img src="screenshots/banner.png" alt="WaveX screens: home, apps, FM watch, auto tone, S-meter, settings">

</div>

> [!WARNING]
> Custom firmware can leave your radio not working until you flash it again. WaveX never writes the radio's first 4 KB (the update loader), so you can always go back over the programming cable, but **you use this at your own risk**. Transmitting needs the right licence (amateur and/or GMRS). Read [Legal and safety](#legal-and-safety) before you key up.

---

## Why

The UV-32 has a big colour screen, GPS, Bluetooth, an FM broadcast chip and a capable radio chip, and the stock firmware uses very little of it. WaveX is written from scratch in C (no vendor code) for the radio's Cortex-M0, and squeezes everything into 120 KB.

## Highlights

| | |
|---|---|
| 🔁 **Repeaters, done right** | Hold **#** and type any offset (600, 5000, 1600 kHz…). Each channel keeps its own. On VFO the offset follows the band plan automatically (2 m ±600 kHz, 70 cm +5 MHz). |
| 🎵 **Auto tone** | While you hear a repeater, WaveX reads the CTCSS tone it sends and uses it when you transmit. Shown as `A100.0` on screen. |
| 📻 **FM watch** | Listen to FM radio; when someone talks on your other side (A/B), the music pauses, you hear them, and the music comes back when they stop. |
| 💬 **TEXT** | Short messages radio-to-radio using the radio chip's built-in data modem, with delivery ticks, chat bubbles, T9-style word prediction and a chime. |
| 🛰 **Satellites** | The web page works out a week of passes for your location; the radio counts down, points you, and follows Doppler. |
| 📍 **GPS, APRS, waypoints** | Position, speed, compass, US time zones with daylight saving, six saved waypoints with distance and direction, and an APRS position beacon on 144.390. |
| 📈 **Spectrum scope, signal hunter, range scanner** | See activity across a band, hunt a transmitter by signal strength, sweep a band and list what was found. |
| 🔵 **Bluetooth + PC app** | Live S-meter, frequency and status on your PC, remote keypad, channel list, send and receive texts, and **firmware updates over Bluetooth**. Runs in Chrome; nothing to install. |
| 🎮 **Games** | Pac-Man, Tetris, Snake and Flappy. On a radio. |

Full list: **[docs/FEATURES.md](docs/FEATURES.md)**

<div align="center">
<img src="screenshots/auto-tone.png" width="200"> <img src="screenshots/fm-watch.png" width="200"> <img src="screenshots/smeter.png" width="200">
</div>

## Flash it in 2 minutes

You need: a UV-32, its USB programming cable (Kenwood-style two-pin, CH340), and **Chrome or Edge on a computer** (they support Web Serial).

1. Close CHIRP if it's open, plug in the cable and turn the radio on.
2. Open **[the flasher](https://uv32-wavex.github.io/wavex-uv32/)** (or download `index.html` and open it from disk).
3. Click **Start** and pick the port named **USB-SERIAL CH340**. The page puts the radio in update mode by itself; no buttons to hold. It takes about 15 seconds.
4. When the radio shows a frequency, click **Done** and unplug the cable (the speaker stays silent while the cable is in).

Optional on the same page: load your own channel list from a **CHIRP CSV export**, and load satellite passes for your location.

**Already on WaveX 6.3 or newer?** Update without the cable: open the [Link app](https://uv32-wavex.github.io/wavex-uv32/link.html), connect over Bluetooth, go to **Update** and pick the new `index.html` or `.bin`.

**Going back:** the loader is never touched, so flashing again (WaveX or the factory firmware) always works over the cable.

## Keys at a glance

| Key | Home screen |
|---|---|
| 0–9 | type a frequency (VFO) or channel number |
| ▲ / ▼ | next / previous channel or step |
| **\*** | switch side A ⇄ B (also leaves FM radio) |
| **#** short | scan on/off · **hold #** type the repeater offset |
| P1 / P2 | squelch down / up |
| OK | apps |
| Top side button | FM broadcast on/off |
| Lower side button | channels ⇄ VFO |

## Build from source

```sh
sudo apt install clang lld llvm      # or: brew install llvm lld
cd src
python3 gen_chans.py                 # only if you edited channels.csv
sh build.sh                          # -> wavex-uv32.bin
```

The build is reproducible: `src/` builds byte-for-byte into `firmware/wavex-uv32-6.8.bin`. GitHub Actions builds every push.

How it fits: plain C, no libraries, no hardware divide (Cortex-M0), `clang -Oz`, linked at `0x08001000` behind the factory loader. Every radio-chip register sequence was worked out by reading what the factory program writes; see **[docs/HARDWARE.md](docs/HARDWARE.md)**.

## Status

| | |
|---|---|
| ✅ Confirmed on a real radio | Receive, screen, keys, squelch, scan, transmit (low power), FM broadcast, GPS, TEXT between radios, speech, Bluetooth link (9600 baud) and the PC app |
| 🧪 Tested in an emulator only (feedback welcome) | Update over Bluetooth, FM watch, typed/auto offsets, auto tone, NFM, the 6.8 memory layout |

If you try something from the second row, please [open an issue](../../issues/new/choose) with what happened.

## Legal and safety

- **Transmit is locked in the firmware** to: 144–148 MHz, 420–450 MHz (US amateur), GMRS channels 1–7 and 15–22 and the eight GMRS repeater inputs. Low power only, 3 minutes per press. Everything else is receive-only. The limits are checked on the frequency you actually transmit on (after the offset).
- You need an **amateur licence** for the ham bands and a **GMRS licence** for GMRS (US). Check your own country's rules.
- Changing the firmware of a radio may affect its equipment certification for some services. That's your call; know your rules.
- No warranty. Not affiliated with or endorsed by Baofeng.

## Contributing

Issues and pull requests are welcome, especially reports from real radios. Good first ideas: key lock, battery saver, a better squelch using the chip's noise reading, an AM gain fix for the air band.

## License

GPL-3.0, see [LICENSE](LICENSE). Screen fonts are rendered from DejaVu fonts (Bitstream Vera / DejaVu licence).

<div align="center">

⭐ **If WaveX is useful to you, a star helps other UV-32 owners find it.**

</div>
