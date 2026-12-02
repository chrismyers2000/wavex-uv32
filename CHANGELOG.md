# Changelog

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
