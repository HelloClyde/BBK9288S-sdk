/* $id:guiWindow.h  V1.0 2001/10/10 */

/******************************************************************************
 *  This source code has been made available to you by SEIKO EPSON  on
 *  AS-IS.Anyone receiving this source is licensed under
 *  SEIKO EPSON copyrights to use it in any way he or she deems fit,including
 *  copying it,modifying it,compiling it,and redistributing it either with
 *  or without modifictions.
 *
 *
 *  Any person who transfers this source code or any derivative work must
 *  include the SEIKO EPSON copyright notice, this paragraph,and the preceding
 *  two paragraphs in the transferred software.
 *
 *
 *       COPYRIGHT SEIKO EPSON CORPORATION 2001
 *     LICENSED MATERIAL - PROGRAM PROPERTY OF EPSON
 *****************************************************************************/

/******************************************************************************
 *
 *  FILE: guiWindow.h
 *
 *  MODULE: System predefined data types
 *
 *  PURPOSE: Define some system level data types and some key macros
 *
 *  AUTHOR(S):Chen Hong
 *
 *  GROUP:GUI_GROUP
 *
 *  DATE CREATED:2001/10/16
 *
 *  REFERENCE DOCUMENT ID:
 *
 *  MODIFICATIONS:
 *  Date          user Name       Description
 *  2001/10/16    Chen Hong       Create this file
 *********************************************************************************/


#ifndef _GUIWINDOW_H
#define _GUIWINDOW_H

#ifdef __cplusplus
extern "C" {
#endif  /* __cplusplus */

typedef T_WORD (* T_GUI_WndProc)(T_GUI_HWND, T_WORD, T_GUI_WPARAM, T_GUI_LPARAM);
typedef T_WORD (* T_GUI_KeyMsgHook)(T_GUI_HWND, T_WORD, T_GUI_WPARAM, T_GUI_LPARAM);
typedef T_WORD (* T_GUI_MouseMsgHook)(T_GUI_HWND, T_WORD, T_GUI_WPARAM, T_GUI_LPARAM);

/******************************** Message support ****************************/
/* definitions of common messages. */
#define MSG_SYNCMSG         0x0000
#define MSG_NULLMSG         0x0000

    /* Group 1 from 0x0001 to 0x000F, the mouse messages. */
#define MSG_FIRSTMOUSEMSG   0x0001

#define MSG_LBUTTONDOWN     0x0001
#define MSG_LBUTTONUP       0x0002
#define MSG_LBUTTONDBLCLK   0x0003
#define MSG_MOUSEMOVE       0x0004
#define MSG_RBUTTONDOWN     0x0005
#define MSG_RBUTTONUP       0x0006
#define MSG_RBUTTONDBLCLK   0x0007
#define MSG_NCMOUSEOFF      0x0007
#define MSG_NCLBUTTONDOWN   0x0008
#define MSG_NCLBUTTONUP     0x0009
#define MSG_NCLBUTTONDBLCLK 0x000A
#define MSG_NCMOUSEMOVE     0x000B
#define MSG_NCRBUTTONDOWN   0x000C
#define MSG_NCRBUTTONUP     0x000D
#define MSG_NCRBUTTONDBLCLK 0x000E

#define MSG_LASTMOUSEMSG    0x000F

    /* Group 2 from 0x0010 to 0x001F, the key messages.*/
#define MSG_FIRSTKEYMSG     0x0010

#define MSG_KEYDOWN         0x0010
#define MSG_CHAR            0x0011
#define MSG_KEYUP           0x0012
#define MSG_SYSKEYDOWN      0x0013
#define MSG_SYSCHAR         0x0014
#define MSG_SYSKEYUP        0x0015

#define MSG_LASTKEYMSG      0x001F

    /* Group 3 from 0x0020 to 0x005F, the post-mousekey messages. */
#define MSG_FIRSTPOSTMSG    0x0020

#define MSG_SETCURSOR       0x0020

    #define HT_UNKNOWN          0x00
    #define HT_OUT              0x01
    #define HT_MENUBAR          0x02
    #define HT_TRANSPARENT      0x03
    #define HT_BORDER_TOP       0x04
    #define HT_BORDER_BOTTOM    0x05
    #define HT_BORDER_LEFT      0x06
    #define HT_BORDER_RIGHT     0x07
    #define HT_CORNER_TL        0x08
    #define HT_CORNER_TR        0x09
    #define HT_CORNER_BL        0x0A
    #define HT_CORNER_BR        0x0B
    #define HT_CLIENT           0x0C

    #define SBPOS_LEFTARROW     0x81
    #define SBPOS_RIGHTARROW    0x82
    #define SBPOS_LEFTSPACE     0x83
    #define SBPOS_RIGHTSPACE    0x84
    #define SBPOS_UPARROW       0x85
    #define SBPOS_DOWNARROW     0x86
    #define SBPOS_UPSPACE       0x87
    #define SBPOS_DOWNSPACE     0x88
    #define SBPOS_THUMB         0x89
    #define SBPOS_UNKNOWN       0x80
    #define SBPOS_MASK          0x80

    #define HT_BORDER           0x11
    #define HT_NCLIENT          0x12
    #define HT_CAPTION          0x13
    #define HT_ICON             0x14
    #define HT_CLOSEBUTTON      0x15
    #define HT_MAXBUTTON        0x16
    #define HT_MINBUTTON        0x17
    #define HT_HSCROLL          0x18
    #define HT_VSCROLL          0x19

    #define HT_NEEDCAPTURE      0x10

#define MSG_NCHITTEST       0x0021
#define MSG_HITTEST         MSG_NCHITTEST
#define MSG_CHANGESIZE      0x0022
#define MSG_QUERYNCRECT     0x0023
#define MSG_QUERYCLIENTAREA 0x0024
#define MSG_SIZECHANGING    0x0025
#define MSG_SIZECHANGED     0x0026

#define MSG_SETFOCUS        0x0030
#define MSG_KILLFOCUS       0x0031
#define MSG_MOUSEACTIVE     0x0032
#define MSG_ACTIVE          0x0033
#define MSG_CHILDHIDDEN     0x0034
    #define RCTM_CLICK          1
    #define RCTM_KEY            2
    #define RCTM_MESSAGE        3
    #define RCTM_SHOWCTRL       4

#define MSG_ACTIVEMENU      0x0040
#define MSG_DEACTIVEMENU    0x0041

    /* Scroll bar notifying code */
    #define SB_LINEUP           0x01
    #define SB_LINEDOWN         0x02
    #define SB_LINELEFT         0x03
    #define SB_LINERIGHT        0x04
    #define SB_PAGEUP           0x05
    #define SB_PAGEDOWN         0x06
    #define SB_PAGELEFT         0x07
    #define SB_PAGERIGHT        0x08
    #define SB_THUMBPOSITION    0x09
    #define SB_THUMBTRACK       0x0A
    #define SB_ENDSCROLL        0x0B

#define MSG_HSCROLL         0x0042
#define MSG_VSCROLL         0x0043

#define MSG_NCSETCURSOR     0x0044

#define MSG_MOUSEMOVEIN     0x0050

#define MSG_LASTPOSTMSG     0x005F

    /* Group 4 from 0x0060 to 0x009F, the creation messages. */
#define MSG_FIRSTCREATEMSG  0x0060

#define MSG_CREATE          0x0060
#define MSG_NCCREATE        0x0061
#define MSG_INITPANES       0x0062	/* not used but for future */
#define MSG_DESTROYPANES    0x0063	/* not used but for future */
#define MSG_DESTROY         0x0064
#define MSG_NCDESTROY       0x0065
#define MSG_CLOSE           0x0066
#define MSG_NCCALCSIZE      0x0067
#define MSG_MAXIMIZE		0x0068
#define MSG_MINIMIZE		0x0069

#define MSG_LASTCREATEMSG   0x009F

    /* Group 5 from 0x00A0 to 0x00CF, the paint messages. */
#define MSG_FIRSTPAINTMSG   0x00A0

#define MSG_SHOWWINDOW      0x00A0
#define MSG_ERASEBKGND      0x00B0
#define MSG_PAINT           0x00B1
#define MSG_NCPAINT         0x00B2
#define MSG_NCACTIVATE      0x00B3
#define MSG_SYNCPAINT       0x00B4

/*
//<<<<<< 高志伟修改:移动到后面定义  2005/7/4
#define MSG_ENABLE          0x00C0
#define	MSG_EDIT_LOSTFOCUS	0x0136
#define	MSG_EDIT_GOTFOCUS	0x0137
//>>>>>> 高志伟修改:移动到后面定义  2005/7/4
*/

#define MSG_LASTPAINTMSG    0x00CF

    /* Group 6 from 0x00D0 to 0x00EF, the desktop messages. */
#define MSG_FIRSTSESSIONMSG 0x00D0

#define MSG_STARTSESSION    0x00D0
#define MSG_QUERYENDSESSION 0x00D1
#define MSG_ENDSESSION      0x00D2
#define MSG_REINITSESSION   0x00D3

#define MSG_ERASEDESKTOP    0x00E0
#define MSG_PAINTDESKTOP    0x00E1

#define MSG_DT_MOUSEOFF     0x00E1
#define MSG_DT_LBUTTONDOWN  0x00E2
#define MSG_DT_LBUTTONUP    0x00E3
#define MSG_DT_LBUTTONDBLCLK    0x00E4
#define MSG_DT_MOUSEMOVE    0x00E5
#define MSG_DT_RBUTTONDOWN  0x00E6
#define MSG_DT_RBUTTONUP    0x00E7
#define MSG_DT_RBUTTONDBLCLK    0x00E8

#define MSG_DT_KEYOFF       0x00DA
#define MSG_DT_KEYDOWN      0x00EA
#define MSG_DT_CHAR         0x00EB
#define MSG_DT_KEYUP        0x00EC
#define MSG_DT_SYSKEYDOWN   0x00ED
#define MSG_DT_SYSCHAR      0x00EE
#define MSG_DT_SYSKEYUP     0x00EF

#define MSG_LASTSESSIONMSG  0x00EF

    /* Group 7 from 0x00F0 to 0x010F, the window messages. */
#define MSG_FIRSTWINDOWMSG  0x00F0

#define MSG_ADDNEWMAINWIN   0x00F0
#define MSG_REMOVEMAINWIN   0x00F1
#define MSG_MOVETOTOPMOST   0x00F2
#define MSG_SETACTIVEMAIN   0x00F3
#define MSG_GETACTIVEMAIN   0x00F4
#define MSG_SHOWMAINWIN     0x00F5
#define MSG_HIDEMAINWIN     0x00F6
#define MSG_MOVEMAINWIN     0x00F7
#define MSG_SETCAPTURE      0x00F8
#define MSG_GETCAPTURE      0x00F9

#define MSG_ENDTRACKMENU    0x00FA
#define MSG_TRACKPOPUPMENU  0x00FB
#define MSG_CLOSEMENU       0x00FC
#define MSG_SCROLLMAINWIN   0x00FD
#define MSG_CARET_CREATE    0x00FE
#define MSG_CARET_DESTROY   0x00FF

#define MSG_ENABLEMAINWIN   0x0100
#define MSG_ISENABLED       0x0101

#define MSG_SETWINCURSOR    0x0102

#define MSG_SHOWGLOBALCTRL  0x010A
#define MSG_HIDEGLOBALCTRL  0x010B

#define MSG_LASTWINDOWMSG   0x010F

    /* Group 8 from 0x0120 to 0x013F, the dialog and control messages. */
#define MSG_FIRSTCONTROLMSG 0x0120

#define MSG_COMMAND         0x0120
#define MSG_SYSCOMMAND      0x0121

#define MSG_GETDLGCODE      0x0122
#define MSG_INITDIALOG      0x0123
#define MSG_NEXTDLGCTRL     0x0124
#define MSG_ENTERIDLE       0x0125
#define MSG_DLG_GETDEFID    0x0126
#define MSG_DLG_SETDEFID    0x0127
#define MSG_DLG_REPOSITION  0x0128

#define MSG_GETFONT         0x0130
#define MSG_SETFONT         0x0131

#define MSG_GETTEXTLENGTH   0x0132
#define MSG_GETTEXT         0x0133
#define MSG_SETTEXT         0x0134

#define MSG_ENABLE 	    0x0135
#define	MSG_EDIT_LOSTFOCUS	0x0136
#define	MSG_EDIT_GOTFOCUS	0x0137


#define MSG_LASTCONTROLMSG  0x013F

    /* Group 9 from 0x0140 to 0x016F, the system messages. */
#define MSG_FIRSTSYSTEMMSG  0x0140

#define MSG_QUIT            0x0140
#define MSG_IDLE            0x0142
#define MSG_TIMEOUT         0x0143
#define MSG_TIMER           0x0144
#define MSG_CARETBLINK      0x0145


#define MSG_IME_REGISTER    0x0151
#define MSG_IME_UNREGISTER  0x0152
#define MSG_IME_OPEN        0x0153
#define MSG_IME_CLOSE       0x0154
#define MSG_IME_SETSTATUS   0x0156
#define MSG_IME_GETSTATUS   0x0157
    #define IS_ENABLE       1
    #define IS_FULLCHAR     2
    #define IS_FULLPUNC     3
    #define IS_METHOD       4
#define MSG_IME_SETTARGET   0x0158
#define MSG_IME_GETTARGET   0x0159

#define MSG_SHOWMENU        0x0160
#define MSG_HIDEMENU        0x0161

#define MSG_ADDTIMER        0x0162
#define MSG_REMOVETIMER     0x0163
#define MSG_RESETTIMER      0x0164

#define MSG_WINDOWCHANGED   0x0165

#define MSG_BROADCASTMSG    0x0166

#define MSG_REGISTERWNDCLASS    0x0167
#define MSG_UNREGISTERWNDCLASS  0x0168
#define MSG_NEWCTRLINSTANCE     0x0169
#define MSG_REMOVECTRLINSTANCE  0x016A
#define MSG_GETCTRLCLASSINFO    0x016B
#define MSG_CTRLCLASSDATAOP     0x016C
    #define CCDOP_GETCCI        0x01
    #define CCDOP_SETCCI        0x02

#define MSG_REGISTERKEYHOOK     0x016D
#define MSG_REGISTERMOUSEHOOK   0x016E
#define MSG_UNREGISTERHOOK      0x016F

#define MSG_LASTSYSTEMMSG   0x016F

    /* Group 10 from 0x0170 to 0x018F, the menu messages */
#define MSG_FIRSTMENUMSG    0x0170

#define MSG_INITMENU        0x0170
#define MSG_INITMENUPOPUP   0x0171
#define MSG_MENUSELECT      0x0172
#define MSG_MENUCHAR        0x0173
#define MSG_ENTERMENULOOP   0x0174
#define MSG_EXITMENULOOP    0x0175
#define MSG_CONTEXTMENU     0x0176
#define MSG_NEXTMENU        0x0177

#define MSG_LASTMENUMSG     0x018F

#define MSG_FIRSTUSERMSG    0x0800

#define MSG_USER            0x0800

#define MSG_LASTUSERMSG     0xEFFF

typedef struct T_GUI_Msg
{
    T_GUI_HWND             hWnd;
    T_WORD           message;
    T_GUI_WPARAM           wParam;
    T_GUI_LPARAM           lParam;
    T_UWORD          time;
    T_GUI_Point          pt;
}T_GUI_Msg;
typedef T_GUI_Msg* T_GUI_pMsg;

#define QS_NOTIFYMSG        0x10000000
#define QS_DESKTIMER        0x20000000

#define QS_POSTMSG          0x40000000
#define QS_QUIT             0x80000000
#define QS_INPUT            0x01000000
#define QS_PAINT            0x02000000
#define QS_TIMER            0x0000FFFF
#define QS_EMPTY            0x00000000

#define fnGUI_GetMessage (*tpDL_GUITable->GetMessage)
#define fnGUI_HavePendingMessage (*tpDL_GUITable->HavePendingMessage)

#define PM_NOREMOVE     0x0000
#define PM_REMOVE       0x0001
#define PM_NOYIELD      0x0002

#define fnGUI_PeekPostMessage (*tpDL_GUITable->PeekPostMessage)

#define fnGUI_PostMessage  (*tpDL_GUITable->PostMessage)
#define fnGUI_SendMessage  (*tpDL_GUITable->SendMessage)
#define fnGUI_SendNotifyMessage (*tpDL_GUITable->SendNotifyMessage)
#define fnGUI_BroadcastMessage  (*tpDL_GUITable->BroadcastMessage)
#define fnGUI_PostQuitMessage  (*tpDL_GUITable->PostQuitMessage)
#define fnGUI_TranslateMessage  (*tpDL_GUITable->TranslateMessage)
#define fnGUI_DispatchMessage  (*tpDL_GUITable->DispatchMessage)
#define fnGUI_ThrowAwayMessages  (*tpDL_GUITable->ThrowAwayMessages)
#define fnGUI_EmptyMessages  (*tpDL_GUITable->EmptyMessages)



/******************************* Hooks support *******************************/
#define HOOK_OK         0
#define HHOOK_INVALID   -1

#define HOOK_STOP       1
#define HOOK_GOON       2

typedef struct T_GUI_KeyHook
{
    T_GUI_HWND hWnd;
    T_GUI_KeyMsgHook hook;
}T_GUI_KeyHook;

typedef struct T_GUI_MouseHook
{
    T_GUI_HWND hWnd;
    T_GUI_MouseMsgHook hook;
} T_GUI_MouseHook;

#define fnGUI_RegisterKeyMsgHook (*tpDL_GUITable->RegisterKeyMsgHook)
#define fnGUI_RegisterMouseMsgHook  (*tpDL_GUITable->RegisterMouseMsgHook)
#define fnGUI_UnregisterHook  (*tpDL_GUITable->UnregisterHook)
#ifdef GUI_CURSORSUPPORT
 #define fnGUI_GetCursorX  (*tpDL_GUITable->GetCursorX)
 #define fnGUI_GetCursorY  (*tpDL_GUITable->GetCursorY)
 #define fnGUI_SetCursorStep (*tpDL_GUITable->SetCursorStep)
 #define fnGUI_DrawCursor  (*tpDL_GUITable->DrawCursor)
#endif	/* cursor support */


/******************************* Style definitions ***************************/
/* Class styles */
#define CS_VREDRAW          0x0001
#define CS_HREDRAW          0x0002

#define CS_OWNDC            0x0020
#define CS_CLASSDC          0x0040
#define CS_PARENTDC         0x0080

#define CS_SAVEBITS         0x0800

#define CS_DBLCLKS          0x0008

#define CS_BYTEALIGNCLIENT  0x1000
#define CS_BYTEALIGNWINDOW  0x2000

#define CS_NOCLOSE          0x0200

#define CS_KEYCVTWINDOW     0x0004
#define CS_NOKEYCVT         0x0100

#define CS_GLOBALCLASS      0x4000

/* Window Styles */
/* Basic window types */
#define WS_OVERLAPPED       0x00000000L
#define WS_POPUP            0x80000000L
#define WS_CHILD            0x40000000L

/* Generic window states */
#define WS_VISIBLE          0x08000000L
#define WS_DISABLED         0x04000000L

/* Main window states */
#define WS_MINIMIZE         0x02000000L
#define WS_MAXIMIZE         0x01000000L

/* Main window styles */
#define WS_CAPTION          0x20000000L
#define WS_SYSMENU          0x10000000L
#define WS_DLGFRAME         0x00800000L
#define WS_BORDER           0x00400000L
#define WS_THICKFRAME       0x00200000L
#define WS_THINFRAME        0x00100000L
#define WS_VSCROLL          0x00080000L
#define WS_HSCROLL          0x00040000L
#define WS_MINIMIZEBOX      0x00020000L
#define WS_MAXIMIZEBOX      0x00010000L

/* Control window styles */
#define WS_GROUP            0x00020000L
#define WS_TABSTOP          0x00010000L

/* Common Window Styles */
#define WS_OVERLAPPEDWINDOW (WS_OVERLAPPED  | \
                             WS_CAPTION     | \
                             WS_SYSMENU     | \
                             WS_THICKFRAME  | \
                             WS_MINIMIZEBOX | \
                             WS_MAXIMIZEBOX )

#define WS_POPUPWINDOW      (WS_POPUP       | \
                             WS_BORDER      | \
                             WS_SYSMENU)

#define WS_CHILDWINDOW      (WS_CHILD)


/* Extended Window Styles */
#define WS_EX_NONE              0x00000000L
#define WS_EX_DLGMODALFRAME     0x00000001L
#define WS_EX_USEPRIVATECDC     0x00000002L
#define WS_EX_NOPARENTNOTIFY    0x00000004L
#define WS_EX_TOPMOST           0x00000008L
#define WS_EX_ACCEPTFILES       0x00000010L
#define WS_EX_TRANSPARENT       0x00000020L
#define WS_EX_MDICHILD          0x00000040L
#define WS_EX_TOOLWINDOW        0x00000080L
#define WS_EX_WINDOWEDGE        0x00000100L
#define WS_EX_CLIENTEDGE        0x00000200L
#define WS_EX_CONTEXTHELP       0x00000400L
#define WS_EX_USEPARENTCURSOR   0x00000800L

#define WS_EX_RIGHT             0x00001000L
#define WS_EX_LEFT              0x00000000L
#define WS_EX_RTLREADING        0x00002000L
#define WS_EX_LTRREADING        0x00000000L
#define WS_EX_LEFTSCROLLBAR     0x00004000L
#define WS_EX_RIGHTSCROLLBAR    0x00000000L

#define WS_EX_CONTROLPARENT     0x00010000L
#define WS_EX_STATICEDGE        0x00020000L
#define WS_EX_APPWINDOW         0x00040000L

#define WS_EX_IMECOMPOSE        0x10000000L
#define WS_EX_NOCLOSEBOX        0x20000000L
#define WS_EX_CTRLASMAINWIN     0x40000000L

#define WS_EX_OVERLAPPEDWINDOW  (WS_EX_WINDOWEDGE | \
                                 WS_EX_CLIENTEDGE)

#define WS_EX_PALETTEWINDOW     (WS_EX_WINDOWEDGE | \
                                 WS_EX_TOOLWINDOW | \
                                 WS_EX_TOPMOST)

/*for driver interface*/
#define fnGUI_GetLCDProperty (*tpDL_GUITable->GetLCDProperty)
#define fnGUI_MemToScreen  (*tpDL_GUITable->MemToScreen)
#define fnGUI_SetInstantPaint  (*tpDL_GUITable->SetInstantPaint)
#define fnGUI_CheckInstantPaint  (*tpDL_GUITable->CheckInstantPaint)
/******************************** Main window support ************************/
#define HWND_DESKTOP        0
#define HWND_INVALID        0xFFFFFFFF

typedef struct T_GUI_MainWinCreate
{
    T_UWORD dwStyle;
    T_UWORD dwExStyle;

    T_CONST T_BYTE* spCaption;
    T_GUI_HMENU hMenu;
    T_GUI_HICON hIcon;

    T_GUI_HWND  hHosting;  /* the hosting main window.*/

    T_WORD (*MainWindowProc)(T_GUI_HWND, T_WORD, T_GUI_WPARAM, T_GUI_LPARAM); /* message procedure */

    T_WORD lx, ty;
    T_WORD rx, by; /* window size */

    T_WORD iBkColor; /* background color */

    T_UWORD dwAddData;
}T_GUI_MainWinCreate;
typedef T_GUI_MainWinCreate* T_GUI_pMainWinCreate;

#define fnGUI_ExcludeWindowStyle  (*tpDL_GUITable->ExcludeWindowStyle)
#define fnGUI_IncludeWindowStyle  (*tpDL_GUITable->IncludeWindowStyle)
#define fnGUI_CreateMainWindow  (*tpDL_GUITable->CreateMainWindow)
#define fnGUI_DestroyMainWindow  (*tpDL_GUITable->DestroyMainWindow)
#define fnGUI_DefaultMainWinProc  (*tpDL_GUITable->DefaultMainWinProc)
#define fnGUI_DefaultControlProc  (*tpDL_GUITable->DefaultControlProc)

#define SW_HIDE              0x0000
#define SW_SHOW              0x0010
#define SW_SHOWNORMAL        0x0100

#define fnGUI_UpdateWindow (*tpDL_GUITable->UpdateWindow)
#define fnGUI_ShowWindow  (*tpDL_GUITable->ShowWindow)
#define fnGUI_EnableWindow (*tpDL_GUITable->EnableWindow)
#define fnGUI_IsWindowEnabled  (*tpDL_GUITable->IsWindowEnabled)
#define fnGUI_GetClientRect  (*tpDL_GUITable->GetClientRect)
#define fnGUI_GetWindowBkColor  (*tpDL_GUITable->GetWindowBkColor)
#define fnGUI_SetWindowBkColor  (*tpDL_GUITable->SetWindowBkColor)
#define fnGUI_GetWindowStyle  (*tpDL_GUITable->GetWindowStyle)
#define fnGUI_GetWindowExStyle  (*tpDL_GUITable->GetWindowExStyle)
#define fnGUI_GetWindowAdditionalData  (*tpDL_GUITable->GetWindowAdditionalData)
#define fnGUI_SetWindowAdditionalData  (*tpDL_GUITable->SetWindowAdditionalData)
#define fnGUI_GetWindowAdditionalData2 (*tpDL_GUITable->GetWindowAdditionalData2)
#define fnGUI_SetWindowAdditionalData2 (*tpDL_GUITable->SetWindowAdditionalData2)
#define fnGUI_GetWindowClassAdditionalData (*tpDL_GUITable->GetWindowClassAdditionalData)
#define fnGUI_SetWindowClassAdditionalData  (*tpDL_GUITable->SetWindowClassAdditionalData)
#define fnGUI_GetWindowCaption  (*tpDL_GUITable->GetWindowCaption)
#define fnGUI_SetWindowCaption  (*tpDL_GUITable->SetWindowCaption)
#define fnGUI_GetWindowCallbackProc  (*tpDL_GUITable->GetWindowCallbackProc)
#define fnGUI_SetWindowCallbackProc  (*tpDL_GUITable->SetWindowCallbackProc)

#define fnGUI_InvalidateRect  (*tpDL_GUITable->InvalidateRect)
#define fnGUI_BeginPaint  (*tpDL_GUITable->BeginPaint)
#define fnGUI_EndPaint  (*tpDL_GUITable->EndPaint)

#define fnGUI_ClientWidthToWindowWidth  (*tpDL_GUITable->ClientWidthToWindowWidth)
#define fnGUI_ClientHeightToWindowHeight  (*tpDL_GUITable->ClientHeightToWindowHeight)

#define fnGUI_ClientToScreen  (*tpDL_GUITable->ClientToScreen)
#define fnGUI_ScreenToClient  (*tpDL_GUITable->ScreenToClient)

#define fnGUI_WindowToScreen  (*tpDL_GUITable->WindowToScreen)
#define fnGUI_ScreenToWindow  (*tpDL_GUITable->ScreenToWindow)

#define fnGUI_IsMainWindow  (*tpDL_GUITable->IsMainWindow0
#define fnGUI_IsControl  (*tpDL_GUITable->IsControl)

#define fnGUI_IsWindow  (*tpDL_GUITable->IsWindow)
#define fnGUI_GetParent (*tpDL_GUITable->GetParent)
#define fnGUI_IsWindowVisible  (*tpDL_GUITable->IsWindowVisible)
#define fnGUI_GetWindowRect  (*tpDL_GUITable->GetWindowRect)

#define fnGUI_GetHosting  (*tpDL_GUITable->GetHosting)
#define fnGUI_GetFirstHosted  (*tpDL_GUITable->GetFirstHosted)
#define fnGUI_GetNextHosted  (*tpDL_GUITable->GetNextHosted)

#define fnGUI_GetWindowTextLength  (*tpDL_GUITable->GetWindowTextLength)
#define fnGUI_GetWindowText  (*tpDL_GUITable->GetWindowText)
#define fnGUI_SetWindowText  (*tpDL_GUITable->SetWindowText)

#define fnGUI_SetFocus  (*tpDL_GUITable->SetFocus)

#define fnGUI_GetFocus  (*tpDL_GUITable->GetFocus)
#define fnGUI_GetFocusChild  (*tpDL_GUITable->GetFocusChild)

#define fnGUI_SetActiveWindow  (*tpDL_GUITable->SetActiveWindow)
#define fnGUI_GetActiveWindow  (*tpDL_GUITable->GetActiveWindow)
#define fnGUI_SetCapture  (*tpDL_GUITable->SetCapture)
#define fnGUI_GetCapture  (*tpDL_GUITable->GetCapture)
#define fnGUI_ReleaseCapture  (*tpDL_GUITable->ReleaseCapture)

#define fnGUI_GetForegroundWindow fnGUI_GetActiveWindow
#define fnGUI_SetForegroundWindow fnGUI_SetActiveWindow

#define fnGUI_MoveWindow  (*tpDL_GUITable->MoveWindow)

#define fnGUI_ScrollWindow  (*tpDL_GUITable->ScrollWindow)

#define SB_HORZ     1
#define SB_VERT     2

#define fnGUI_EnableScrollBar  (*tpDL_GUITable->EnableScrollBar)
#define fnGUI_GetScrollPos  (*tpDL_GUITable->GetScrollPos)
#define fnGUI_GetScrollRange  (*tpDL_GUITable->GetScrollRange)
#define fnGUI_SetScrollPos  (*tpDL_GUITable->SetScrollPos)
#define fnGUI_SetScrollRange  (*tpDL_GUITable->SetScrollRange)
#define fnGUI_ShowScrollBar  (*tpDL_GUITable->ShowScrollBar)

#define SIF_RANGE           0x0001
#define SIF_PAGE            0x0002
#define SIF_POS             0x0004
#define SIF_DISABLENOSCROLL 0x0008
#define SIF_TRACKPOS        0x0010
#define SIF_ALL             (SIF_RANGE | SIF_PAGE | SIF_POS | SIF_TRACKPOS)

typedef struct T_GUI_ScrollInfo
{
    T_GUI_UINT    cbSize;
    T_GUI_UINT    fMask;
    T_WORD     nMin;
    T_WORD     nMax;
    T_GUI_UINT    nPage;
    T_WORD     nPos;
    T_WORD     nTrackPos;
}T_GUI_ScrollInfo, *T_GUI_lpScrollInfo;
typedef T_GUI_ScrollInfo T_CONST *T_GUI_lpcScrollInfo;/*const scroll info*/

#define fnGUI_SetScrollInfo  (*tpDL_GUITable->SetScrollInfo)
#define fnGUI_GetScrollInfo  (*tpDL_GUITable->GetScrollInfo)

#define fnGUI_MainWindowCleanup  (*tpDL_GUITable->MainWindowCleanup)

#define MWM_MINWIDTH            0
#define MWM_MINHEIGHT           1
#define MWM_BORDER              2
#define MWM_THICKFRAME          3
#define MWM_THINFRAME           4
#define MWM_CAPTIONY            5
#define MWM_ICONX               6
#define MWM_ICONY               7
#define MWM_MENUBARY            8
#define MWM_MENUBAROFFX         9
#define MWM_MENUBAROFFY         10
#define MWM_MENUITEMY           11
#define MWM_INTERMENUITEMX      12
#define MWM_INTERMENUITEMY      13
#define MWM_MENUITEMOFFX        14
#define MWM_MENUTOPMARGIN       15
#define MWM_MENUBOTTOMMARGIN    16
#define MWM_MENULEFTMARGIN      17
#define MWM_MENURIGHTMARGIN     18
#define MWM_MENUITEMMINX        19
#define MWM_MENUSEPARATORY      20
#define MWM_MENUSEPARATORX      21
#define MWM_SB_HEIGHT           22
#define MWM_SB_WIDTH            23
#define MWM_SB_INTERX           24
#define MWM_CXVSCROLL           25
#define MWM_CYVSCROLL           26
#define MWM_CXHSCROLL           27
#define MWM_CYHSCROLL           28
#define MWM_MINBARLEN           29
#define MWM_DEFBARLEN           30

#define MWM_ITEM_NUMBER         31

#define fnGUI_GetMainWinMetrics  (*tpDL_GUITable->GetMainWinMetrics)

#define BKC_CAPTION_NORMAL          0
#define FGC_CAPTION_NORMAL          1
#define BKC_CAPTION_ACTIVED         2
#define FGC_CAPTION_ACTIVED         3
#define BKC_CAPTION_DISABLED        4
#define FGC_CAPTION_DISABLED        5
#define WEC_FRAME_NORMAL            6
#define WEC_FRAME_ACTIVED           7
#define WEC_FRAME_DISABLED          8

#define BKC_MENUBAR_NORMAL          9   /*  PIXEL_lightgray */
#define FGC_MENUBAR_NORMAL          10  /*  PIXEL_black */
#define BKC_MENUBAR_HILITE          11  /*  PIXEL_darkblue */
#define FGC_MENUBAR_HILITE          12  /*  PIXEL_lightwhite */
#define FGC_MENUBAR_DISABLED        13  /*  PIXEL_darkgray */

#define BKC_MENUITEM_NORMAL         14  /*  PIXEL_lightgray */
#define FGC_MENUITEM_NORMAL         15  /*  PIXEL_black */
#define BKC_MENUITEM_HILITE         16  /*  PIXEL_darkblue */
#define FGC_MENUITEM_HILITE         17  /*  PIXEL_lightwhite */
#define FGC_MENUITEM_DISABLED       18  /*  PIXEL_darkgray */
#define BKC_PPPMENUTITLE            19  /*  PIXEL_lightgray */
#define FGC_PPPMENUTITLE            20  /*  PIXEL_blue */

#define WEC_3DFRAME_LEFT_OUTER      21
#define WEC_3DFRAME_LEFT_INNER      22
#define WEC_3DFRAME_TOP_OUTER       23
#define WEC_3DFRAME_TOP_INNER       24
#define WEC_3DFRAME_RIGHT_OUTER     25
#define WEC_3DFRAME_RIGHT_INNER     26
#define WEC_3DFRAME_BOTTOM_OUTER    27
#define WEC_3DFRAME_BOTTOM_INNER    28

#define WEC_3DFRAME_LEFT            29
#define WEC_3DFRAME_TOP             30
#define WEC_3DFRAME_RIGHT           31
#define WEC_3DFRAME_BOTTOM          32

#define BKC_CONTROL_DEF             33
#define FGC_CONTROL_DEF             34
#define WEC_FLAT_BORDER             35

#define WEC_ITEM_NUMBER             36

#define fnGUI_GetWindowElementColor  (*tpDL_GUITable->GetWindowElementColor)

#define SYSBMP_MINIMIZE         0
#define SYSBMP_MAXIMIZE         1
#define SYSBMP_RESTORE          2
#define SYSBMP_CLOSE            3
#define SYSBMP_ARROWUP          4
#define SYSBMP_ARROWUPD         5
#define SYSBMP_ARROWDOWN        6
#define SYSBMP_ARROWDOWND       7
#define SYSBMP_ARROWLEFT        8
#define SYSBMP_ARROWLEFTD       9
#define SYSBMP_ARROWRIGHT       10
#define SYSBMP_ARROWRIGHTD      11
#define SYSBMP_SUBMENU1         12
#define SYSBMP_SUBMENU2         13
#define SYSBMP_SUBMENU3         14
#define SYSBMP_SUBMENU4         15
#define SYSBMP_CHECK1           16
#define SYSBMP_CHECK2           17
#define SYSBMP_CHECK3           18
#define SYSBMP_CHECK4           19
#define SYSBMP_RADIO1           20
#define SYSBMP_RADIO2           21
#define SYSBMP_RADIO3           22
#define SYSBMP_RADIO4           23
#define SYSBMP_BUTTON           24
#define SYSBMP_CHECKMARK        25
#define SYSBMP_SPINBOX          26
#define SYSBMP_DOWNARROW        27
#define SYSBMP_UPDOWNARROW      28

#define SYSBMP_ITEM_NUMBER      30

#define fnGUI_GetSystemBitmap  (*tpDL_GUITable->GetSystemBitmap)

#define IDI_APPLICATION         0
#define IDI_HAND                1
#define IDI_STOP                IDI_HAND
#define IDI_QUESTION            2
#define IDI_EXCLAMATION         3
#define IDI_ASTERISK            4
#define IDI_INFORMATION         IDI_ASTERISK
#define SYSICO_ITEM_NUMBER      7

/*T_GUI_HICON fnGUI_GetLargeSystemIcon (T_WORD id);*/
#define  fnGUI_GetSmallSystemIcon  (*tpDL_GUITable->GetSmallSystemIcon)
#define fnGUI_GetLargeSystemIcon(id) fnGUI_GetSmallSystemIcon(id)



/********************** Non-Main Window Class Support ************************/
#define CS_VREDRAW          0x0001
#define CS_HREDRAW          0x0002
#define CS_DBLCLKS          0x0008
#define CS_OWNDC            0x0020
#define CS_CLASSDC          0x0040
#define CS_PARENTDC         0x0080
#define CS_NOCLOSE          0x0200
#define CS_SAVEBITS         0x0800
#define CS_BYTEALIGNCLIENT  0x1000
#define CS_BYTEALIGNWINDOW  0x2000
#define CS_GLOBALCLASS      0x4000

#define CS_IME              0x00010000

#define COP_STYLE           0x0001
#define COP_HCURSOR         0x0002
#define COP_BKCOLOR         0x0004
#define COP_WINPROC         0x0008
#define COP_ADDDATA         0x0010

typedef struct T_GUI_WndClass
{
    T_BYTE*   spClassName;

    T_UWORD   opMask;

    T_UWORD   dwStyle;

    T_WORD     iBkColor;
    T_WORD (*WinProc)(T_GUI_HWND, T_WORD, T_GUI_WPARAM, T_GUI_LPARAM);

    T_UWORD dwAddData;

}T_GUI_WndClass;
typedef T_GUI_WndClass* T_GUI_pWndClass;

#define MAINWINCLASSNAME    ("MAINWINDOW")

#define fnGUI_RegisterWindowClass  (*tpDL_GUITable->RegisterWindowClass)
#define fnGUI_UnregisterWindowClass  (*tpDL_GUITable->UnregisterWindowClass)
#define fnGUI_GetClassName  (*tpDL_GUITable->GetClassName)
#define fnGUI_GetWindowClassInfo  (*tpDL_GUITable->GetWindowClassInfo)
#define fnGUI_SetWindowClassInfo  (*tpDL_GUITable->SetWindowClassInfo)

/*************************** Non-Main Window support *************************/
#define fnGUI_CreateWindowEx  (*tpDL_GUITable->CreateWindowEx)

#define fnGUI_DestroyWindow  (*tpDL_GUITable->DestroyWindow)

#define fnGUI_CreateWindow(class_name, caption, style, id, x, y, w, h, parent, add_data) \
        fnGUI_CreateWindowEx(class_name, caption, style, 0, id, x, y, w, h, parent, add_data)

/******************************** Timer Support ******************************/
#define fnGUI_SetTimer (*tpDL_GUITable->SetTimer)
#define fnGUI_KillTimer (*tpDL_GUITable->KillTimer)
#define fnGUI_IsTimerInstalled  (*tpDL_GUITable->IsTimerInstalled)
#define fnGUI_ResetTimer  (*tpDL_GUITable->ResetTimer)
#define fnGUI_GetTickCount (*tpDL_GUITable->GetTickCount)

/******************************** IME Support ********************************/
#define fnGUI_IMEWindow  (*tpDL_GUITable->IMEWindow)
#define fnGUI_RegisterIMEWindow  (*tpDL_GUITable->RegisterIMEWindow)
#define fnGUI_UnregisterIMEWindow (*tpDL_GUITable->UnregisterIMEWindow)
#define fnGUI_GetIMEStatus  (*tpDL_GUITable->GetIMEStatus)
#define fnGUI_SetIMEStatus  (*tpDL_GUITable->SetIMEStatus)

/**************************** Caret support **********************************/
#define fnGUI_CreateCaret (*tpDL_GUITable->CreateCaret)
#define fnGUI_ChangeCaretSize  (*tpDL_GUITable->ChangeCaretSize)
#define fnGUI_ActiveCaret  (*tpDL_GUITable->ActiveCaret)
#define fnGUI_GetCaretBlinkTime (*tpDL_GUITable->GetCaretBlinkTime)
#define fnGUI_SetCaretBlinkTime  (*tpDL_GUITable->SetCaretBlinkTime)
#define fnGUI_DestroyCaret  (*tpDL_GUITable->DestroyCaret)
#define fnGUI_HideCaret  (*tpDL_GUITable->HideCaret)
#define fnGUI_ShowCaret  (*tpDL_GUITable->ShowCaret)
#define fnGUI_SetCaretPos  (*tpDL_GUITable->SetCaretPos)
#define fnGUI_GetCaretPos  (*tpDL_GUITable->GetCaretPos)
#define fnGUI_BlinkCaret  (*tpDL_GUITable->BlinkCaret)

/**************************** Control support ********************************/

/* Standard control IDs */
#define IDC_STATIC    0
#define IDOK          1
#define IDCANCEL      2
#define IDABORT       3
#define IDRETRY       4
#define IDIGNORE      5
#define IDYES         6
#define IDNO          7
#define IDC_STATIC_TEXT 8 //added by ChenHong
#define IDC_EXIT	  9 //<<<<<< 对于MessageBox,增加跳出键的响应码  高志伟 2005/9/2 >>>>>>

#define MINID_RESERVED      0xF001
#define MAXID_RESERVED      0xFFFF

/*********************************** Menu Support ****************************/
#define ERR_MNU_OK	0

/* Menu flags */
#define FLAG_MN_INSERT           	0x00000000L
#define FLAG_MN_CHANGE           	0x00000080L
#define FLAG_MN_APPEND           	0x00000100L
#define FLAG_MN_DELETE            	0x00000200L
#define FLAG_MN_REMOVE           	0x00001000L

#define FLAG_MN_BYCOMMAND      		0x00000000L
#define FLAG_MN_BYPOSITION       	0x00000400L

#define FLAG_MN_SEPARATOR        	0x00000800L

#define FLAG_MN_ENABLED          	0x00000000L
#define FLAG_MN_GRAYED           	0x00000001L
#define FLAG_MN_DISABLED         	0x00000002L

#define FLAG_MN_UNCHECKED        	0x00000000L
#define FLAG_MN_CHECKED     	    0x00000008L
#define FLAG_MN_USECHECKBITMAPS  	0x00000200L

#define FLAG_MN_STRING           	0x00000000L
#define FLAG_MN_BITMAP           	0x00000004L
#define FLAG_MN_OWNERDRAW      		0x00000100L

#define FLAG_MN_POPUP         		0x00000010L
#define FLAG_MN_MENUBARBREAK     	0x00000020L
#define FLAG_MN_MENUBREAK        	0x00000040L

#define FLAG_MN_UNHILITE         	0x00000000L
#define FLAG_MN_HILITE           	0x00000080L

#define FLAG_MN_DEFAULT          	0x00001000L
#define FLAG_MN_SYSMENU          	0x00002000L
#define FLAG_MN_HELP             	0x00004000L
#define FLAG_MN_RIGHTJUSTIFY     	0x00004000L

#define FLAG_MN_MOUSESELECT     	0x00008000L
#define FLAG_MN_END              	0x00000080L


#define TYPE_FLAG_MN_STRING          	FLAG_MN_STRING
#define TYPE_FLAG_MN_BITMAP          	FLAG_MN_BITMAP
#define TYPE_FLAG_MN_BMPSTRING       	0x00010000L
#define TYPE_FLAG_MN_MENUBARBREAK    	FLAG_MN_MENUBARBREAK
#define TYPE_FLAG_MN_MENUBREAK       	FLAG_MN_MENUBREAK
#define TYPE_FLAG_MN_OWNERDRAW       	FLAG_MN_OWNERDRAW
#define TYPE_FLAG_MN_RADIOCHECK      	0x00000200L
#define TYPE_FLAG_MN_SEPARATOR       	FLAG_MN_SEPARATOR
#define TYPE_FLAG_MN_RIGHTORDER      	0x00002000L
#define TYPE_FLAG_MN_RIGHTJUSTIFY    	FLAG_MN_RIGHTJUSTIFY

#define STA_FLAG_MN_GRAYED           	0x00000003L
#define STA_FLAG_MN_DISABLED         	STA_FLAG_MN_GRAYED
#define STA_FLAG_MN_CHECKED          	FLAG_MN_CHECKED
#define STA_FLAG_MN_HILITE           	FLAG_MN_HILITE
#define STA_FLAG_MN_ENABLED          	FLAG_MN_ENABLED
#define STA_FLAG_MN_UNCHECKED        	FLAG_MN_UNCHECKED
#define STA_FLAG_MN_UNHILITE         	FLAG_MN_UNHILITE
#define STA_FLAG_MN_DEFAULT          	FLAG_MN_DEFAULT


/* System Menu Command Values */
  #define SYSMNC_SIZE         		0xF000
  #define SYSMNC_MOVE         		0xF010
  #define SYSMNC_MINIMIZE     		0xF020
  #define SYSMNC_MAXIMIZE     		0xF030
  #define SYSMNC_NEXTWINDOW   		0xF040
  #define SYSMNC_PREVWINDOW   		0xF050
  #define SYSMNC_CLOSE        		0xF060
  #define SYSMNC_VSCROLL      		0xF070
  #define SYSMNC_HSCROLL      		0xF080
  #define SYSMNC_MOUSEMENU    		0xF090
  #define SYSMNC_KEYMENU      		0xF100
  #define SYSMNC_ARRANGE      		0xF110
  #define SYSMNC_RESTORE      		0xF120
  #define SYSMNC_TASKLIST     		0xF130
  #define SYSMNC_SCREENSAVE   		0xF140
  #define SYSMNC_HOTKEY       		0xF150

  #define SYSMNC_DEFAULT      		0xF160
  #define SYSMNC_MONITORPOWER 		0xF170
  #define SYSMNC_CONTEXTHELP  		0xF180
  #define SYSMNC_SEPARATOR    		0xF00F

/* MENUITEMINFO flags */
  #define FLAG_MII_STATE       		0x00000001
  #define FLAG_MII_ID          		0x00000002
  #define FLAG_MII_SUBMENU     		0x00000004
  #define FLAG_MII_CHECKMARKS  		0x00000008
  #define FLAG_MII_TYPE        		0x00000010
  #define FLAG_MII_DATA        		0x00000020
  #define FLAG_MII_STRING     		0x00000040
  #define FLAG_MII_BITMAP      		0x00000080
  #define FLAG_MII_FTYPE       		0x00000100


/* Flags for TrackPopupMenu */
  #define FLAG_TPM_LEFTBUTTON  		0x0000L
  #define FLAG_TPM_RIGHTBUTTON 		0x0002L
  #define FLAG_TPM_LEFTALIGN   		0x0000L
  #define FLAG_TPM_CENTERALIGN 		0x0004L
  #define FLAG_TPM_RIGHTALIGN  		0x0008L
  #define FLAG_TPM_TOPALIGN        	0x0000L
  #define FLAG_TPM_VCENTERALIGN   	0x0010L
  #define FLAG_TPM_BOTTOMALIGN  	0x0020L

  #define FLAG_TPM_HORIZONTAL      	0x0000L     /* Horz alignment matters more */
  #define FLAG_TPM_VERTICAL        	0x0040L     /* Vert alignment matters more */
  #define FLAG_TPM_NONOTIFY        	0x0080L     /* Don't send any notification msgs */
  #define FLAG_TPM_RETURNCMD 	   	0x0100L

  #define FLAG_TPM_DESTROY         	0x1000L       /* Destroy menu after tracking. */
  #define FLAG_TPM_SYSCMD          	0x2000L       /* Send system command. */
  #define FLAG_TPM_DEFAULT         	0x0000L       /* Default tracking flag. */


/* return codes for WM_MENUCHAR */
  #define MNCODE_IGNORE  0
  #define MNCODE_CLOSE   1
  #define MNCODE_EXECUTE 2
  #define MNCODE_SELECT  3


typedef struct T_GUI_MenuItemInfo {
    T_UWORD         mask;
    T_UWORD         type;
    T_UWORD         state;
    T_WORD          id;
    T_GUI_HMENU         hSubMenu;
    T_GUI_pBitmap       hBmpChecked;
    T_GUI_pBitmap       hBmpUnchecked;
    T_WORD          ItemData;
    T_WORD          TypeData;
    T_WORD          cch;
}T_GUI_MenuItemInfo;
typedef T_GUI_MenuItemInfo* T_GUI_pMenuItemInfo;

/* Menu creation */
#define fnGUI_CreateMenu  (*tpDL_GUITable->CreateMenu)
#define fnGUI_CreatePopupMenu  (*tpDL_GUITable->CreatePopupMenu)
#define fnGUI_CreateSystemMenu  (*tpDL_GUITable->CreateSystemMenu)
#define fnGUI_InsertMenuItem  (*tpDL_GUITable->InsertMenuItem)

#define fnGUI_RemoveMenu  (*tpDL_GUITable->RemoveMenu)
#define fnGUI_DeleteMenu  (*tpDL_GUITable->DeleteMenu)
#define fnGUI_DestroyMenu  (*tpDL_GUITable->DestroyMenu)

#define fnGUI_IsMenu  (*tpDL_GUITable->IsMenu)

#define fnGUI_SetMenu  (*tpDL_GUITable->SetMenu)
#define fnGUI_GetMenu  (*tpDL_GUITable->GetMunu)

#define fnGUI_DrawMenuBar (*tpDL_GUITable->DrawMenuBar)
#define fnGUI_TrackMenuBar  (*tpDL_GUITable->TrackMenuBar)
#define fnGUI_TrackPopupMenu  (*tpDL_GUITable->TrackPopupMenu)
#define fnGUI_GetMenuBarItemRect  (*tpDL_GUITable->GetMenuBarItemRect)

#define FLAG_HM_UPITEM      0x01
#define FLAG_HM_DOWNITEM    0x02
#define FLAG_HM_DEFAULT     0x00
#define fnGUI_HiliteMenuBarItem  (*tpDL_GUITable->HiliteMenuBarItem)

#define fnGUI_GetMenuItemCount  (*tpDL_GUITable->GetMenuItemCount)
#define fnGUI_GetMenuItemID  (*tpDL_GUITable->GetMenuItemID)
#define fnGUI_GetMenuItemInfo  (*tpDL_GUITable->GetMenuItemInfo)

#define fnGUI_GetPopupSubMenu  (*tpDL_GUITable->GetPopupSubMenu)
#define fnGUI_StripPopupHead  (*tpDL_GUITable->StripPopupHead)
#define fnGUI_GetSubMenu  (*tpDL_GUITable->GetSubMenu)
#define fnGUI_GetSystemMenu  (*tpDL_GUITable->GetSystemMenu)

#define fnGUI_EnableMenuItem  (*tpDL_GUITable->EnableMenuItem)
#define fnGUI_CheckMenuRadioItem  (*tpDL_GUITable->CheckMenuRadioItem)

#define fnGUI_SetMenuItemBitmaps  (*tpDL_GUITable->SetMenuItemBitmaps)

#define fnGUI_SetMenuItemInfo  (*tpDL_GUITable->SetMenuItemInfo)

/*************************** Dialog support **********************************/
#define ERR_DLG_OK		0
#define ERR_DLG_FAILED -1

#define DLG_ITEM_CHECKED 	1
#define DLG_ITEM_NOCHECKED	0

/* Dialog codes */
#define DLGCODE_WANTARROWS     	0x0001      /* Control wants arrow keys         */
#define DLGCODE_WANTTAB        	0x0002      /* Control wants tab keys           */
#define DLGCODE_WANTALLKEYS    	0x0004      /* Control wants all keys           */
#define DLGCODE_WANTCHARS      	0x0008      /* Want MSG_CHAR messages           */

#define DLGCODE_HASSETSEL      	0x0010      /* Understands EM_SETSEL message    */

#define DLGCODE_DEFPUSHBUTTON  	0x0100      /* Default pushbutton               */
#define DLGCODE_PUSHBUTTON     	0x0200      /* Non-default pushbutton           */
#define DLGCODE_RADIOBUTTON    	0x0400      /* Radio button                     */
#define DLGCODE_3STATE         	0x0800      /* 3 States button item             */
#define DLGCODE_STATIC         	0x1000      /* Static item: don't include       */
#define DLGCODE_BUTTON         	0x2000      /* Button item: can be checked      */

typedef struct
{
    T_BYTE*       class_name;             /* control class */
    T_UWORD       dwStyle;                /* control style */
    T_WORD         x, y, w, h;            /* control position in dialog */
    T_WORD         id;                    /* control identifier */
    T_CONST T_BYTE* caption;              /* control caption */
    T_UWORD       dwAddData;              /* additional data */

    T_UWORD       dwExStyle;              /* control extended style */
} T_GUI_CtrlData;
typedef T_GUI_CtrlData* T_GUI_pCtrlData;

typedef struct
{
    T_UWORD       dwStyle;                /* dialog box style */
    T_UWORD       dwExStyle;              /* dialog box extended style */
    T_WORD        x, y, w, h;             /* dialog box position */
    T_CONST T_BYTE* caption;              /* dialog box caption */
    T_GUI_HICON       hIcon;                  /* dialog box icon */
    T_GUI_HMENU       hMenu;                  /* dialog box menu */
    T_WORD        ControlNr;              /* number of controls */
    T_GUI_pCtrlData   controls;               /* poiter to control array */
    T_UWORD     dwAddData;                /* addtional data, must be zero */
} T_GUI_DlgTemplate;
typedef T_GUI_DlgTemplate* T_GUI_pDlgTemplate;

#define fnGUI_CreateMainWindowIndirect  (*tpDL_GUITable->CreateMainWindowIndirect)

#define fnGUI_DestroyMainWindowIndirect  (*tpDL_GUITable->DestroyMainWindowIndirect)

#define fnGUI_DialogBoxIndirectParam  (*tpDL_GUITable->DialogBoxIndirectParam)

#define fnGUI_EndDialog  (*tpDL_GUITable->EndDialog)
#define fnGUI_DestroyAllControls  (*tpDL_GUITable->DestroyAllControls)

#define fnGUI_DefaultDialogProc  (*tpDL_GUITable->DefaultDialogProc)

#define fnGUI_GetDlgDefPushButton  (*tpDL_GUITable->GetDlgDefPushButton)
#define fnGUI_GetDlgCtrlID  (*tpDL_GUITable->GetDlgCtrlID)
#define fnGUI_GetDlgItem  (*tpDL_GUITable->GetDlgItem)
#define fnGUI_GetDlgItemInt (*tpDL_GUITable->GetDlgItemInt)

#define fnGUI_GetDlgItemText  (*tpDL_GUITable->GetDlgItemText)

#define fnGUI_GetDlgItemText2  (*tpDL_GUITable->GetDlgItemText2)
#define fnGUI_GetNextDlgGroupItem  (*tpDL_GUITable->GetNextDlgGroupItem)
#define fnGUI_GetNextDlgTabItem  (*tpDL_GUITable->GetNextDlgTabItem)

#define fnGUI_SendDlgItemMessage  (*tpDL_GUITable->SendDlgItemMessage)
#define fnGUI_SetDlgItemInt  (*tpDL_GUITable->SetDlgItemInt)
#define fnGUI_SetDlgItemText  (*tpDL_GUITable->SetDlgItemText)

#ifdef _CTRL_BUTTON
	#define fnGUI_CheckDlgButton  (*tpDL_GUITable->CheckDlgButton)
	#define fnGUI_CheckRadioButton  (*tpDL_GUITable->CheckRadioButton)

	#define fnGUI_IsDlgButtonChecked  (*tpDL_GUITable->IsDlgButtonChecked)
#endif

/****** Message Box support *************************************************/
#if defined(_CTRL_STATIC) && defined (_CTRL_BUTTON)

#define MB_OK                   0x00000000
#define MB_OKCANCEL             0x00000001
#define MB_YESNO                0x00000002
#define MB_RETRYCANCEL          0x00000003
#define MB_ABORTRETRYIGNORE     0x00000004
#define MB_YESNOCANCEL          0x00000005
#define MB_CANCELASBACK         0x00000008
#define MB_TYPEMASK             0x00000007

#define MB_ICONHAND             0x00000010
#define MB_ICONQUESTION         0x00000020
#define MB_ICONEXCLAMATION      0x00000030
#define MB_ICONASTERISK         0x00000040
#define MB_ICONMASK             0x000000F0

#define MB_ICONINFORMATION      	MB_ICONASTERISK
#define MB_ICONSTOP             	MB_ICONHAND

#define MB_DEFBUTTON1           0x00000000
#define MB_DEFBUTTON2           0x00000100
#define MB_DEFBUTTON3           0x00000200
#define MB_DEFMASK              0x00000F00

#define MB_NOFOCUS              0x00008000

#define MB_ALIGNCENTER          0x00000000
#define MB_ALIGNTOPLEFT         0x00010000
#define MB_ALIGNBTMLEFT         0x00020000
#define MB_ALIGNTOPRIGHT        0x00030000
#define MB_ALIGNBTMRIGHT        0x00040000
#define MB_ALIGNMASK            0x00070000

#define MB_BASEDONPARENT        0x00080000

#define	MB_AUTOCLOSE			0x00100000

#define fnGUI_MessageBox (*tpDL_GUITable->MessageBox)

#define fnGUI_RegisterDialogFunc  (*tpDL_GUITable->RegisterDialogFunc)
#define fnGUI_UnRegisterDialogFunc  (*tpDL_GUITable->UnRegisterDialogFunc)
#define fnGUI_PutImageArea           (*tpDL_GUITable->PutImageArea)				//新增函数:快速帖图



#endif /* _CTRL_STATIC && _CTRL_BUTTON */


#ifdef __cplusplus
}
#endif  /* __cplusplus */

#endif /* _GUIWINDOW_H */

