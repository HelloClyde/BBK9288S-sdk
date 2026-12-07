#ifndef RE_BBASIC_9288S_SDK_H
#define RE_BBASIC_9288S_SDK_H

/*
 * The vendor Dsys.h also includes its GCC 2.95 hosted C library headers.
 * None of the port needs those headers: every service used below is reached
 * through the download application's relocation tables.  Keeping this small
 * facade makes the same sources usable by the original compiler and by a
 * modern S1C33 LLVM build.
 */
#ifndef BBVM_9288S_HOST_CHECK

#ifndef DL_DOWN
#define DL_DOWN 1
#endif

#include "sysCOMM.h"
#include "ros33/itron.h"
#include "sysGUI.h"
#include "fsystem.h"
#include "RT_table/RT_GUI.h"
#include "RT_table/rt_fs16.h"
#include "RT_table/RT_OS.h"
#include "Audio.h"
#include "RT_table/RT_Audio.h"

typedef struct bb9288_crtl_relocation_table {
    T_VOID *(*CRTL_malloc)(unsigned int size);
    T_VOID (*CRTL_free)(T_VOID *memory);
    T_VOID *(*CRTL_calloc)(unsigned int count, unsigned int size);
    T_VOID *(*CRTL_realloc)(T_VOID *memory, unsigned int size);
    T_WORD (*CRTL_ansi_InitMalloc)(unsigned long, unsigned long);
    T_UWORD null_entry;
} bb9288_crtl_relocation_table_t;

extern T_GUI_RelocationTable *tpDL_GUITable;
extern T_FS_RelocationTable *tpDL_FSTable;
extern T_ROS33_RelocationTable *tpDL_ROS33Table;
extern T_Audio_RelocationTable *tpDL_AudioTable;
extern bb9288_crtl_relocation_table_t *tpDL_CRTLTable;

typedef T_WORD bb9288_word_t;
typedef T_UWORD bb9288_uword_t;
typedef T_BOOL bb9288_bool_t;
typedef T_GUI_HWND bb9288_hwnd_t;
typedef T_GUI_HDC bb9288_hdc_t;
typedef T_GUI_HHOOK bb9288_hhook_t;
typedef T_GUI_WPARAM bb9288_wparam_t;
typedef T_GUI_LPARAM bb9288_lparam_t;
typedef T_GUI_Msg bb9288_msg_t;
typedef T_GUI_MainWinCreate bb9288_main_window_t;
typedef MenuItemInfo bb9288_menu_item_t;
typedef MenuInfo bb9288_menu_t;
typedef T_GUI_FileDlgInf bb9288_file_dialog_t;
typedef T_GUI_FileDlgFPath bb9288_file_dialog_path_t;
typedef T_GUI_Bitmap bb9288_bitmap_t;
typedef FS_FILE bb9288_file_t;
typedef struct ffblk bb9288_find_t;
typedef SYSTIME bb9288_systime_t;

/* gui/guiIal.h publishes this input table layout.  It is retained here for
 * ABI research only.  Runtime touch uses calibrated MiniGUI window messages;
 * consuming this firmware-private table from an application races the system
 * touch task on some 9288S/600 builds. */
typedef struct bb9288_ial_input {
    bb9288_word_t (*UpdateMouse)(void);
    bb9288_word_t (*GetMouseX)(void);
    bb9288_word_t (*GetMouseY)(void);
    void (*SetMouseXY)(bb9288_word_t x, bb9288_word_t y);
    bb9288_word_t (*GetMouseButton)(void);
} bb9288_ial_input_t;

#define BB9288_IAL_INPUT_SLOT \
    (*(bb9288_ial_input_t * volatile *)0x0226814cu)
#define BB9288_IAL_MOUSE_LEFT 4

#define BB9288_TRUE TRUE
#define BB9288_FALSE FALSE
#define BB9288_HWND_DESKTOP HWND_DESKTOP
#define BB9288_HWND_INVALID ((bb9288_hwnd_t)HWND_INVALID)
#define BB9288_HHOOK_INVALID ((bb9288_hhook_t)HHOOK_INVALID)
#define BB9288_HOOK_STOP HOOK_STOP
#define BB9288_HOOK_GOON HOOK_GOON
/* The 9288S kernel's mouse dispatcher treats raw callback result 1 as
 * continue and 2 as consume, contrary to the names in guiWindow.h. */
#define BB9288_MOUSE_HOOK_CONTINUE 1
#define BB9288_MOUSE_HOOK_CONSUME 2
#define BB9288_WS_VISIBLE WS_VISIBLE
#define BB9288_WS_CAPTION WS_CAPTION
#define BB9288_WS_EX_NONE WS_EX_NONE
#define BB9288_WS_EX_TOPMOST WS_EX_TOPMOST
#define BB9288_SW_SHOWNORMAL SW_SHOWNORMAL
#define BB9288_SYS_PIXEL_LIGHTWHITE 15
#define BB9288_MSG_LBUTTONDOWN MSG_LBUTTONDOWN
#define BB9288_MSG_LBUTTONUP MSG_LBUTTONUP
#define BB9288_MSG_DT_LBUTTONDOWN MSG_DT_LBUTTONDOWN
#define BB9288_MSG_DT_LBUTTONUP MSG_DT_LBUTTONUP
#define BB9288_MSG_KEYDOWN MSG_KEYDOWN
#define BB9288_MSG_KEYUP MSG_KEYUP
#define BB9288_MSG_CHAR MSG_CHAR
#define BB9288_MSG_CLOSE MSG_CLOSE
#define BB9288_MSG_ERASEBKGND MSG_ERASEBKGND
#define BB9288_MSG_PAINT MSG_PAINT
#define BB9288_MSG_IDLE MSG_IDLE
#define BB9288_MSG_TIMER MSG_TIMER
#define BB9288_SCAN_ESCAPE SCANCODE_ESCAPE
#define BB9288_SCAN_ENTER SCANCODE_ENTER
#define BB9288_SCAN_BACKSPACE SCANCODE_BACKSPACE
#define BB9288_SCAN_DELETE SCANCODE_REMOVE
#define BB9288_SCAN_UP SCANCODE_CURSORUP
#define BB9288_SCAN_LEFT SCANCODE_CURSORLEFT
#define BB9288_SCAN_RIGHT SCANCODE_CURSORRIGHT
#define BB9288_SCAN_DOWN SCANCODE_CURSORDOWN
#define BB9288_SCAN_KEYPAD_ENTER SCANCODE_KEYPADENTER
#define BB9288_SCAN_BLOCK_UP SCANCODE_CURSORBLOCKUP
#define BB9288_SCAN_BLOCK_LEFT SCANCODE_CURSORBLOCKLEFT
#define BB9288_SCAN_BLOCK_RIGHT SCANCODE_CURSORBLOCKRIGHT
#define BB9288_SCAN_BLOCK_DOWN SCANCODE_CURSORBLOCKDOWN
#define BB9288_BM_TRANSPARENT BM_TRANSPARENT
#define BB9288_GDCAP_BPP GDCAP_BPP
#define BB9288_SEEK_SET SEEK_SET
#define BB9288_SEEK_CUR SEEK_CUR
#define BB9288_SEEK_END SEEK_END
#define BB9288_DA_HIDDEN DA_HIDDEN
#define BB9288_DA_SYSTEM DA_SYSTEM
#define BB9288_DA_DIR DA_DIR
#define BB9288_MB_OK MB_OK
#define BB9288_ID_OK IDOK
#define BB9288_FILE_ATTR_ALL 0xffu

#ifdef BBVM_9288S_XGCC_BRIDGE

/* The firmware tables contain xgcc functions, while piece LLVM emits the
 * gcc33 calling convention.  Keep every firmware call behind one of these
 * fixed-width assembly gates.  All public SDK values used here are 32-bit. */
extern bb9288_uword_t bb9288_xcall0(bb9288_uword_t target);
extern bb9288_uword_t bb9288_xcall1(bb9288_uword_t target,
                                    bb9288_uword_t a0);
extern bb9288_uword_t bb9288_xcall2(bb9288_uword_t target,
                                    bb9288_uword_t a0, bb9288_uword_t a1);
extern bb9288_uword_t bb9288_xcall3(bb9288_uword_t target,
                                    bb9288_uword_t a0, bb9288_uword_t a1,
                                    bb9288_uword_t a2);
extern bb9288_uword_t bb9288_xcall4(bb9288_uword_t target,
                                    bb9288_uword_t a0, bb9288_uword_t a1,
                                    bb9288_uword_t a2, bb9288_uword_t a3);
extern bb9288_uword_t bb9288_xcall5(bb9288_uword_t target,
                                    bb9288_uword_t a0, bb9288_uword_t a1,
                                    bb9288_uword_t a2, bb9288_uword_t a3,
                                    bb9288_uword_t a4);
extern bb9288_uword_t bb9288_xcall6(bb9288_uword_t target,
                                    bb9288_uword_t a0, bb9288_uword_t a1,
                                    bb9288_uword_t a2, bb9288_uword_t a3,
                                    bb9288_uword_t a4, bb9288_uword_t a5);

#define BB9288_XTARGET(function) ((bb9288_uword_t)(function))
#define BB9288_XARG(value) ((bb9288_uword_t)(value))
#define BB9288_XCALL0(function) \
    bb9288_xcall0(BB9288_XTARGET(function))
#define BB9288_XCALL1(function, a0) \
    bb9288_xcall1(BB9288_XTARGET(function), BB9288_XARG(a0))
#define BB9288_XCALL2(function, a0, a1) \
    bb9288_xcall2(BB9288_XTARGET(function), BB9288_XARG(a0), BB9288_XARG(a1))
#define BB9288_XCALL3(function, a0, a1, a2) \
    bb9288_xcall3(BB9288_XTARGET(function), BB9288_XARG(a0), \
                  BB9288_XARG(a1), BB9288_XARG(a2))
#define BB9288_XCALL4(function, a0, a1, a2, a3) \
    bb9288_xcall4(BB9288_XTARGET(function), BB9288_XARG(a0), \
                  BB9288_XARG(a1), BB9288_XARG(a2), BB9288_XARG(a3))
#define BB9288_XCALL5(function, a0, a1, a2, a3, a4) \
    bb9288_xcall5(BB9288_XTARGET(function), BB9288_XARG(a0), \
                  BB9288_XARG(a1), BB9288_XARG(a2), BB9288_XARG(a3), \
                  BB9288_XARG(a4))
#define BB9288_XCALL6(function, a0, a1, a2, a3, a4, a5) \
    bb9288_xcall6(BB9288_XTARGET(function), BB9288_XARG(a0), \
                  BB9288_XARG(a1), BB9288_XARG(a2), BB9288_XARG(a3), \
                  BB9288_XARG(a4), BB9288_XARG(a5))

#define bb9288_malloc(size) \
    ((T_VOID *)BB9288_XCALL1(tpDL_CRTLTable->CRTL_malloc, size))
#define bb9288_free(memory) \
    ((void)BB9288_XCALL1(tpDL_CRTLTable->CRTL_free, memory))
#define bb9288_fs_fopen(path, mode) \
    ((bb9288_file_t *)BB9288_XCALL2(tpDL_FSTable->fopen, path, mode))
#define bb9288_fs_fclose(file) BB9288_XCALL1(tpDL_FSTable->fclose, file)
#define bb9288_fs_fread(ptr, size, count, file) \
    BB9288_XCALL4(tpDL_FSTable->fread, ptr, size, count, file)
#define bb9288_fs_fwrite(ptr, size, count, file) \
    BB9288_XCALL4(tpDL_FSTable->fwrite, ptr, size, count, file)
#define bb9288_fs_fseek(file, offset, origin) \
    ((long)BB9288_XCALL3(tpDL_FSTable->fseek, file, offset, origin))
#define bb9288_fs_ftell(file) ((long)BB9288_XCALL1(tpDL_FSTable->ftell, file))
#define bb9288_fs_feof(file) BB9288_XCALL1(tpDL_FSTable->feof, file)
#define bb9288_fs_chdir(path) BB9288_XCALL1(tpDL_FSTable->chdir, path)
#define bb9288_fs_findfirst(pattern, attr, find) \
    BB9288_XCALL3(tpDL_FSTable->findfirst, pattern, attr, find)
#define bb9288_fs_findnext(find) BB9288_XCALL1(tpDL_FSTable->findnext, find)
#define bb9288_fs_findclose(find) BB9288_XCALL1(tpDL_FSTable->findclose, find)
#define bb9288_fs_update(file) BB9288_XCALL1(tpDL_FSTable->update, file)

#define bb9288_gui_get_message(msg, hwnd) \
    BB9288_XCALL2(tpDL_GUITable->GetMessage, msg, hwnd)
#define bb9288_gui_have_message(hwnd) \
    BB9288_XCALL1(tpDL_GUITable->HavePendingMessage, hwnd)
#define bb9288_gui_translate(msg) \
    BB9288_XCALL1(tpDL_GUITable->TranslateMessage, msg)
#define bb9288_gui_dispatch(msg) \
    BB9288_XCALL1(tpDL_GUITable->DispatchMessage, msg)
#define bb9288_gui_throw_messages(hwnd) \
    BB9288_XCALL1(tpDL_GUITable->ThrowAwayMessages, hwnd)
#define bb9288_gui_register_mouse_hook(hwnd, hook) \
    ((bb9288_hhook_t)BB9288_XCALL2( \
        tpDL_GUITable->RegisterMouseMsgHook, hwnd, hook))
#define bb9288_gui_unregister_hook(hook) \
    BB9288_XCALL1(tpDL_GUITable->UnregisterHook, hook)
#define bb9288_gui_set_timer(hwnd, id, speed) \
    BB9288_XCALL3(tpDL_GUITable->SetTimer, hwnd, id, speed)
#define bb9288_gui_kill_timer(hwnd, id) \
    BB9288_XCALL2(tpDL_GUITable->KillTimer, hwnd, id)
#define bb9288_gui_create_main(create) \
    ((bb9288_hwnd_t)BB9288_XCALL1(tpDL_GUITable->CreateMainWindow, create))
#define bb9288_gui_set_focus(hwnd) \
    ((bb9288_hwnd_t)BB9288_XCALL1(tpDL_GUITable->SetFocus, hwnd))
#define bb9288_gui_set_active(hwnd) \
    ((bb9288_hwnd_t)BB9288_XCALL1(tpDL_GUITable->SetActiveWindow, hwnd))
#define bb9288_gui_exclude_style(hwnd, style) \
    BB9288_XCALL2(tpDL_GUITable->ExcludeWindowStyle, hwnd, style)
#define bb9288_gui_move_window(hwnd, x, y, width, height, paint) \
    BB9288_XCALL6(tpDL_GUITable->MoveWindow, hwnd, x, y, width, height, paint)
#define bb9288_gui_show_window(hwnd, command) \
    BB9288_XCALL2(tpDL_GUITable->ShowWindow, hwnd, command)
#define bb9288_gui_destroy_main(hwnd) \
    BB9288_XCALL1(tpDL_GUITable->DestroyMainWindow, hwnd)
#define bb9288_gui_main_cleanup(hwnd) \
    ((void)BB9288_XCALL1(tpDL_GUITable->MainWindowCleanup, hwnd))
#define bb9288_gui_default_proc(hwnd, msg, wp, lp) \
    BB9288_XCALL4(tpDL_GUITable->DefaultMainWinProc, hwnd, msg, wp, lp)
#define bb9288_gui_begin_paint(hwnd) \
    ((bb9288_hdc_t)BB9288_XCALL1(tpDL_GUITable->BeginPaint, hwnd))
#define bb9288_gui_end_paint(hwnd, hdc) \
    ((void)BB9288_XCALL2(tpDL_GUITable->EndPaint, hwnd, hdc))
#define bb9288_gui_get_client_dc(hwnd) \
    ((bb9288_hdc_t)BB9288_XCALL1(tpDL_GUITable->GetClientDC, hwnd))
#define bb9288_gui_release_dc(hdc) \
    ((void)BB9288_XCALL1(tpDL_GUITable->ReleaseDC, hdc))
#define bb9288_gui_invalidate(hwnd, rect, erase) \
    BB9288_XCALL3(tpDL_GUITable->InvalidateRect, hwnd, rect, erase)
#define bb9288_gui_blt_frame(hdc, frame) \
    ((void)BB9288_XCALL2(tpDL_GUITable->SysBltFrame, hdc, frame))
#define bb9288_gui_get_dc_capability(hdc, capability) \
    BB9288_XCALL2(tpDL_GUITable->GetGDCapability, hdc, capability)
#define bb9288_gui_fill_bitmap(hdc, x, y, width, height, bitmap) \
    ((void)BB9288_XCALL6(tpDL_GUITable->FillBoxWithBitmap, hdc, x, y, \
                         width, height, bitmap))
#define bb9288_gui_load_bitmap_memory(hdc, bitmap, data) \
    BB9288_XCALL3(tpDL_GUITable->LoadBitmapFromBmpMemory, hdc, bitmap, data)
#define bb9288_gui_unload_bitmap(bitmap) \
    ((void)BB9288_XCALL1(tpDL_GUITable->UnloadBitmap, bitmap))
#define bb9288_gui_print_string(hdc, x, y, text, frame) \
    ((void)BB9288_XCALL5(tpDL_GUITable->SysPrintString, hdc, x, y, text, frame))
#define bb9288_gui_set_font(hdc, id) \
    ((T_VOID *)BB9288_XCALL2(tpDL_GUITable->SetHdcFont, hdc, id))
#define bb9288_gui_rgb(hdc, r, g, b) \
    BB9288_XCALL4(tpDL_GUITable->RGB2Pixel, hdc, r, g, b)
#define bb9288_gui_get_sys_pixel(id) \
    BB9288_XCALL1(tpDL_GUITable->GetSysPixelIndex, id)
#define bb9288_gui_set_text_color(hdc, color) \
    BB9288_XCALL2(tpDL_GUITable->SetTextColor, hdc, color)
#define bb9288_gui_set_bk_mode(hdc, mode) \
    BB9288_XCALL2(tpDL_GUITable->SetBkMode, hdc, mode)
#define bb9288_gui_tick() BB9288_XCALL0(tpDL_GUITable->GetTickCount)
#define bb9288_gui_show_shell(status, desktop) \
    ((void)BB9288_XCALL2(tpDL_GUITable->ShowStatusBarAndDesktop, status, desktop))
#define bb9288_gui_enable_standby(enabled) \
    ((void)BB9288_XCALL1(tpDL_GUITable->EnableStandBy, enabled))
#define bb9288_gui_message_box(hwnd, text, title, style) \
    BB9288_XCALL4(tpDL_GUITable->MessageBox, hwnd, text, title, style)
#define bb9288_gui_menu(menu) BB9288_XCALL1(tpDL_GUITable->Menu, menu)
#define bb9288_gui_enable_keyboard() \
    ((void)BB9288_XCALL0(tpDL_GUITable->EnableKeyBoard))
#define bb9288_gui_file_dialog_init() \
    ((void)BB9288_XCALL0(tpDL_GUITable->FileDlgInit))
#define bb9288_gui_file_dialog(hwnd, info) \
    BB9288_XCALL2(tpDL_GUITable->FileDialog, hwnd, info)
#define bb9288_gui_file_dialog_path_head() \
    ((bb9288_file_dialog_path_t *)BB9288_XCALL0( \
        tpDL_GUITable->FDlg_GetFPathHead))
#define bb9288_gui_file_dialog_get_path(path, head) \
    BB9288_XCALL2(tpDL_GUITable->FDlg_GetPathName, path, head)
#define bb9288_gui_file_dialog_free(head) \
    ((void)BB9288_XCALL1(tpDL_GUITable->FDlg_MemFree, head))
#define bb9288_get_system_time(time) \
    BB9288_XCALL1(tpDL_ROS33Table->ros33_get_tim, time)
#define bb9288_task_delay(ticks) \
    BB9288_XCALL1(tpDL_ROS33Table->ros33_dly_tsk, ticks)
#define bb9288_task_yield() \
    BB9288_XCALL1(tpDL_ROS33Table->ros33_rot_rdq, 0)
#define bb9288_ial_update_mouse() \
    BB9288_XCALL0(BB9288_IAL_INPUT_SLOT->UpdateMouse)
#define bb9288_ial_get_mouse_x() \
    BB9288_XCALL0(BB9288_IAL_INPUT_SLOT->GetMouseX)
#define bb9288_ial_get_mouse_y() \
    BB9288_XCALL0(BB9288_IAL_INPUT_SLOT->GetMouseY)
#define bb9288_ial_get_mouse_button() \
    BB9288_XCALL0(BB9288_IAL_INPUT_SLOT->GetMouseButton)
#else

#define bb9288_malloc(size) ((*tpDL_CRTLTable->CRTL_malloc)(size))
#define bb9288_free(memory) ((*tpDL_CRTLTable->CRTL_free)(memory))
#define bb9288_fs_fopen(path, mode) ((*tpDL_FSTable->fopen)((path), (mode)))
#define bb9288_fs_fclose(file) ((*tpDL_FSTable->fclose)(file))
#define bb9288_fs_fread(ptr, size, count, file) \
    ((*tpDL_FSTable->fread)((ptr), (size), (count), (file)))
#define bb9288_fs_fwrite(ptr, size, count, file) \
    ((*tpDL_FSTable->fwrite)((ptr), (size), (count), (file)))
#define bb9288_fs_fseek(file, offset, origin) \
    ((*tpDL_FSTable->fseek)((file), (offset), (origin)))
#define bb9288_fs_ftell(file) ((*tpDL_FSTable->ftell)(file))
#define bb9288_fs_feof(file) ((*tpDL_FSTable->feof)(file))
#define bb9288_fs_chdir(path) ((*tpDL_FSTable->chdir)(path))
#define bb9288_fs_findfirst(pattern, attr, find) \
    ((*tpDL_FSTable->findfirst)((pattern), (attr), (find)))
#define bb9288_fs_findnext(find) ((*tpDL_FSTable->findnext)(find))
#define bb9288_fs_findclose(find) ((*tpDL_FSTable->findclose)(find))
#define bb9288_fs_update(file) ((*tpDL_FSTable->update)(file))

#define bb9288_gui_get_message(msg, hwnd) \
    ((*tpDL_GUITable->GetMessage)((msg), (hwnd)))
#define bb9288_gui_have_message(hwnd) \
    ((*tpDL_GUITable->HavePendingMessage)(hwnd))
#define bb9288_gui_translate(msg) ((*tpDL_GUITable->TranslateMessage)(msg))
#define bb9288_gui_dispatch(msg) ((*tpDL_GUITable->DispatchMessage)(msg))
#define bb9288_gui_throw_messages(hwnd) \
    ((*tpDL_GUITable->ThrowAwayMessages)(hwnd))
#define bb9288_gui_register_mouse_hook(hwnd, hook) \
    ((*tpDL_GUITable->RegisterMouseMsgHook)((hwnd), (hook)))
#define bb9288_gui_unregister_hook(hook) \
    ((*tpDL_GUITable->UnregisterHook)(hook))
#define bb9288_gui_set_timer(hwnd, id, speed) \
    ((*tpDL_GUITable->SetTimer)((hwnd), (id), (speed)))
#define bb9288_gui_kill_timer(hwnd, id) \
    ((*tpDL_GUITable->KillTimer)((hwnd), (id)))
#define bb9288_gui_create_main(create) \
    ((*tpDL_GUITable->CreateMainWindow)(create))
#define bb9288_gui_set_focus(hwnd) ((*tpDL_GUITable->SetFocus)(hwnd))
#define bb9288_gui_set_active(hwnd) ((*tpDL_GUITable->SetActiveWindow)(hwnd))
#define bb9288_gui_exclude_style(hwnd, style) \
    ((*tpDL_GUITable->ExcludeWindowStyle)((hwnd), (style)))
#define bb9288_gui_move_window(hwnd, x, y, width, height, paint) \
    ((*tpDL_GUITable->MoveWindow)((hwnd), (x), (y), (width), (height), (paint)))
#define bb9288_gui_show_window(hwnd, command) \
    ((*tpDL_GUITable->ShowWindow)((hwnd), (command)))
#define bb9288_gui_destroy_main(hwnd) \
    ((*tpDL_GUITable->DestroyMainWindow)(hwnd))
#define bb9288_gui_main_cleanup(hwnd) \
    ((*tpDL_GUITable->MainWindowCleanup)(hwnd))
#define bb9288_gui_default_proc(hwnd, msg, wp, lp) \
    ((*tpDL_GUITable->DefaultMainWinProc)((hwnd), (msg), (wp), (lp)))
#define bb9288_gui_begin_paint(hwnd) ((*tpDL_GUITable->BeginPaint)(hwnd))
#define bb9288_gui_end_paint(hwnd, hdc) \
    ((*tpDL_GUITable->EndPaint)((hwnd), (hdc)))
#define bb9288_gui_get_client_dc(hwnd) ((*tpDL_GUITable->GetClientDC)(hwnd))
#define bb9288_gui_release_dc(hdc) ((*tpDL_GUITable->ReleaseDC)(hdc))
#define bb9288_gui_invalidate(hwnd, rect, erase) \
    ((*tpDL_GUITable->InvalidateRect)((hwnd), (rect), (erase)))
#define bb9288_gui_blt_frame(hdc, frame) \
    ((*tpDL_GUITable->SysBltFrame)((hdc), (frame)))
#define bb9288_gui_get_dc_capability(hdc, capability) \
    ((*tpDL_GUITable->GetGDCapability)((hdc), (capability)))
#define bb9288_gui_fill_bitmap(hdc, x, y, width, height, bitmap) \
    ((*tpDL_GUITable->FillBoxWithBitmap)((hdc), (x), (y), (width), \
                                         (height), (bitmap)))
#define bb9288_gui_load_bitmap_memory(hdc, bitmap, data) \
    ((*tpDL_GUITable->LoadBitmapFromBmpMemory)((hdc), (bitmap), (data)))
#define bb9288_gui_unload_bitmap(bitmap) \
    ((*tpDL_GUITable->UnloadBitmap)(bitmap))
#define bb9288_gui_print_string(hdc, x, y, text, frame) \
    ((*tpDL_GUITable->SysPrintString)((hdc), (x), (y), (text), (frame)))
#define bb9288_gui_set_font(hdc, id) \
    ((*tpDL_GUITable->SetHdcFont)((hdc), (id)))
#define bb9288_gui_rgb(hdc, r, g, b) \
    ((*tpDL_GUITable->RGB2Pixel)((hdc), (r), (g), (b)))
#define bb9288_gui_get_sys_pixel(id) \
    ((*tpDL_GUITable->GetSysPixelIndex)(id))
#define bb9288_gui_set_text_color(hdc, color) \
    ((*tpDL_GUITable->SetTextColor)((hdc), (color)))
#define bb9288_gui_set_bk_mode(hdc, mode) \
    ((*tpDL_GUITable->SetBkMode)((hdc), (mode)))
#define bb9288_gui_tick() ((*tpDL_GUITable->GetTickCount)())
#define bb9288_gui_show_shell(status, desktop) \
    ((*tpDL_GUITable->ShowStatusBarAndDesktop)((status), (desktop)))
#define bb9288_gui_enable_standby(enabled) \
    ((*tpDL_GUITable->EnableStandBy)(enabled))
#define bb9288_gui_message_box(hwnd, text, title, style) \
    ((*tpDL_GUITable->MessageBox)((hwnd), (text), (title), (style)))
#define bb9288_gui_menu(menu) ((*tpDL_GUITable->Menu)(menu))
#define bb9288_gui_enable_keyboard() \
    ((*tpDL_GUITable->EnableKeyBoard)())
#define bb9288_gui_file_dialog_init() \
    ((*tpDL_GUITable->FileDlgInit)())
#define bb9288_gui_file_dialog(hwnd, info) \
    ((*tpDL_GUITable->FileDialog)((hwnd), (info)))
#define bb9288_gui_file_dialog_path_head() \
    ((*tpDL_GUITable->FDlg_GetFPathHead)())
#define bb9288_gui_file_dialog_get_path(path, head) \
    ((*tpDL_GUITable->FDlg_GetPathName)((path), (head)))
#define bb9288_gui_file_dialog_free(head) \
    ((*tpDL_GUITable->FDlg_MemFree)(head))
#define bb9288_get_system_time(time) \
    ((*tpDL_ROS33Table->ros33_get_tim)(time))
#define bb9288_task_delay(ticks) \
    ((*tpDL_ROS33Table->ros33_dly_tsk)(ticks))
#define bb9288_task_yield() \
    ((*tpDL_ROS33Table->ros33_rot_rdq)(0))
#define bb9288_ial_update_mouse() \
    ((*BB9288_IAL_INPUT_SLOT->UpdateMouse)())
#define bb9288_ial_get_mouse_x() \
    ((*BB9288_IAL_INPUT_SLOT->GetMouseX)())
#define bb9288_ial_get_mouse_y() \
    ((*BB9288_IAL_INPUT_SLOT->GetMouseY)())
#define bb9288_ial_get_mouse_button() \
    ((*BB9288_IAL_INPUT_SLOT->GetMouseButton)())
#endif /* BBVM_9288S_XGCC_BRIDGE */

#else /* BBVM_9288S_HOST_CHECK */

/* Declarations used only for -fsyntax-only checks on a non-S1C33 host. */
typedef int bb9288_word_t;
typedef unsigned int bb9288_uword_t;
typedef unsigned int bb9288_bool_t;
typedef int bb9288_hwnd_t;
typedef int bb9288_hdc_t;
typedef int bb9288_hhook_t;
typedef unsigned int bb9288_wparam_t;
typedef unsigned int bb9288_lparam_t;

typedef struct bb9288_point {
    int x;
    int y;
} bb9288_point_t;

typedef struct bb9288_msg {
    bb9288_hwnd_t hWnd;
    int message;
    bb9288_wparam_t wParam;
    bb9288_lparam_t lParam;
    unsigned int time;
    bb9288_point_t pt;
} bb9288_msg_t;

typedef struct bb9288_main_window {
    unsigned int dwStyle;
    unsigned int dwExStyle;
    const signed char *spCaption;
    int hMenu;
    int hIcon;
    bb9288_hwnd_t hHosting;
    bb9288_word_t (*MainWindowProc)(bb9288_hwnd_t, bb9288_word_t,
                                    bb9288_wparam_t, bb9288_lparam_t);
    int lx;
    int ty;
    int rx;
    int by;
    int iBkColor;
    unsigned int dwAddData;
} bb9288_main_window_t;

typedef struct bb9288_rect {
    int left;
    int top;
    int right;
    int bottom;
} bb9288_rect_t;

typedef struct bb9288_menu_item {
    char item_str[20];
    int icon_picdata;
} bb9288_menu_item_t;

typedef struct bb9288_menu {
    long item_num;
    bb9288_menu_item_t *pfirstmenuitem;
    char menucaption[20];
    bb9288_rect_t rc;
    int icon;
    unsigned int style;
    unsigned int defitem;
} bb9288_menu_t;

typedef struct bb9288_file_dialog_path {
    unsigned short len;
    char *FPath;
    struct bb9288_file_dialog_path *next;
} bb9288_file_dialog_path_t;

typedef struct bb9288_file_dialog {
    unsigned int num;
    unsigned int bOpenFileDlg;
    int dwFlags;
    unsigned char attrib;
    char *defualtDir;
    const char *filter;
    const char *ext;
    const char *fileName;
} bb9288_file_dialog_t;

typedef struct bb9288_bitmap {
    int wType;
    int wWidth;
    int wHeight;
    int wWidthBytes;
    unsigned char ubPlanes;
    unsigned char ubBitsPixel;
    void *vpBits;
    unsigned int uwTransparent;
} bb9288_bitmap_t;

typedef struct bb9288_file bb9288_file_t;
typedef struct bb9288_find {
    long ff_reserved;
    long ff_fsize;
    unsigned long ff_attrib;
    unsigned short ff_ftime;
    unsigned short ff_fdate;
    short ff_drive;
    unsigned char ff_name[520];
    int ff_StartLump;
} bb9288_find_t;

typedef struct bb9288_systime {
    short utime;
    unsigned int ltime;
} bb9288_systime_t;

#define BB9288_TRUE 1u
#define BB9288_FALSE 0u
#define BB9288_HWND_DESKTOP 0
#define BB9288_HWND_INVALID ((bb9288_hwnd_t)-1)
#define BB9288_HHOOK_INVALID ((bb9288_hhook_t)-1)
#define BB9288_HOOK_STOP 1
#define BB9288_HOOK_GOON 2
#define BB9288_MOUSE_HOOK_CONTINUE 1
#define BB9288_MOUSE_HOOK_CONSUME 2
#define BB9288_WS_VISIBLE 0x08000000u
#define BB9288_WS_CAPTION 0x20000000u
#define BB9288_WS_EX_NONE 0u
#define BB9288_WS_EX_TOPMOST 0x00000008u
#define BB9288_SW_SHOWNORMAL 0x0100u
#define BB9288_SYS_PIXEL_LIGHTWHITE 15
#define BB9288_MSG_LBUTTONDOWN 0x0001
#define BB9288_MSG_LBUTTONUP 0x0002
#define BB9288_MSG_DT_LBUTTONDOWN 0x00e2
#define BB9288_MSG_DT_LBUTTONUP 0x00e3
#define BB9288_MSG_KEYDOWN 0x0010
#define BB9288_MSG_CHAR 0x0011
#define BB9288_MSG_KEYUP 0x0012
#define BB9288_MSG_CLOSE 0x0066
#define BB9288_MSG_ERASEBKGND 0x00b0
#define BB9288_MSG_PAINT 0x00b1
#define BB9288_MSG_IDLE 0x0142
#define BB9288_MSG_TIMER 0x0144
#define BB9288_SCAN_ESCAPE 1
#define BB9288_SCAN_BACKSPACE 14
#define BB9288_SCAN_ENTER 28
#define BB9288_SCAN_UP 72
#define BB9288_SCAN_LEFT 75
#define BB9288_SCAN_RIGHT 77
#define BB9288_SCAN_DOWN 80
#define BB9288_SCAN_KEYPAD_ENTER 96
#define BB9288_SCAN_BLOCK_UP 103
#define BB9288_SCAN_BLOCK_LEFT 105
#define BB9288_SCAN_BLOCK_RIGHT 106
#define BB9288_SCAN_BLOCK_DOWN 108
#define BB9288_SCAN_DELETE 111
#define BB9288_BM_TRANSPARENT 1
#define BB9288_GDCAP_BPP 6
#define BB9288_SEEK_SET 0
#define BB9288_SEEK_CUR 1
#define BB9288_SEEK_END 2
#define BB9288_DA_HIDDEN 0x02
#define BB9288_DA_SYSTEM 0x04
#define BB9288_DA_DIR 0x10
#define BB9288_MB_OK 0u
#define BB9288_ID_OK 1
#define BB9288_FILE_ATTR_ALL 0xffu
#define BB9288_IAL_MOUSE_LEFT 4

#define bb9288_ial_update_mouse() 0
#define bb9288_ial_get_mouse_x() 0
#define bb9288_ial_get_mouse_y() 0
#define bb9288_ial_get_mouse_button() 0
#define bb9288_gui_enable_keyboard() ((void)0)
#define bb9288_gui_scan_game_keys(keys) 0

void *bb9288_malloc(unsigned int size);
void bb9288_free(void *memory);
bb9288_file_t *bb9288_fs_fopen(const char *path, const char *mode);
int bb9288_fs_fclose(bb9288_file_t *file);
unsigned int bb9288_fs_fread(void *ptr, unsigned int size,
                             unsigned int count, bb9288_file_t *file);
unsigned int bb9288_fs_fwrite(const void *ptr, unsigned int size,
                              unsigned int count, bb9288_file_t *file);
long bb9288_fs_fseek(bb9288_file_t *file, long offset, int origin);
long bb9288_fs_ftell(bb9288_file_t *file);
int bb9288_fs_feof(bb9288_file_t *file);
int bb9288_fs_chdir(const char *path);
int bb9288_fs_findfirst(const char *pattern, unsigned int attributes,
                        bb9288_find_t *find);
int bb9288_fs_findnext(bb9288_find_t *find);
int bb9288_fs_findclose(bb9288_find_t *find);
int bb9288_fs_update(bb9288_file_t *file);
int bb9288_gui_get_message(bb9288_msg_t *msg, bb9288_hwnd_t hwnd);
int bb9288_gui_have_message(bb9288_hwnd_t hwnd);
int bb9288_gui_translate(bb9288_msg_t *msg);
int bb9288_gui_dispatch(bb9288_msg_t *msg);
int bb9288_gui_throw_messages(bb9288_hwnd_t hwnd);
bb9288_hhook_t bb9288_gui_register_mouse_hook(
    bb9288_hwnd_t hwnd,
    bb9288_word_t (*hook)(bb9288_hwnd_t, bb9288_word_t,
                          bb9288_wparam_t, bb9288_lparam_t));
int bb9288_gui_unregister_hook(bb9288_hhook_t hook);
int bb9288_gui_set_timer(bb9288_hwnd_t hwnd, int id, int speed);
int bb9288_gui_kill_timer(bb9288_hwnd_t hwnd, int id);
bb9288_hwnd_t bb9288_gui_create_main(bb9288_main_window_t *create);
bb9288_hwnd_t bb9288_gui_set_focus(bb9288_hwnd_t hwnd);
bb9288_hwnd_t bb9288_gui_set_active(bb9288_hwnd_t hwnd);
int bb9288_gui_exclude_style(bb9288_hwnd_t hwnd, unsigned int style);
int bb9288_gui_move_window(bb9288_hwnd_t hwnd, int x, int y,
                           int width, int height, int paint);
int bb9288_gui_show_window(bb9288_hwnd_t hwnd, unsigned int command);
int bb9288_gui_destroy_main(bb9288_hwnd_t hwnd);
void bb9288_gui_main_cleanup(bb9288_hwnd_t hwnd);
bb9288_word_t bb9288_gui_default_proc(bb9288_hwnd_t hwnd,
                                      bb9288_word_t message,
                                      bb9288_wparam_t wparam,
                                      bb9288_lparam_t lparam);
bb9288_hdc_t bb9288_gui_begin_paint(bb9288_hwnd_t hwnd);
void bb9288_gui_end_paint(bb9288_hwnd_t hwnd, bb9288_hdc_t hdc);
bb9288_hdc_t bb9288_gui_get_client_dc(bb9288_hwnd_t hwnd);
void bb9288_gui_release_dc(bb9288_hdc_t hdc);
int bb9288_gui_invalidate(bb9288_hwnd_t hwnd, const void *rect,
                          unsigned int erase);
void bb9288_gui_blt_frame(bb9288_hdc_t hdc, unsigned char *frame);
int bb9288_gui_get_dc_capability(bb9288_hdc_t hdc, int capability);
void bb9288_gui_fill_bitmap(bb9288_hdc_t hdc, int x, int y,
                            int width, int height,
                            bb9288_bitmap_t *bitmap);
int bb9288_gui_load_bitmap_memory(bb9288_hdc_t hdc,
                                  bb9288_bitmap_t *bitmap,
                                  const unsigned char *data);
void bb9288_gui_unload_bitmap(bb9288_bitmap_t *bitmap);
void bb9288_gui_print_string(bb9288_hdc_t hdc, int x, int y,
                             unsigned char *text, unsigned char *frame);
void *bb9288_gui_set_font(bb9288_hdc_t hdc, unsigned char id);
unsigned int bb9288_gui_rgb(bb9288_hdc_t hdc, int red, int green, int blue);
unsigned int bb9288_gui_get_sys_pixel(int id);
unsigned int bb9288_gui_set_text_color(bb9288_hdc_t hdc,
                                       unsigned int color);
int bb9288_gui_set_bk_mode(bb9288_hdc_t hdc, int mode);
unsigned int bb9288_gui_tick(void);
int bb9288_get_system_time(bb9288_systime_t *time);
int bb9288_task_delay(unsigned int ticks);
int bb9288_task_yield(void);
void bb9288_gui_show_shell(unsigned int status, unsigned int desktop);
void bb9288_gui_enable_standby(unsigned char enabled);
int bb9288_gui_message_box(bb9288_hwnd_t hwnd, const signed char *text,
                           const signed char *title, unsigned int style);
int bb9288_gui_menu(bb9288_menu_t *menu);
void bb9288_gui_file_dialog_init(void);
int bb9288_gui_file_dialog(bb9288_hwnd_t hwnd,
                           bb9288_file_dialog_t *info);
bb9288_file_dialog_path_t *bb9288_gui_file_dialog_path_head(void);
int bb9288_gui_file_dialog_get_path(char *path,
                                    bb9288_file_dialog_path_t *head);
void bb9288_gui_file_dialog_free(bb9288_file_dialog_path_t *head);

#endif /* BBVM_9288S_HOST_CHECK */

#endif /* RE_BBASIC_9288S_SDK_H */
