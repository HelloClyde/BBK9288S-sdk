#ifndef BB9288_KEYS_H
#define BB9288_KEYS_H

#include <stdint.h>

enum {
    BB9288_KEY_CONFIRM = 0x01, BB9288_KEY_EXIT = 0x02,
    BB9288_KEY_RIGHT = 0x10, BB9288_KEY_LEFT = 0x20,
    BB9288_KEY_UP = 0x40, BB9288_KEY_DOWN = 0x80
};

typedef struct {
    uint8_t previous, stable, blocked, available;
} bb9288_keys_t;

/* Call after enabling the firmware keyboard. A zero result leaves polling
 * disabled so the application can use its ordinary GUI key messages. */
int bb9288_keys_init(bb9288_keys_t *keys);
void bb9288_keys_reset(bb9288_keys_t *keys);
uint8_t bb9288_keys_poll(bb9288_keys_t *keys);
int bb9288_keys_firmware_down(const bb9288_keys_t *keys, uint8_t button);

/* These helpers also allow the hardware sampling and debounce to be tested
 * independently. The low six level bits are K5.0–3, P0.4 and P0.5. */
static inline uint8_t bb9288_keys_decode(uint8_t levels) {
    unsigned pressed = (uint8_t)~levels;
    unsigned horizontal = (pressed & 3u) << 4;
    unsigned down = (pressed & 4u) ? BB9288_KEY_DOWN : 0;
    unsigned up = (pressed & 8u) ? BB9288_KEY_UP : 0;
    unsigned exit_key = (pressed & 0x10u) >> 3;
    unsigned confirm = (pressed & 0x20u) >> 5;
    return (uint8_t)(horizontal | down | up | exit_key | confirm);
}

static inline void bb9288_keys_seed(bb9288_keys_t *keys, uint8_t pressed) {
    keys->previous = keys->stable = keys->blocked = pressed;
}

static inline uint8_t bb9288_keys_filter(bb9288_keys_t *keys, uint8_t pressed) {
    uint8_t changed = keys->previous ^ pressed;
    keys->stable = (keys->stable & changed) | (pressed & ~changed);
    keys->previous = pressed;
    keys->blocked &= keys->stable;
    return keys->stable & ~keys->blocked;
}

#endif
