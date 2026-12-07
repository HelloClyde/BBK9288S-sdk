#include "9288s_sdk.h"

/* The download-app ABI passes these service tables through a fixed table in
 * SDRAM.  The vendor CRT also initializes hosted stdio state, which this
 * freestanding port neither uses nor links. */
#define BB9288_GENERAL_TABLE_ADDRESS 0x02000200u

typedef struct bb9288_general_table {
    unsigned int ros33;
    unsigned int gui;
    unsigned int filesystem;
    unsigned int audio;
    unsigned int crtl;
    unsigned int dictionary;
    unsigned int reserved;
} bb9288_general_table_t;

T_GUI_RelocationTable *tpDL_GUITable;
T_FS_RelocationTable *tpDL_FSTable;
T_ROS33_RelocationTable *tpDL_ROS33Table;
T_Audio_RelocationTable *tpDL_AudioTable;
bb9288_crtl_relocation_table_t *tpDL_CRTLTable;

extern unsigned char __bss_start__[];
extern unsigned char __bss_end__[];
extern bb9288_word_t App_Main(void);

#ifdef BBVM_9288S_XGCC_BRIDGE
long bb9288_llvm_app_main(long argument);
#else
/* Apmk/OS enters at the first byte of the raw program image. */
long DL_AppMain(long argument)
    __attribute__((section(".startup"), used, noinline));
#endif

#ifdef BBVM_9288S_XGCC_BRIDGE
long bb9288_llvm_app_main(long argument) {
#else
long DL_AppMain(long argument) {
#endif
    const bb9288_general_table_t *services;
    unsigned char *cursor;

    (void)argument;
    cursor = __bss_start__;
    while (cursor < __bss_end__) *cursor++ = 0;

    services = (const bb9288_general_table_t *)BB9288_GENERAL_TABLE_ADDRESS;
    tpDL_ROS33Table = (T_ROS33_RelocationTable *)services->ros33;
    tpDL_GUITable = (T_GUI_RelocationTable *)services->gui;
    tpDL_FSTable = (T_FS_RelocationTable *)services->filesystem;
    tpDL_AudioTable = (T_Audio_RelocationTable *)services->audio;
    tpDL_CRTLTable = (bb9288_crtl_relocation_table_t *)services->crtl;
    return (long)App_Main();
}
