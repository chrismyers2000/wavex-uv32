/* 8.5f: six transmit power levels, 0.1 W to 10 W, as register 0x36 values per band (bias in the top
 * byte, gain below). Measured on one UV-32 (4819 chip) with a fully charged battery, through 70 dB of
 * attenuators into a tinySA, at 144, 220, 433 and 462 MHz: other radios will be close, not exact.
 * Frequencies are in 10 Hz units, as everywhere in main.c. */
#ifndef WAVEX_POWER_LEVELS_H
#define WAVEX_POWER_LEVELS_H
#include <stdint.h>
#define PL_N  6u                                   /* 0.1W 0.5W 1W 2.5W 5W 10W */
#define PL_1W 2u                                   /* the default, and the cap wherever power is forced low */
static const char *const pl_name[PL_N] = { "0.1W", "0.5W", "1W", "2.5W", "5W", "10W" };
/* rows: 136-174 MHz (measured at 144), 220-260 (220), 400-450 (433), 450-520 (462) */
static const uint16_t pl_tab[4][PL_N] = {
    { 0x64D7, 0x64D7, 0x64D7, 0x96FF, 0xC8FF, 0xC8FF },
    { 0x64D7, 0x64D7, 0x64D7, 0x96FF, 0xC8FF, 0xC8FF },
    { 0x64D7, 0x64D7, 0x64D7, 0x96FF, 0xC8FF, 0xC8FF },
    { 0x64D7, 0x64D7, 0x64D7, 0x96FF, 0xC8FF, 0xC8FF },
};
static inline uint32_t pl_band(uint32_t f)          /* the nearest measured band */
{
    return f < 19700000u ? 0u : f < 33000000u ? 1u : f < 45000000u ? 2u : 3u;
}
static inline uint32_t pl_reg(uint32_t lvl, uint32_t f)
{
    return pl_tab[pl_band(f)][lvl < PL_N ? lvl : PL_1W];
}
static inline uint32_t pl_from_old(uint32_t old)     /* 8.5e Low / Mid / High (0-2), also a channel's own power */
{
    return old == 1u ? 3u : old == 2u ? 4u : PL_1W;
}
static inline uint32_t pl_cap(uint32_t lvl)          /* forced low: never above 1W, never raised */
{
    return lvl < PL_1W ? lvl : PL_1W;
}
static inline uint32_t pl_word_level(uint32_t w, uint32_t old_txp)   /* the saved word: 1-6, else from 8.5e's setting */
{
    return w >= 1u && w <= PL_N ? w - 1u : pl_from_old(old_txp);
}
#endif
