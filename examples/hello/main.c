#include "9288s_sdk.h"

/* Native GUI call: parameters R6-R9, result R4. */
bb9288_word_t App_Main(void) {
    return bb9288_gui_message_box(BB9288_HWND_DESKTOP,
        (const signed char *)"9288S SDK ready!", (const signed char *)"Hello 9288S",
        BB9288_MB_OK);
}

/* Component-test metadata; not a replacement for a GUI run. */
const unsigned int sdk_messagebox_offset = __builtin_offsetof(T_GUI_RelocationTable, MessageBox);
const unsigned int sdk_ok_style = BB9288_MB_OK;
const unsigned int sdk_desktop = BB9288_HWND_DESKTOP;
