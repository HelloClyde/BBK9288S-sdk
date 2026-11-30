/* $Id: guiControl.h V1.0 2001/09/20 */
/*****************************************************************
 *    This source code has been made available to you by EPSON on an AS-IS
 *    basis.  Anyone receiving this source is licensed under EPSON
 *    copyrights to use it in any way he or she deems fit, including
 *    copying it, modifying it, compiling it, and redistributing it either
 *    with or without modifications.
 *
 *    Any person who transfers this source code or any derivative work
 *    must include the EPSON copyright notice, this paragraph, and the
 *    preceding two paragraphs in the transferred software.
 *
 *    COPYRIGHT   EPSON  CORPORATION 2001
 *    LICENSED MATERIAL  -  PROGRAM PROPERTY OF EPSON
 ***********************************************************************/


/******************************************************************
  * FILE: guiControl.h
  * MODULE:  CONTROL
  *
  *  PURPOSE: declaration of the macro-definition and function  for Control
  *
  *
  * AUTHOR(S): Liyq
  * GROUP: GUI Group
  * DATE CREATED: 2001/09/20
  * REFERENCE DOCUMENT ID:
  * MODIFICATIONS:
  *    Date           userName     Description
  *    2001/09/26     Liyq        Create this file
  *    2001/12/10     PengWen  Add TreeView structure id field and MSG_TV_IDFINDING
  *                                          message.
  *******************************************************************/


#ifndef _GUICONTROL_H
#define _GUICONTROL_H

#ifdef __cplusplus
extern "C" {
#endif  /* __cplusplus */

/************************** Control Helpers **********************************/
#define fnGUI_Draw3DControlFrame  (*tpDL_GUITable->Draw3DControlFrame)





#define fnGUI_DrawFlatControlFrameEx  (*tpDL_GUITable->DrawFlatControlFrameEx)


#define fnGUI_DrawFlatControlFrame(hdc, x0, y0, x1, y1, fillc, updown) \
                 fnGUI_DrawFlatControlFrameEx(hdc, x0, y0, x1, y1, fillc, 3, updown);

#define fnGUI_NotifyParent(hwnd, id, code)  \
			fnGUI_SendNotifyMessage (fnGUI_GetParent(hwnd),\
									 MSG_COMMAND,\
									(T_GUI_WPARAM)MAKELONG (id, code),\
									(T_GUI_LPARAM)hwnd);

/****** control messages *****************************************************/
/* NOTE: Control messages start from 0xF000 to 0xFFFF */

#define MSG_FIRSTCTRLMSG    0xF000
#define MSG_LASTCTRLMSG     0xFFFF


/****** Static Control ******************************************************/
#ifdef _CTRL_STATIC

#define CTRL_STATIC         ("static")

/* Static Control Styles */
#define STY_STATIC_LEFT							0x00000000L
#define STY_STATIC_CENTER						0x00000001L
#define STY_STATIC_RIGHT						0x00000002L
#define STY_STATIC_ICON							0x00000003L
#define STY_STATIC_BLACKRECT					0x00000004L
#define STY_STATIC_GRAYRECT						0x00000005L
#define STY_STATIC_WHITERECT					0x00000006L
#define STY_STATIC_BLACKFRAME					0x00000007L
#define STY_STATIC_GRAYFRAME					0x00000008L
#define STY_STATIC_WHITEFRAME					0x00000009L
#define STY_STATIC_GROUPBOX						0x0000000AL
#define STY_STATIC_SIMPLE						0x0000000BL
#define STY_STATIC_LEFTNOWORDWRAP				0x0000000CL
#define STY_STATIC_OWNERDRAW					0x0000000DL
#define STY_STATIC_BITMAP						0x0000000EL
#define STY_STATIC_ENHMETAFILE					0x0000000FL
#define STY_STATIC_TYPEMASK						0x0000000FL

#define STY_STATIC_NOPREFIX         			0x00000080L

#define STY_STATIC_ETCHEDHORZ			0x00000010L
#define STY_STATIC_ETCHEDVERT			0x00000011L
#define STY_STATIC_ETCHEDFRAME			0x00000012L
#define STY_STATIC_ETCTYPEMAKS			0x0000001FL

#define STY_STATIC_BKTRANSPARENT		0x00000020L		// ADDED BY DAVID CHENG

#define STY_STATIC_NOTIFY				0x00000100L
#define STY_STATIC_CENTERIMAGE			0x00000200L
#define STY_STATIC_RIGHTJUST		    0x00000400L
#define STY_STATIC_REALSIZEIMAGE		0x00000800L

/* Static Control messages */
#define MSG_STATIC_SETICON					0xF170
#define MSG_STATIC_GETICON					0xF171
#define MSG_STATIC_SETIMAGE			   		0xF172
#define MSG_STATIC_GETIMAGE					0xF173

#define MSG_STATIC_MSGMAX					0xF175

/* Static Control notification code */
#define SIG_STATIC_DBLCLK					1
#define SIG_STATIC_ENABLE					2
#define SIG_STATIC_DISABLE				3
#define SIG_STATIC_CLICKED				4
#define SIG_STATIC_SETFOCUS				5	/*added by ChenHong 2003.1.8*/
#define SIG_STATIC_KILLFOCUS			6	/*added by ChenHong 2003.1.8*/


/* Static Control return values */
#define STATIC_OKAY                  0
#define STATIC_ERR                  (-1)
#define STATIC_ERRSPACE         	(-2)

#endif /* _CTRL_STATIC */

/****** Button Control ******************************************************/
#ifdef _CTRL_BUTTON

#define CTRL_BUTTON         ("button")

/* Button Styles */
#define STY_BTN_PUSHBUTTON				0x00000000L
#define STY_BTN_DEFPUSHBUTTON			0x00000001L
#define STY_BTN_CHECKBOX				0x00000002L
#define STY_BTN_AUTOCHECKBOX			0x00000003L
#define STY_BTN_RADIOBUTTON				0x00000004L
#define STY_BTN_3STATE					0x00000005L
#define STY_BTN_AUTO3STATE				0x00000006L
#define STY_BTN_GROUPBOX				0x00000007L
#define STY_BTN_USERBUTTON				0x00000008L
#define STY_BTN_AUTORADIOBUTTON			0x00000009L
#define STY_BTN_OWNERDRAW				0x0000000BL
#define STY_BTN_TYPEMASK				0x0000000FL

#define STY_BTN_TEXT					0x00000000L
#define STY_BTN_LEFTTEXT				0x00000020L
#define STY_BTN_ICON					0x00000040L
#define STY_BTN_BITMAP					0x00000080L
#define STY_BTN_ICONWITHSTRING             0x00000090L
#define STY_BTN_CONTENTMASK				0x000000F0L

#define STY_BTN_LEFT					0x00000100L
#define STY_BTN_RIGHT					0x00000200L
#define STY_BTN_CENTER					0x00000300L
#define STY_BTN_TOP						0x00000400L
#define STY_BTN_BOTTOM					0x00000800L
#define STY_BTN_VCENTER					0x00000C00L
#define STY_BTN_ALIGNMASK				0x00000F00L

#define STY_BTN_PUSHLIKE				0x00001000L
#define STY_BTN_MULTLINE				0x00002000L
#define STY_BTN_NOTIFY					0x00004000L
#define STY_BTN_FLAT					0x00008000L
#define STY_BTN_RIGHTBUTTON			STY_BTN_LEFTTEXT

#define STA_BTN_UNCHECKED			0x0000
#define STA_BTN_CHECKED				0x0001
#define STA_BTN_INDETERMINATE		0x0002
#define STA_BTN_PUSHED				0x0004
#define STA_BTN_FOCUS				0x0008

/* Button Control messages */
#define MSG_BTN_GETCHECK					0xF0F0
#define MSG_BTN_SETCHECK					0xF0F1
#define MSG_BTN_GETSTATE					0xF0F2
#define MSG_BTN_SETSTATE					0xF0F3
#define MSG_BTN_SETSTYLE					0xF0F4
#define MSG_BTN_CLICK						0xF0F5
#define MSG_BTN_GETIMAGE					0xF0F6
#define MSG_BTN_SETIMAGE					0xF0F7
    #define MSG_BTN_IMAGE_BITMAP			1
    #define MSG_BTN_IMAGE_ICON				2

/* User Button notification codes */
#define SIG_BTN_CLICKED							0
#define SIG_BTN_PAINT							1
#define SIG_BTN_HILITE							2
#define SIG_BTN_UNHILITE						3
#define SIG_BTN_DISABLE							4
#define SIG_BTN_DOUBLECLICKED					5
#define SIG_BTN_PUSHED					SIG_BTN_HILITE
#define SIG_BTN_UNPUSHED				SIG_BTN_UNHILITE
#define SIG_BTN_DBLCLK					SIG_BTN_DOUBLECLICKED
#define SIG_BTN_SETFOCUS						6
#define SIG_BTN_KILLFOCUS						7

#define BTN_OKAY                 0
#define BTN_ERR                 (-1)
#define BTN_ERRSPACE         	(-2)

#endif /* _CTRL_BUTTON */

/****** Edit and MEdit Control ***********************************************/
#if defined(_CTRL_EDIT) || defined(_CTRL_MEDIT)

#define CTRL_SLEDIT         ("sledit")
#define CTRL_EDIT           ("edit")
#define CTRL_MLEDIT         ("mledit")
#define CTRL_MEDIT          ("medit")

/* Edit control styles */
#define STY_EDIT_LEFT						0x00000000L
#define STY_EDIT_CENTER						0x00000001L
#define STY_EDIT_RIGHT						0x00000002L
#define STY_EDIT_MULTILINE					0x00000004L
#define STY_EDIT_UPPERCASE					0x00000008L
#define STY_EDIT_LOWERCASE					0x00000010L
#define STY_EDIT_PASSWORD					0x00000020L
#define STY_EDIT_AUTOVSCROLL				0x00000040L
#define STY_EDIT_AUTOHSCROLL				0x00000080L
#define STY_EDIT_NOHIDESEL					0x00000100L
#define STY_EDIT_OEMCONVERT					0x00000400L
#define STY_EDIT_READONLY					0x00000800L
#define STY_EDIT_BASELINE					0x00001000L
#define STY_EDIT_AUTOWRAP					0x00002000L

/* Edit Control messages */
#define MSG_EDIT_GETSEL               0xF0B0
#define MSG_EDIT_SETSEL               0xF0B1
#define MSG_EDIT_GETRECT              0xF0B2
#define MSG_EDIT_SETRECT              0xF0B3
#define MSG_EDIT_SETRECTNP            0xF0B4
#define MSG_EDIT_SCROLL               0xF0B5
#define MSG_EDIT_LINESCROLL           0xF0B6
#define MSG_EDIT_SCROLLCARET          0xF0B7
#define MSG_EDIT_GETMODIFY            0xF0B8
#define MSG_EDIT_SETMODIFY            0xF0B9
#define MSG_EDIT_GETLINECOUNT         0xF0BA
#define MSG_EDIT_LINEINDEX            0xF0BB
#define MSG_EDIT_SETHANDLE            0xF0BC
#define MSG_EDIT_GETHANDLE            0xF0BD
#define MSG_EDIT_GETTHUMB             0xF0BE
#define MSG_EDIT_LINELENGTH           0xF0C1
#define MSG_EDIT_REPLACESEL           0xF0C2
#define MSG_EDIT_GETLINE              0xF0C4
#define MSG_EDIT_LIMITTEXT            0xF0C5
#define MSG_EDIT_CANUNDO              0xF0C6
#define MSG_EDIT_UNDO                 0xF0C7
#define MSG_EDIT_FMTLINES             0xF0C8
#define MSG_EDIT_LINEFROMCHAR         0xF0C9
#define MSG_EDIT_SETTABSTOPS          0xF0CB
#define MSG_EDIT_SETPASSWORDCHAR      0xF0CC
#define MSG_EDIT_EMPTYUNDOBUFFER      0xF0CD
#define MSG_EDIT_GETFIRSTVISIBLELINE  0xF0CE
#define MSG_EDIT_SETREADONLY          0xF0CF
#define MSG_EDIT_SETWORDBREAKPROC     0xF0D0
#define MSG_EDIT_GETWORDBREAKPROC     0xF0D1
#define MSG_EDIT_GETPASSWORDCHAR      0xF0D2
#define MSG_EDIT_SETMARGINS           0xF0D3
#define MSG_EDIT_GETMARGINS           0xF0D4
#define MSG_EDIT_SETLIMITTEXT         MSG_EDIT_LIMITTEXT
#define MSG_EDIT_GETLIMITTEXT         0xF0D5
#define MSG_EDIT_POSFROMCHAR          0xF0D6
#define MSG_EDIT_CHARFROMPOS          0xF0D7
#define MSG_EDIT_SETIMESTATUS         0xF0D8
#define MSG_EDIT_GETIMESTATUS         0xF0D9
#define MSG_EDIT_MOVECARET            0xF0DA	// added by david cheng  on 2005-06-30


#define MSG_MEDIT_SCROLLCHANGE	0xF0DB
#define MSG_EDIT_GETCARET				0xF0DC	//<<<<<<高志伟 2005/8/3	取得当前Editor的光标偏移


/* Edit control notification codes */
#define SIG_EDIT_CLICKED          0x0001
#define SIG_EDIT_DBLCLK           0x0002
#define SIG_EDIT_SETFOCUS         0x0100
#define SIG_EDIT_KILLFOCUS        0x0200
#define SIG_EDIT_CHANGE           0x0300
#define SIG_EDIT_UPDATE           0x0400
#define SIG_EDIT_ERRSPACE         0x0500
#define SIG_EDIT_MAXTEXT          0x0501
#define SIG_EDIT_HSCROLL          0x0601
#define SIG_EDIT_VSCROLL          0x0602
#define SIG_EDIT_ENTER            0x0700
#define SIG_EDIT_MAX_LINE_TEXT	  0x0800	//<<<<<<多行Editor达到最大行长,发送本通知 高志伟 2005/9/5 >>>>>>
#define	SIG_EDIT_MEM_FAIL		  0x0900	
#endif /* _CTRL_EDIT || _CTRL_MEDIT */

/****** Progress Bar Control *************************************************/
#ifdef _CTRL_PROGRESSBAR

#define CTRL_PROGBAR        ("progressbar")

/* Progress Bar styles */
#define STY_PB_NOTIFY              0x0001L
#define STY_PB_VERTICAL            0x0002L

/* Progress Bar messages */
#define MSG_PB_SETRANGE            0xF0A0
#define MSG_PB_SETSTEP             0xF0A1
#define MSG_PB_SETPOS              0xF0A2
#define MSG_PB_DELTAPOS            0xF0A3
#define MSG_PB_STEPIT              0xF0A4

/* Progress Bar notification code */
#define SIG_PB_REACHMAX            1
#define SIG_PB_REACHMIN            2

#define PB_OKAY                  0
#define PB_ERR                  (-1)
#define PB_ERRSPACE         	(-2)

#endif /* _CTRL_PROGRESSBAR */

/****** List Box Control *****************************************************/
#ifdef _CTRL_LISTBOX

#define CTRL_LISTBOX        ("listbox")

/* Listbox styles */
#define STY_LB_NOTIFY              0x0001L
#define STY_LB_SORT                0x0002L
#define STY_LB_MULTIPLESEL         0x0008L
#define STY_LB_CHECKBOX            0x1000L
#define STY_LB_USEICON             0x2000L
#define STY_LB_AUTOCHECK           0x4000L
#define STY_LB_AUTOCHECKBOX        0x5000L

#define STY_LB_OWNERDRAWFIXED      0x0010L     /* not supported currently */
#define STY_LB_OWNERDRAWVARIABLE   0x0020L     /* not supported currently */
#define STY_LB_USETABSTOPS         0x0080L     /* not supported currently */
#define STY_LB_MULTICOLUMN         0x0200L     /* not supported currently */

#define STY_LB_WANTKEYBOARDINPUT   0x0400L     /* not intend to support */
#define STY_LB_NOREDRAW            0x0004L     /* not intend to support */
#define STY_LB_HASSTRINGS          0x0040L     /* not intend to support */
#define STY_LB_NOINTEGRALHEIGHT    0x0100L     /* not intend to support */
#define STY_LB_EXTENDEDSEL         0x0800L     /* not intend to support */

#define STY_LB_MANUALPAINT		   0x8000L		// ADDED BY DAVID CHENG ON 2005-06-27
#define STY_LB_NOCHARFIND		   0x10000L		// ADDED BY DAVID CHENG ON 2005-06-27 for close atuo-sel when push a char key
#define STY_LB_NOHSCROLL           0x20000L		//<<<<<< 增加ListBox属性:STY_LB_NOHSCROLL 左右键不许水平滚动 高志伟2005/9/6 >>>>>>

/* Listbox messages */
#define MSG_LB_ADDSTRING            0xF180
#define MSG_LB_INSERTSTRING         0xF181
#define MSG_LB_DELETESTRING         0xF182
#define MSG_LB_SELITEMRANGEEX       0xF183
#define MSG_LB_RESETCONTENT         0xF184
#define MSG_LB_SETSEL               0xF185
#define MSG_LB_SETCURSEL            0xF186
#define MSG_LB_GETSEL               0xF187
#define MSG_LB_GETCURSEL            0xF188
#define MSG_LB_GETTEXT              0xF189
#define MSG_LB_GETTEXTLEN           0xF18A
#define MSG_LB_GETCOUNT             0xF18B
#define MSG_LB_SELECTSTRING         0xF18C
#define MSG_LB_DIR                  0xF18D
#define MSG_LB_GETTOPINDEX          0xF18E
#define MSG_LB_FINDSTRING           0xF18F
#define MSG_LB_GETSELCOUNT          0xF190
#define MSG_LB_GETSELITEMS          0xF191
#define MSG_LB_SETTABSTOPS          0xF192
#define MSG_LB_GETHORIZONTALEXTENT  0xF193
#define MSG_LB_SETHORIZONTALEXTENT  0xF194
#define MSG_LB_SETCOLUMNWIDTH       0xF195
#define MSG_LB_ADDFILE              0xF196
#define MSG_LB_SETTOPINDEX          0xF197
#define MSG_LB_GETITEMRECT          0xF198
#define MSG_LB_GETITEMDATA          0xF199
#define MSG_LB_SETITEMDATA          0xF19A
#define MSG_LB_SELITEMRANGE         0xF19B
#define MSG_LB_SETANCHORINDEX       0xF19C
#define MSG_LB_GETANCHORINDEX       0xF19D
#define MSG_LB_SETCARETINDEX        0xF19E
#define MSG_LB_GETCARETINDEX        0xF19F
#define MSG_LB_SETITEMHEIGHT        0xF1A0
#define MSG_LB_GETITEMHEIGHT        0xF1A1
#define MSG_LB_FINDSTRINGEXACT      0xF1A2
#define MSG_LB_SETLOCALE            0xF1A5
#define MSG_LB_GETLOCALE            0xF1A6
#define MSG_LB_SETCOUNT             0xF1A7
#define MSG_LB_INITSTORAGE          0xF1A8
#define MSG_LB_ITEMFROMPOINT        0xF1A9
#define MSG_LB_SETTEXT              0xF1AA
#define MSG_LB_GETCHECKMARK         0xF1AB
#define MSG_LB_SETCHECKMARK         0xF1AC
#define MSG_LB_GETITEMADDDATA       0xF1AD
#define MSG_LB_SETITEMADDDATA       0xF1AE
#define MSG_LB_MSGMAX               0xF1B0
#define	MSG_LB_SETICON				0xF1B1	// added by david cheng on 2005-07-02
#define MSG_LB_GETITEMINTERVAL		0xF1B2	// sss
#define	MSG_LB_MOVETOLEFT			0xF1B3	// sss  直接左移到最左边
#define	MSG_LB_SETBACKGROUND		0xF1B4	// sss  设置背景图片
/* Listbox Notification Codes */
#define SIG_LB_ERRSPACE            (-2)
#define SIG_LB_SELCHANGE           1
#define SIG_LB_DBLCLK              2
#define SIG_LB_SELCANCEL           3
#define SIG_LB_SETFOCUS            4
#define SIG_LB_KILLFOCUS           5
#define SIG_LB_CLICKCHECKMARK      6
#define SIG_LB_CLICKED             7
#define	SIG_LB_MOVETOLEFT			8
/* Listbox return value */
#define LB_OKAY                 0
#define LB_ERR                  (-1)
#define LB_ERRSPACE             (-2)

#define FLAG_CM_BLANK        0
#define FLAG_CM_CHECKED      1
#define FLAG_CM_PARTCHECKED  2
typedef struct T_GUI_ListBoxItemInfo
{
    T_WORD     InsPos;         /* insert position */
    T_BYTE*    string;         /* item string */
    T_WORD     CMFlag;         /* check mark flag */
    T_GUI_HICON    hIcon;          /* handle of icon */
}T_GUI_ListBoxItemInfo;
typedef T_GUI_ListBoxItemInfo* T_GUI_pListBoxItemInfo;

#endif /* _CTRL_LISTBOX */

/****** Combo Box Control *****************************************************/
#ifdef _CTRL_COMBOBOX

#define CTRL_COMBOBOX       ("combobox")

/* Combo Box styles */
#define STY_CB_SIMPLE              0x0001L
#define STY_CB_DROPDOWN            0x0002L
#define STY_CB_DROPDOWNLIST        0x0003L
#define STY_CB_OWNERDRAWFIXED      0x0010L
#define STY_CB_OWNERDRAWVARIABLE   0x0020L
#define STY_CB_AUTOHSCROLL         0x0040L
#define STY_CB_OEMCONVERT          0x0080L
#define STY_CB_SORT                0x0100L
#define STY_CB_HASSTRINGS          0x0200L
#define STY_CB_NOINTEGRALHEIGHT    0x0400L
#define STY_CB_DISABLENOSCROLL     0x0800L
#define STY_CB_UPPERCASE           0x2000L
#define STY_CB_LOWERCASE           0x4000L
#define STY_CB_READONLY		       0x8000L

/* Combo Box messages */
#define MSG_CB_GETEDITSEL               0xF140
#define MSG_CB_LIMITTEXT                0xF141
#define MSG_CB_SETEDITSEL               0xF142
#define MSG_CB_ADDSTRING                0xF143
#define MSG_CB_DELETESTRING             0xF144
#define MSG_CB_DIR                      0xF145
#define MSG_CB_GETCOUNT                 0xF146
#define MSG_CB_GETCURSEL                0xF147
#define MSG_CB_GETLBTEXT                0xF148
#define MSG_CB_GETLBTEXTLEN             0xF149
#define MSG_CB_INSERTSTRING             0xF14A
#define MSG_CB_RESETCONTENT             0xF14B
#define MSG_CB_FINDSTRING               0xF14C
#define MSG_CB_SELECTSTRING             0xF14D
#define MSG_CB_SETCURSEL                0xF14E
#define MSG_CB_SHOWDROPDOWN             0xF14F
#define MSG_CB_GETITEMDATA              0xF150
#define MSG_CB_SETITEMDATA              0xF151
#define MSG_CB_GETDROPPEDCONTROLRECT    0xF152
#define MSG_CB_SETITEMHEIGHT            0xF153
#define MSG_CB_GETITEMHEIGHT            0xF154
#define MSG_CB_SETEXTENDEDUI            0xF155
#define MSG_CB_GETEXTENDEDUI            0xF156
#define MSG_CB_GETDROPPEDSTATE          0xF157
#define MSG_CB_FINDSTRINGEXACT          0xF158
#define MSG_CB_SETLOCALE                0xF159
#define MSG_CB_GETLOCALE                0xF15A
#define MSG_CB_GETTOPINDEX              0xF15b
#define MSG_CB_SETTOPINDEX              0xF15c
#define MSG_CB_GETHORIZONTALEXTENT      0xF15d
#define MSG_CB_SETHORIZONTALEXTENT      0xF15e
#define MSG_CB_GETDROPPEDWIDTH          0xF15f
#define MSG_CB_SETDROPPEDWIDTH          0xF160
#define MSG_CB_INITSTORAGE              0xF161
#define MSG_CB_MSGMAX                   0xF162

/* Combo Box return value */
#define CB_OKAY                 0
#define CB_ERR                  (-1)
#define CB_ERRSPACE             (-2)

/* Combo Box Notification Codes */
#define SIG_CB_ERRSPACE            (-1)
#define SIG_CB_SELCHANGE           1
#define SIG_CB_DBLCLK              2
#define SIG_CB_SETFOCUS            3
#define SIG_CB_KILLFOCUS           4
#define SIG_CB_EDITCHANGE          5
#define SIG_CB_EDITUPDATE          6
#define SIG_CB_DROPDOWN            7
#define SIG_CB_CLOSEUP             8
#define SIG_CB_SELENDOK            9
#define SIG_CB_SELENDCANCEL        10
#define SIG_CB_EDITMAXTEXT         11

#endif /* _CTRL_COMBOBOX */

/************************** Tool Bar control **********************************/
#ifdef _CTRL_TOOLBAR

#define CTRL_TOOLBAR        ("toolbar")

/* Tool bar styles */
#define STY_TB_BMP_16X16           0x0000
#define STY_TB_BMP_32X32           0x0001
#define STY_TB_BMP_CUSTOM          0x0002
#define STY_TB_USEBKBMP            0x0004

/* Tool bar messages */
#define MSG_TB_ADDITEM             0xFE00
#define MSG_TB_ENABLE              0xFE01
#define MSG_TB_DISABLE             0xFE02

#define TYPE_BARITEM            1
#define TYPE_BMPITEM            2
#define TYPE_TEXTITEM           3

typedef struct T_GUI_ToolBarItemInfo
{
    T_WORD        InsPos;
    T_WORD        id;
    T_WORD        ItemType;
    T_GUI_pBitmap     Bmp;
    T_CONST T_BYTE* ItemHint;
    T_CONST T_BYTE* Caption;
    T_UWORD       dwAddData;
} T_GUI_ToolBarItemInfo;
typedef struct T_GUI_ToolBarItemInfo* T_GUI_pToolBarItemInfo;

#define TB_OKAY                  0
#define TB_ERR                   (-1)
#define TB_ERRSPACE         (-2)

#endif /* _CTRL_TOOLBAR */


/****** TreeView Control *************************************************/
#ifdef _CTRL_TREEVIEW

#define CTRL_TREEVIEW           ("treeview")

/* TreeViewItem flags */
#define FLAG_TVI_ROOT				0x0001L
#define FLAG_TVI_HASCHILD			0x0002L
#define FLAG_TVI_FOLD				0x0004L
#define FLAG_TVI_SELECTED			0x0008L

/* TreeView styles */
#define STY_TV_NOTIFY				0x0001L
#define STY_TV_WITHICON			0x0002L
#define STY_TV_ICONFORSELECT		0x0004L
#define STY_TV_FOCUS				0x0008L
#define STY_TV_SORT				0x0010L

/* TreeView messages */
#define MSG_TV_ADDITEM				0xF110
#define MSG_TV_INSERTITEM			0xF111
#define MSG_TV_GETROOT				0xF112
#define MSG_TV_DELTREE				0xF113
#define MSG_TV_FINDITEM			0xF114
#define MSG_TV_GETSELITEM			0xF115
#define MSG_TV_CHANGESELTEXT		0xF116
#define MSG_TV_IDFINDING            0xF117  /* find item by id.   Added in 12.10 by PW */

/* TreeView notification code */
#define TVN_SELCHANGE			1
#define TVN_DELETEITEM		2
#define TVN_ITEMEXPANDED	3
#define TVN_SELCANCEL           4
#define TVN_SETFOCUS            5
#define TVN_KILLFOCUS           6
#define TVN_CLICKED             7

typedef struct T_GUI_TVItemInfo
{
	T_BYTE* text;    /* item's string */
	T_UWORD  id;    /* item's id .    Added in 12.10 by PW. */
	T_UWORD dwflags;
	T_GUI_HICON hIconFold;
	T_GUI_HICON hIconUnfold;
}T_GUI_TVItemInfo ;
typedef T_GUI_TVItemInfo* T_GUI_pTVItemInfo;


typedef struct T_GUI_TVItem
{
	T_BYTE* text;
	T_UWORD  id;   /* item's id . Added in 12.10 by PW .*/
	T_UWORD	dwFlags;
	T_GUI_HICON 	IconFold;
	T_GUI_HICON 	IconUnfold;
	struct T_GUI_TVItem* next;
	struct T_GUI_TVItem* child;
}T_GUI_TVItem;
typedef T_GUI_TVItem* T_GUI_pTVItem;

#define TV_OKAY              0
#define TV_ERR              (-1)
#define TV_ERRSPACE         (-2)

#endif /* _CTRL_TREEVIEW */

/******** GIF Control *********************************/
/* added by qq for gif display 2002.10.11 */
#ifdef _CTRL_GIFCTRL

#define CTRL_GIFCTRL           ("gifctrl")

/* gif control styles */
#define STY_GIFCTRL_GIFMEMORY			0x0001L
#define STY_GIFCTRL_GIFFILE				0x0002L
#define STY_GIFCTRL_TYPEMASK			0x000FL

typedef struct T_GUI_GIFCTRLDATA
{
	T_CONST T_UBYTE* gifptr;	/* gif bitmap pointer (array supported) */
	T_UBYTE *spNameFile;	/* file name */

	T_WORD TimerID;
	T_WORD speed;	/* not supported */

}T_GUI_GIFCTRLDATA;
typedef T_GUI_GIFCTRLDATA* T_GUI_pGIFCTRLDATA;

#endif /* _CTRL_GIFCTRL */


#ifdef __cplusplus
}
#endif  /* __cplusplus */

#endif /* _GUICONTROL_H	*/

