#include "9288s_sdk.h"
#include "9288s_keys.h"
#include "9288s_pcm.h"

static bb9288_pcm_t pcm;
static bb9288_keys_t keys;
static bb9288_main_window_t window_setup;
static uint8_t event_keys;
static int exit_requested;
static uint16_t phase;

static uint32_t clock_tick(void) {
    SYSTIME time;
    return bb9288_get_system_time(&time) == 0 ? time.ltime : 0;
}

static bb9288_word_t window_proc(bb9288_hwnd_t window, bb9288_word_t message,
                                  bb9288_wparam_t key, bb9288_lparam_t data) {
    if (message == MSG_CLOSE || (message == MSG_KEYDOWN && key == BB9288_SCAN_ESCAPE)) {
        exit_requested = 1;
        return 0;
    }
    if (message == MSG_KILLFOCUS) event_keys = 0;
    if (message == MSG_TIMER) return 0;
    if (message == MSG_KEYDOWN || message == MSG_KEYUP) {
        uint8_t button = 0;
        if (key == BB9288_SCAN_ENTER || key == BB9288_SCAN_KEYPAD_ENTER) button = BB9288_KEY_CONFIRM;
        if (key == BB9288_SCAN_RIGHT || key == BB9288_SCAN_BLOCK_RIGHT) button = BB9288_KEY_RIGHT;
        if (message == MSG_KEYDOWN) event_keys |= button;
        else event_keys &= (uint8_t)~button;
        return 0;
    }
    return bb9288_gui_default_proc(window, message, key, data);
}

static void queue_sound(uint8_t pressed) {
    int16_t samples[BB9288_PCM_BLOCK];
    unsigned step = pressed & BB9288_KEY_RIGHT ? 4506 : 2253;
    for (unsigned i = 0; i < BB9288_PCM_BLOCK; ++i) {
        phase = (uint16_t)(phase + step);
        samples[i] = pressed & BB9288_KEY_CONFIRM ? (phase & 0x8000 ? 2400 : -2400) : 0;
    }
    (void)bb9288_pcm_write(&pcm, samples, BB9288_PCM_BLOCK);
}

bb9288_word_t App_Main(void) {
    if (!tpDL_GUITable || !tpDL_ROS33Table) return -1;
    window_setup.spCaption = (const T_BYTE *)"PCM + Keys";
    window_setup.MainWindowProc = window_proc;
    window_setup.dwStyle = WS_VISIBLE | WS_CAPTION;
    window_setup.rx = 160;
    window_setup.by = 220;
    window_setup.iBkColor = BB9288_SYS_PIXEL_LIGHTWHITE;
    bb9288_hwnd_t window = bb9288_gui_create_main(&window_setup);
    if (!window || window == BB9288_HWND_INVALID) return -1;
    bb9288_gui_show_window(window, BB9288_SW_SHOWNORMAL);
    bb9288_gui_set_active(window);
    bb9288_gui_set_focus(window);
    bb9288_gui_enable_keyboard();
    bb9288_gui_message_box(window, (const signed char *)"Hold OK for a tone. Add Right for a higher tone. Exit closes.",
                           (const signed char *)"PCM + Keys", BB9288_MB_OK);
    bb9288_keys_init(&keys);
    event_keys = 0;

    int timer = bb9288_gui_set_timer(window, 1, 1);
    int result = timer ? 0 : -1;
    bb9288_msg_t message;
    while (timer && !exit_requested) {
        if (bb9288_gui_have_message(window)) {
            if (bb9288_gui_get_message(&message, window) <= 0) break;
            bb9288_gui_translate(&message);
            bb9288_gui_dispatch(&message);
        }
        if (exit_requested) break;
        uint8_t pressed = keys.available ? bb9288_keys_poll(&keys) : event_keys;
        if (pressed & BB9288_KEY_EXIT) break;
        enum { BUFFER_BLOCKS = 8 };
        for (unsigned block = 0; block < BUFFER_BLOCKS &&
             bb9288_pcm_queued(&pcm) < BUFFER_BLOCKS * BB9288_PCM_BLOCK; ++block) {
            queue_sound(pressed);
        }
        if (!bb9288_pcm_service(&pcm, BUFFER_BLOCKS * BB9288_PCM_BLOCK, clock_tick, 1)) {
            result = -1;
            break;
        }
        bb9288_task_delay(1);
    }

    while (!bb9288_pcm_stop(&pcm)) bb9288_task_delay(1);
    if (timer) bb9288_gui_kill_timer(window, 1);
    bb9288_gui_destroy_main(window);
    bb9288_gui_throw_messages(window);
    bb9288_gui_main_cleanup(window);
    return result;
}
