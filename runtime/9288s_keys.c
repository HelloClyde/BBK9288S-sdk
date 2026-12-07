#include "9288s_sdk.h"
#include "9288s_keys.h"

static uint8_t read_keys(void) {
    const volatile uint8_t *k5 = (const volatile uint8_t *)0x000402c1u;
    const volatile uint8_t *p0 = (const volatile uint8_t *)0x000402d1u;
    return bb9288_keys_decode((*k5 & 0x0fu) | (*p0 & 0x30u));
}

int bb9288_keys_init(bb9288_keys_t *keys) {
    /* These GPIO and keyboard-state mappings are known on the 20060802
     * firmware. Check the GUI and IAL signatures before reading them. */
    keys->available = tpDL_GUITable &&
        (uintptr_t)tpDL_GUITable->GetMessage == 0x02037720u &&
        *(const volatile uint32_t *)0x02380094u == 0x02007a4au;
    bb9288_keys_reset(keys);
    return keys->available;
}

void bb9288_keys_reset(bb9288_keys_t *keys) {
    bb9288_keys_seed(keys, keys->available ? read_keys() : 0);
}

uint8_t bb9288_keys_poll(bb9288_keys_t *keys) {
    return keys->available ? bb9288_keys_filter(keys, read_keys()) : 0;
}

int bb9288_keys_firmware_down(const bb9288_keys_t *keys, uint8_t button) {
    static const uint8_t buttons[] = {
        BB9288_KEY_RIGHT, BB9288_KEY_LEFT, BB9288_KEY_DOWN, BB9288_KEY_UP,
        BB9288_KEY_EXIT, BB9288_KEY_CONFIRM
    };
    const volatile uint8_t *states = (const volatile uint8_t *)0x0226816cu;
    if (!keys->available) return 0;
    /* IAL GetKeyboardState uses indices 1–6 for these physical inputs. */
    for (unsigned i = 0; i < sizeof(buttons); ++i) {
        if (buttons[i] == button) return states[i + 1] != 0;
    }
    return 0;
}
