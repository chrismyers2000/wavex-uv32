# Changelog

## 8.0
Includes 7.5, which was not released on its own.
- **CTCSS and DCS pages.** Settings → CTCSS and Settings → DCS replace Tone and Tone sq. Each page has **Receive** (the squelch opens only for that tone or code), **Transmit** (sent with the talk button), **Ch squelch** (channels listen for their own code) and **Auto detect** (auto tone / auto DCS on or off). Receive and transmit can differ. **#** turns a row off in one press; digits type a value (885 = 88.5 Hz, 023 = D023).
- **DCS on transmit fixed:** now sent with normal polarity, so scanners and other radios decode it.
- **Busy lock** (Settings): the talk button does nothing while someone is on the channel.
- **Tail** (Settings): a short tail tone when you let go (55 Hz for CTCSS, the 134.4 Hz turn-off code for DCS), so other radios close without a squelch burst. It also cuts off the tail from other radios.
- **VOX** (Settings): Off, or 1 (loud voice) to 5 (soft voice), using the radio chip's own voice detection.
- **CLOCK app:** stopwatch, and a countdown timer (1–99 min) that rings wherever you are; any key stops it.
- **COUNTER app:** reads the frequency of a radio keyed up close by.
- **Talk timer:** while you transmit, the screen counts down the time left before the 3-minute stop.
- **Caller ID** (Settings): shows the MDC1200 ID of whoever keys up. **DTMF** digits heard are shown on the home screen and in the DTMF app. **Auto DCS:** the DCS code a station sends is shown as `AD023`.
- **1750 Hz** (Settings): a half-second 1750 Hz burst at the start of each transmission, for repeaters that need one.
- The radio's speaker stays off while you transmit (no feedback).
- Checked on a real radio: the CTCSS/DCS pages, DCS on transmit, busy lock, tail, VOX, CLOCK, COUNTER, talk timer, 1750 Hz. Tested in an emulator only: caller ID, DTMF decoding, auto DCS.

## 7.4
- **DCS receive.** With Settings → Tone sq on, a channel with a DCS code only opens for that code, as for CTCSS tones.
- **DCS on the VFO.** Settings → Tone (was "CTCSS"): # switches between tones and the 104 DCS codes; or type one directly (885 = 88.5 Hz, 1000 = 100.0 Hz, 023 = DCS 023).
- **Roger** (Settings → Roger): Off, Beep (two short tones) or MDC (an MDC1200 PTT ID burst, as on Motorola radios). Settings → MDC ID: type your four-digit ID; saved when you leave Settings.
- DCS receive and the MDC1200 roger were tested on air.

## 7.3
The first public release since 6.8; it includes everything from 6.9 to 7.3.
- **Squelch like the stock radio.** A second squelch type, **Factory** (Settings → Sq), is now what a radio starts with: the radio chip decides from signal strength *and* noise, with the factory's thresholds for each band, so level 1–3 stays quiet on every band. The strength-only squelch of 6.8 is still there as **Classic**. Coming from 6.8, the squelch level is set to 2 once, because the same number is much tighter on the new scale.
- **The meter no longer shows noise as a signal** (Factory type). The S-meter app has a line with the numbers the chip works from (strength, noise, crackle, open or not).
- **REPEAT app:** the five repeaters closest to you by GPS with offset, tone, distance and direction; OK tunes it in. The flasher page loads the list from any CSV that has coordinates.
- **Transmit power:** Low / Mid / High now use the factory's default values (6.8's three steps were much weaker). GMRS channels 1–7 always use Low.
- **Battery saver** (Settings → Saver, off at first), **scan groups** (All, Ham, GMRS, Air, Other) and **skip with one key** while scanning, **key lock** (hold \*), **reverse** (hold Back), **NOAA weather alert** (experimental).
- Air band: AM now uses the factory's AM settings. Receive = AM keeps the old method.
- One screen font instead of two, which frees space.
- Flasher page: a clear one-way warning with a tick box, and "Save firmware file with my lists" for updates over Bluetooth.
- The clock starts on UTC until you set Settings → Zone.

## 6.8
- **Fix:** the stack had only 412 bytes and needed up to 736, so it could overwrite text-message buffers, waypoints and the scan list (random garbled texts or freezes). It now has its own 4 KB.
- Typed VFO offsets are kept separately for VHF and UHF.

## 6.7
- Auto tone: the CTCSS tone a repeater sends is detected and used when you transmit.
- VFO auto offset from the band plan (2 m ±600 kHz, 440–445 MHz +5 MHz).
- Receive modes Auto / FM / NFM / AM.

## 6.6
- Type any repeater offset: hold `#` on the home screen. Saved per channel, live RX/TX preview, out-of-band shown in red.

## 6.5
- FM watch: FM radio pauses while someone talks on your other side, then resumes.

## 6.4
- `*` switches A/B from FM radio.

## 6.3
- Firmware update over Bluetooth (Link app → Update).

## 6.0 – 6.2
- Bluetooth settings page, automatic speed matching with the module, remote keypad, channel list and live status for the Link app.

## 5.x
- iPhone-style interface, S-meter app, Bluetooth, TEXT chat bubbles and chime, background text listening.

## 4.x
- New home screen and launcher, Pac-Man, Tetris, Flappy, compass, 12-hour clock with US time zones.

## 1.x – 3.x
- TEXT messaging between radios, word prediction, speech, APRS beacon, satellites, waypoints, range scanner, GPS.

## 0.x
- First builds: receive, transmit with band limits, channels, scan, FM broadcast, GPS.
