# Baofeng UV-32 hardware notes

What WaveX knows about the radio, found by reading what the factory program does and confirming it on a real radio. Corrections welcome.

## Processor and memory

- **MCU:** FMD FT32F072-family, ARM Cortex-M0 at 96 MHz (8 MHz HSI × 12). No hardware divide. STM32F0-style peripherals.
- **Flash:** 128 KB at `0x08000000`, 1 KB pages. Read-out protection is on (no debugger read), first 4 KB write-protected.
- **RAM:** at least 16 KB from `0x20000000`.

| Flash | Use |
|---|---|
| `0x08000000`–`0x08000FFF` | Factory update loader. **Never written by WaveX.** |
| `0x08001000`–`0x0801EFFF` | Program (120 KB max) |
| `0x0801F400` | WaveX: typed repeater offsets |
| `0x0801F800` | WaveX: GPS waypoints |
| `0x0801FC00` | WaveX: settings (32 records of 16 half-words, wear-levelled) |

| RAM | Use |
|---|---|
| `0x20000000`–`0x20000FFF` | WaveX variables |
| `0x20001000`–`0x2000100F` | Loader's interrupt jump table (tick, cable UART, GPS UART) |
| below `0x20002000` | WaveX stack (grows down) |
| `0x20002000`–`0x200037FF` | Bluetooth update routine and page buffers (only while updating) |

## Update loader (the "flash" protocol)

- USART1 on PA9 (TX) / PA10 (RX), 115200 8N1, through the programming cable.
- Frames: `AA cmd arg lenHi lenLo data… crcHi crcLo EF`, CRC-16/XMODEM over `cmd…data`.
- For ~250 ms after every reset it listens for `AA 42 00 00 00 83 F4 EF` (enter update mode). No buttons needed.
- `01` greeting → `04` [block count] → `03` block n with exactly 1024 bytes, in order → `45` finish (restarts).
- Status bytes: `06` ok, `E1` bad frame, `E2` out of order, `E3` write failed, `E5` not now.
- Blocks are stored at `0x08001000 + n×1024`. Blocks 0, 1 and the last two are sent plain; in between, block n%3 == 1 is XORed with `KDHT` and n%3 == 2 with `RBGI` (bytes `00`, `FF`, the key byte and key^`FF` are left as they are).
- The loader starts the program only if the first word (initial stack pointer) looks like a RAM address: `(word & 0x2FFE0000) == 0x20000000`.

## Memory chip

- A second flash chip (SPI NOR) on SPI1: PA5 clock, PA6 MISO, PA7 MOSI, PA8 select (low = selected), mode 3. 2 MB on the radio this was worked out on (ID `C4 60 15`); TOOLS → Radio check reports the ID.
- What the factory keeps there, from one radio's backup (other production runs may differ): settings, channels and calibration below `0x010000` (calibration records at `0xA020`, the crystal trim byte at `0xF216`), fonts and voice data between `0x020000` and `0x0EF000`, the boot picture (240 × 320, RGB565) at `0x100000`, the voice table at `0x130000`.
- **Crystal trim (8.4):** the byte at `0xF216` (0–16, 8 = none, 0.5 ppm a step) is applied to every frequency WaveX writes, as the factory program does.
- **Channel list (8.4):** `0x1F0000`–`0x1FFFFF`. A 16-byte head (`CHXB`, the channel count as a 32-bit little-endian number, 8 spare bytes), then one 28-byte record per channel: the `Chan` structure in [`src/chans.h`](../src/chans.h) (frequency in 10 Hz units, offset, number, DCS code, tone index, flags, 12-byte name) plus 2 spare bytes. A valid head with 1–1000 channels makes this list replace the one built into the program.
- **Heard log (8.1):** `0x170000`–`0x17FFFF`, 4096 entries of 16 bytes (sequence number, seconds open, frequency, UTC time, signal strength); the oldest 4 KB sector is wiped when the log comes round to it.
- The channel list and the Heard log are the only parts of the chip WaveX writes. The chip is kept in deep power-down and woken only for a read or a write: left awake, it stops the radio's power switch from working.

### Loading channels over the cable (TOOLS → Load channels)

- 115200 8N1 on the programming cable. A frame is `5A A5`, a command letter, a 3-byte address, a 2-byte length, the data, and CRC-16/XMODEM over command…data; address, length and CRC are sent high byte first.
- `H` hello: answers `06`, the chip's three ID bytes and its status byte. `E` erases the 4 KB sector at the address. `W` writes up to 256 bytes inside one 256-byte page; the radio reads them back and compares. `Q` finishes: the radio takes up the new list and leaves the loader.
- Answers: `06` done, or `15` and a reason: `C` bad CRC, `A` address not allowed (outside the channel list), `T` the chip did not finish in time, `V` the read-back differs.
- [wavexradio.com/channels](https://wavexradio.com/channels) writes the head last, so a transfer that stops half-way leaves the radio on its built-in list.

## Screen

- 240 × 320 portrait, ST7789-type controller, 8-bit parallel bus.
- D0–D7 = PB8–PB15, CS = PC10, D/C = PC11, WR = PC12, RESET = PF6, backlight = PA4 (high = on). RGB565.

## Keys

- Columns PB2–PB5 (inputs, pull-ups, low = pressed); rows PB12–PB15 driven low one at a time (shared with the screen bus).
- OK and Back connect a column straight to ground (PB3, PB2).
- Talk button: PA10 low (shared with the cable's serial receive line: needs ~48 ms of low before it counts).
- Side buttons: PD2 (upper), PF7 (lower). Knob: PC8 / PC9.

## Radio

- Radio chip register-compatible with the Beken BK4819 family, on a 3-wire bus: PC13 clock, PC14 data, PC15 select.
- PC0 / PC3 receive paths, PC1 UHF / PC2 VHF transmit paths, PC4 speaker amplifier, PC6 red transmit lamp, PC7 receive lamp.
- Useful registers: `0x30` power/mode, `0x38`/`0x39` frequency (10 Hz units), `0x43` receive filter (`0x3028` wide, `0x4048` narrow), `0x47` audio, `0x67` signal strength (the meter shows value/2 − 140 as dBm; not calibrated against a signal generator), `0x68` measured CTCSS (bit 15 clear = found, low 13 bits ≈ Hz × 20.65), `0x0C` status, `0x36` PA bias/gain.

## Squelch, the way the factory program does it

- The chip makes its own decision: bit 1 of register `0x0C` is set while a signal passes three tests at once. Strength (`0x67`) against `0x78` (open threshold in the high byte, close in the low byte), noise (`0x65`, low 7 bits) against `0x4F` (close threshold in the high byte, open in the low byte), and crackle (`0x63`) against `0x4D` / `0x4E`.
- The factory program sets `0x78` for every frequency: open = `0x73` + squelch level − a band correction, close = open − 1. Corrections: 10 on 136–150 MHz, 8 on 150–155, 6 on 155–165, 4 on 165–170, 2 on 170–180, 30 on 400–450, 28 on 450–460, 26 on 460–470, 25 above 470. Below 130 MHz it is fixed at `0x726F`.
- `0x4F` is `0x2827` on 130–180 MHz, `0x2928` from 400 MHz and `0x2F2E` elsewhere. `0x4D` / `0x4E` stay at `0xA015` / `0x5C10`.
- The factory program opens after 5 positive looks in a row and closes after 10 negative ones. WaveX's Factory squelch type uses the same registers and decision, with 3 looks to open and 6 to close; the Classic type compares `0x67` with 78 + 12 × level and ignores the chip's decision.
- Readings from one radio, for scale: an empty channel on 462 MHz gave strength 111, noise 45, crackle 48 (closed); a strong station on 162 MHz gave 178, 33, 3 (open). The values above were read out on one radio and may include its calibration.

## FM broadcast

- Separate FM chip on a 2-wire bus, PF4 data / PF5 clock, device byte `0x60`.
- PA13 selects the audio: low = FM chip, high = radio chip.

## GPS

- Power: PB0 low = on. USART2 PA2/PA3, 9600 baud NMEA.

## Bluetooth

- BLE serial module. Power PC5 high = on. UART PB6/PB7 (AF0), 9600 baud. Link pin PA14 high when connected.
- Service `FFE0`, data characteristic `FFE1`. See [BLUETOOTH.md](BLUETOOTH.md).

## Battery

- ADC channel 1 (PA1).
