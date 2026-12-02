# WaveX features

Everything WaveX adds to the Baofeng UV-32, as of firmware 6.8.

## Radio

- **Two sides, A and B.** `*` swaps. Each side remembers channel or VFO and its frequency. The side you are not on is shown in the lower card.
- **Channels and VFO.** Lower side button switches. Up to 200 channels; the flasher can load your own list from a CHIRP CSV export. Typing a frequency in VFO that matches a saved channel jumps to it.
- **Frequency entry.** Type 6 digits (e.g. `146520`). Tuning steps 5, 6.25, 12.5, 25 and 100 kHz (Back on the home screen cycles the step).
- **Receive modes.** Settings → Receive: **Auto** (AM in the air band 108–137 MHz, FM elsewhere), **FM**, **NFM** (narrow receive filter), **AM**.
- **Squelch 0–9** on P1/P2, **monitor**, **tone squelch**, CTCSS (50 standard tones) and DCS (experimental).
- **S-meter** with S-units and dBm, plus a full-screen needle meter app with peak hold.
- **Dual watch.** Watches the other side; a signal there switches you to it.
- **Scan** (`#`) through channels or VFO steps, with a **priority channel**.
- **Activity log.** The last places a signal was heard are kept.

## Repeaters

- **Typed offsets.** Hold `#` on the home screen (or Settings → Offset). Type the offset in kHz, Up = +, Down = −, OK saves. The screen shows the RX and TX frequency live, and the TX turns red if the result is outside the transmit limits.
- **Per channel.** Every channel keeps its own offset; `#` on the offset screen returns to the value from your channel list.
- **VFO auto offset.** With nothing typed, the VFO follows the band plan: 2 m pairs ±600 kHz, 440–445 MHz +5 MHz. A typed VFO offset is kept separately for VHF and UHF.
- **Auto tone.** While a repeater is heard, the CTCSS tone it sends is measured and matched to the 50 standard tones. When you transmit on that frequency and the channel has no tone of its own, that tone is sent. Shown as `A` + tone on the info line (`T` = a tone you set).

## FM broadcast

- 87.5–108 MHz on the separate FM chip. Top side button or Settings → Mode.
- **FM watch** (Settings → FM watch, on by default): while the music plays, the radio chip keeps listening on your other side. When someone talks there, the music mutes and you hear them, with their channel name in green; the music returns about 2.5 s after they stop.
- `*` leaves FM radio and switches sides.

## Transmit

- Only while the talk button is held, only on: 144–148 MHz, 420–450 MHz, GMRS 1–7 and 15–22, and the GMRS repeater inputs 467.550–467.725 MHz.
- Fixed low power, 3-minute limit per press.
- Checked on the frequency actually transmitted (after offsets), so an offset can't take you out of band.

## Apps (OK on the home screen)

| App | What it does |
|---|---|
| SCOPE | Spectrum view around the current frequency. |
| HUNT | Signal hunter: strength of one frequency, big and live, for finding a transmitter. |
| SCAN | Scan the channel list. |
| RANGE | Range scanner: sweeps a band over and over and lists where signals were found. |
| DUAL | Dual watch on/off. |
| FM | FM broadcast radio. |
| GPS | Position, altitude, speed, satellites, UTC and local time (US zones with automatic daylight saving). OK switches to a compass. |
| COMPASS | Direction of travel from GPS (while moving). |
| WAYPT | Six saved places with distance and direction from where you are. |
| SAT | Satellite passes (loaded by the flasher page for your location): next passes, countdown, pointing, Doppler-corrected receive. |
| APRS | Sends your GPS position as an APRS beacon on 144.390 MHz. |
| TEXT | Messages between radios with the radio chip's data modem: chat bubbles, delivery ticks, retries, word prediction, new-message chime, optional spoken messages. |
| DTMF | DTMF keypad. |
| SMETER | Needle S-meter. |
| PACMAN, TETRIS, SNAKE, FLAPPY | Games. |
| SETUP | Settings. |

## Bluetooth

- Settings → Bluetooth (first row): on/off, link status and speed, module name, and a live check of the module.
- **[Link app](../link.html)** for Chrome on a PC: frequency, S-meter, battery, GPS and status live; remote keypad; channel list; jump to a channel; send and receive TEXT messages; rename the module.
- **Firmware update over Bluetooth** (Link app → Update). The update routine runs from RAM, erases the first page first and writes it last, and checks the whole image with CRC32, so a cut-off update leaves the radio waiting for the cable instead of half-running.
- Protocol: [BLUETOOTH.md](BLUETOOTH.md).

## Look and feel

- iPhone-style cards and pills, 3×3 app launcher with a dock, status bar with clock, signal and battery.
- Colour themes, two font sets, normal or large text, backlight timer, spoken feedback (Settings → Speak).
- Boot logo and jingle.
- All settings saved to flash a few seconds after the last change.
