/* $id:guiGdi.h  V1.0 2001/10/10 */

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
 *  FILE: guiGdi.h
 *
 *  MODULE: System predefined data types
 *
 *  PURPOSE: Define some system level data types and some key macros
 *
 *  AUTHOR(S):Chen Hong
 *
 *  GROUP:GUI_GROUP
 *
 *  DATE CREATED:2001/10/17
 *
 *  REFERENCE DOCUMENT ID:
 *
 *  MODIFICATIONS:
 *  Date          user Name       Description
 *  2001/10/17    Chen Hong       Create this file
 *********************************************************************************/

#ifndef _GUIGDI_H
#define _GUIGDI_H

#ifdef __cplusplus

extern "C" {

#endif  /* __cplusplus */


/* expanded bitmap struct */
typedef struct T_GUI_Bitmap
{
    T_WORD     wType;
    T_WORD     wWidth;
    T_WORD     wHeight;
    T_WORD     wWidthBytes;
    T_UBYTE    ubPlanes;
    T_UBYTE    ubBitsPixel;
    T_VOID*    vpBits;
    T_UWORD    uwTransparent;
} T_GUI_Bitmap;
typedef  T_GUI_Bitmap*  T_GUI_pBitmap;

/* buffer for image file */
typedef struct T_GUI_BmpBuffer
{
	T_UBYTE *pArray;
	T_UWORD ImageSize;
}T_GUI_BmpBuffer;
typedef T_GUI_BmpBuffer* T_GUI_pBmpBuffer;

/*************************** Block data heap operations ***********************/
typedef struct T_GUI_BlockHeap
{
    T_GUI_SIZE          bd_size;
    T_GUI_SIZE          heap_size;
    T_WORD            free;
    void *           heap;
} T_GUI_BlockHeap;
typedef T_GUI_BlockHeap * T_GUI_pBlockHeap;

#define fnGUI_InitBlockDataHeap (*tpDL_GUITable->InitBlockDataHeap)
#define fnGUI_BlockDataAlloc (*tpDL_GUITable->BlockDataAlloc)
#define fnGUI_BlockDataFree (*tpDL_GUITable->BlockDataFree)
#define fnGUI_DestroyBlockDataHeap (*tpDL_GUITable->DestroyBlockDataHeap)


/******************************** Region Support ****************************/
/* Clip Rect */
typedef struct T_GUI_ClipRect
{
    T_GUI_Rect rc;
    struct T_GUI_ClipRect* next;
}T_GUI_ClipRect;
typedef T_GUI_ClipRect* T_GUI_pClipRect;
/* Clip Region */
typedef struct T_GUI_ClipRgn
{
   T_GUI_Rect            RcBound;     /* bound rect of clip region */
   T_GUI_pClipRect       head;        /* clip rect list head */
   T_GUI_pClipRect       tail;        /* clip rect list tail */
   T_GUI_pBlockHeap      heap;        /* heap of clip rect */
} T_GUI_ClipRgn;
typedef T_GUI_ClipRgn* T_GUI_pClipRgn;

#define fnGUI_InitFreeClipRectList(heap, size)   fnGUI_InitBlockDataHeap (heap, sizeof (T_GUI_ClipRect), size)
#define fnGUI_ClipRectAlloc(heap)    fnGUI_BlockDataAlloc (heap)
#define fnGUI_FreeClipRect(heap, cr)   fnGUI_BlockDataFree (heap, cr);
#define fnGUI_DestroyFreeClipRectList(heap)   fnGUI_DestroyBlockDataHeap (heap);

#define fnGUI_InitClipRgn (*tpDL_GUITable->InitClipRgn)

#define fnGUI_ClipRgnCopy (*tpDL_GUITable->ClipRgnCopy)
#define fnGUI_ClipRgnIntersect (*tpDL_GUITable->ClipRgnIntersect)

#define fnGUI_GetClipRgnBoundRect (*tpDL_GUITable->GetClipRgnBoundRect)
#define fnGUI_SetClipRgn  (*tpDL_GUITable->SetClipRgn)
#define fnGUI_IsEmptyClipRgn  (*tpDL_GUITable->IsEmptyClipRgn)
#define fnGUI_EmptyClipRgn  (*tpDL_GUITable->EmptyClipRgn)
#define fnGUI_AddClipRect  (*tpDL_GUITable->AddClipRect)
#define fnGUI_IntersectClipRect (*tpDL_GUITable->IntersectClipRect)
#define fnGUI_SubtractClipRect  (*tpDL_GUITable->SubtractClipRect)


/************************* Font-related structures  ************************/
#define LEN_FONT_NAME               15
#define LEN_DEVFONT_NAME            79

#define FONT_WEIGHT_NIL             '\0'
#define FONT_WEIGHT_ALL             '*'
#define FONT_WEIGHT_BLACK           'c'
#define FONT_WEIGHT_BOLD            'b'
#define FONT_WEIGHT_BOOK            'k'
#define FONT_WEIGHT_DEMIBOLD        'd'
#define FONT_WEIGHT_LIGHT           'l'
#define FONT_WEIGHT_MEDIUM          'm'
#define FONT_WEIGHT_REGULAR         'r'

#define FS_WEIGHT_MASK              0x000000FF
#define FS_WEIGHT_BLACK             0x00000001
#define FS_WEIGHT_BOLD              0x00000002
#define FS_WEIGHT_BOOK              0x00000004
#define FS_WEIGHT_DEMIBOLD          0x00000006 /* BOOK | BOLD */
#define FS_WEIGHT_LIGHT             0x00000010
#define FS_WEIGHT_MEDIUM            0x00000020
#define FS_WEIGHT_REGULAR           0x00000000

#define FONT_SLANT_NIL              '\0'
#define FONT_SLANT_ALL              '*'
#define FONT_SLANT_ITALIC           'i'
#define FONT_SLANT_OBLIQUE          'o'
#define FONT_SLANT_ROMAN            'r'

#define FS_SLANT_MASK               0x00000F00
#define FS_SLANT_ITALIC             0x00000100
#define FS_SLANT_OBLIQUE            0x00000200
#define FS_SLANT_ROMAN              0x00000000

#define FONT_SETWIDTH_NIL           '\0'
#define FONT_SETWIDTH_ALL           '*'
#define FONT_SETWIDTH_BOLD          'b'
#define FONT_SETWIDTH_CONDENSED     'c'
#define FONT_SETWIDTH_SEMICONDENSED 's'
#define FONT_SETWIDTH_NORMAL        'n'

#define FS_SETWIDTH_MASK            0x0000F000
#define FS_SETWIDTH_BOLD            0x00001000
#define FS_SETWIDTH_CONDENSED       0x00002000
#define FS_SETWIDTH_SEMICONDENSED   0x00004000
#define FS_SETWIDTH_NORMAL          0x00000000

#define FONT_SPACING_NIL            '\0'
#define FONT_SPACING_ALL            '*'
#define FONT_SPACING_MONOSPACING    'm'
#define FONT_SPACING_PROPORTIONAL   'p'
#define FONT_SPACING_CHARCELL       'c'

#define FS_SPACING_MASK             0x000F0000
#define FS_SPACING_MONOSPACING      0x00010000
#define FS_SPACING_PROPORTIONAL     0x00020000
#define FS_SPACING_CHARCELL         0x00000000

#define FONT_UNDERLINE_NIL          '\0'
#define FONT_UNDERLINE_ALL          '*'
#define FONT_UNDERLINE_LINE         'u'
#define FONT_UNDERLINE_NONE         'n'

#define FS_UNDERLINE_MASK           0x00F00000
#define FS_UNDERLINE_LINE           0x00100000
#define FS_UNDERLINE_NONE           0x00000000

#define FONT_STRUCKOUT_NIL          '\0'
#define FONT_STRUCKOUT_ALL          '*'
#define FONT_STRUCKOUT_LINE         's'
#define FONT_STRUCKOUT_NONE         'n'

#define FS_STRUCKOUT_MASK           0x0F000000
#define FS_STRUCKOUT_LINE           0x01000000
#define FS_STRUCKOUT_NONE           0x00000000

#define FONT_TYPE_NAME_BITMAP_RAW   "rbf"
#define FONT_TYPE_NAME_BITMAP_VAR   "vbf"
#define FONT_TYPE_NAME_SCALE_TTF    "ttf"
#define FONT_TYPE_NAME_SCALE_T1F    "t1f"
#define FONT_TYPE_NAME_ALL          "all"

#define FONT_TYPE_BITMAP_RAW        0x0001
#define FONT_TYPE_BITMAP_VAR        0x0002
#define FONT_TYPE_SCALE_TTF         0x0010
#define FONT_TYPE_SCALE_T1F         0x0010
#define FONT_TYPE_ALL               0xFFFF

#define FONT_CHARSET_ISO8859_1      "ISO8859-1"
#define FONT_CHARSET_ISO8859_2      "ISO8859-2"
#define FONT_CHARSET_ISO8859_3      "ISO8859-3"
#define FONT_CHARSET_ISO8859_4      "ISO8859-4"
#define FONT_CHARSET_ISO8859_5      "ISO8859-5"
#define FONT_CHARSET_ISO8859_6      "ISO8859-6"
#define FONT_CHARSET_ISO8859_7      "ISO8859-7"
#define FONT_CHARSET_ISO8859_8      "ISO8859-8"
#define FONT_CHARSET_ISO8859_9      "ISO8859-9"
#define FONT_CHARSET_ISO8859_10     "ISO8859-10"
#define FONT_CHARSET_ISO8859_11     "ISO8859-11"
#define FONT_CHARSET_ISO8859_12     "ISO8859-12"
#define FONT_CHARSET_ISO8859_13     "ISO8859-13"
#define FONT_CHARSET_ISO8859_14     "ISO8859-14"
#define FONT_CHARSET_ISO8859_15     "ISO8859-15"
#define FONT_CHARSET_GB2312_1980_0  "GB2312.1980-0"
#define FONT_CHARSET_GB18030        "GB18030"
#define FONT_CHARSET_BIG5           "BIG5"
#define FONT_CHARSET_EUCKR          "EUCKR"
#define FONT_CHARSET_UJIS           "UJIS"

//<<<<<< 高志伟 同步  2005/7/4
#define FONT_CHARSET_GB2312	    "GB2312"
#define FONT_CHARSET_SJIS	     "SJIS"
#define FONT_GBK		"GBK"
//>>>>>> 高志伟 同步  2005/7/4

#define FONT_MAX_SIZE               256
#define FONT_MIN_SIZE               4

struct T_GUI_DevFont;
typedef struct T_GUI_DevFont T_GUI_DevFont;

typedef struct T_GUI_LogFont {
    T_BYTE type [LEN_FONT_NAME + 1];
    T_BYTE family [LEN_FONT_NAME + 1];
    T_BYTE charset [LEN_FONT_NAME + 1];
    T_DWORD style;
    T_WORD size;
    T_WORD rotation;
    T_GUI_DevFont* sbc_devfont;
    T_GUI_DevFont* mbc_devfont;
} T_GUI_LogFont;
typedef T_GUI_LogFont*   T_GUI_pLogFont;

#define MAX_LEN_MCHAR               4
typedef struct T_GUI_WordInfo
{
    T_WORD len;
    T_UBYTE delimiter;
    T_WORD nr_delimiters;
} T_GUI_WordInfo;

typedef struct T_GUI_CharsetOps
{
    T_WORD nr_chars;
    T_WORD bytes_per_char;
    T_WORD bytes_maxlen_char;
    T_CONST T_BYTE* name;
    T_BYTE def_char [MAX_LEN_MCHAR];

    T_WORD (*len_first_char) (T_CONST T_UBYTE* mstr, T_WORD mstrlen);
    T_WORD (*char_offset) (T_CONST T_UBYTE* mchar);

    T_WORD (*nr_chars_in_str) (T_CONST T_UBYTE* mstr, T_WORD mstrlen);

    T_BOOL (*is_this_charset) (T_CONST T_UBYTE* charset);

    T_WORD (*len_first_substr) (T_CONST T_UBYTE* mstr, T_WORD mstrlen);
    T_CONST T_UBYTE* (*get_next_word) (T_CONST T_UBYTE* mstr,
                T_WORD strlen, T_GUI_WordInfo* word_info);

    T_WORD (*pos_first_char) (T_CONST T_UBYTE* mstr, T_WORD mstrlen);

} T_GUI_CharsetOps;

typedef struct T_GUI_FontOps
{
    T_WORD (*get_char_width) (T_GUI_LogFont* logfont, T_GUI_DevFont* devfont,
            T_CONST T_UBYTE* mchar, T_WORD len);
    T_WORD (*get_str_width) (T_GUI_LogFont* logfont, T_GUI_DevFont* devfont,
            T_CONST T_UBYTE* mstr, T_WORD n, T_WORD cExtra);
    T_WORD (*get_ave_width) (T_GUI_LogFont* logfont, T_GUI_DevFont* devfont);
    T_WORD (*get_max_width) (T_GUI_LogFont* logfont, T_GUI_DevFont* devfont);
    T_WORD (*get_font_height) (T_GUI_LogFont* logfont, T_GUI_DevFont* devfont);
    T_WORD (*get_font_size) (T_GUI_LogFont* logfont, T_GUI_DevFont* devfont, T_WORD expect);
    T_WORD (*get_font_ascent) (T_GUI_LogFont* logfont, T_GUI_DevFont* devfont);
    T_WORD (*get_font_descent) (T_GUI_LogFont* logfont, T_GUI_DevFont* devfont);

    T_GUI_SIZE (*char_bitmap_size) (T_GUI_LogFont* logfont, T_GUI_DevFont* devfont,
            T_CONST T_UBYTE* mchar, T_WORD len);
    T_GUI_SIZE (*max_bitmap_size) (T_GUI_LogFont* logfont, T_GUI_DevFont* devfont);
    T_CONST T_VOID* (*get_char_bitmap) (T_GUI_LogFont* logfont, T_GUI_DevFont* devfont,
            T_CONST T_UBYTE* mchar, T_WORD len);

    T_CONST T_VOID* (*get_char_pixmap) (T_GUI_LogFont* logfont, T_GUI_DevFont* devfont,
            T_CONST T_UBYTE* mchar, T_WORD len, T_WORD* pitch);
         /* Can be NULL */

    T_VOID (*start_str_output) (T_GUI_LogFont* logfont, T_GUI_DevFont* devfont);
         /* Can be NULL */
    T_WORD (*get_char_bbox) (T_GUI_LogFont* logfont, T_GUI_DevFont* devfont,
            T_CONST T_UBYTE* mchar, T_WORD len,
            T_WORD* px, T_WORD* py, T_WORD* pwidth, T_WORD* pheight);
         /* Can be NULL */
    T_VOID (*get_char_advance) (T_GUI_LogFont* logfont, T_GUI_DevFont* devfont,
            T_WORD* px, T_WORD* py);
         /* Can be NULL */

    T_GUI_DevFont* (*new_instance) (T_GUI_LogFont* logfont, T_GUI_DevFont* devfont,
            T_BOOL need_sbc_font);
         /* Can be NULL */
    T_VOID (*delete_instance) (T_GUI_DevFont* devfont);
         /* Can be NULL */
} T_GUI_FontOps;

struct T_GUI_DevFont
{
    T_BYTE             name [LEN_DEVFONT_NAME + 1];
    T_DWORD            style;
    T_GUI_FontOps*         font_ops;
    T_GUI_CharsetOps*      charset_ops;
    struct T_GUI_DevFont* sbc_next;
    struct T_GUI_DevFont* mbc_next;
    T_VOID*            data;
};

#define fnGUI_SBC_DEVFONT_INFO(logfont) (logfont.sbc_devfont)
#define fnGUI_MBC_DEVFONT_INFO(logfont) (logfont.mbc_devfont)

#define fnGUI_SBC_DEVFONT_INFO_P(logfont) (logfont->sbc_devfont)
#define fnGUI_MBC_DEVFONT_INFO_P(logfont) (logfont->mbc_devfont)



/****** Color support *******************************************************/
/* System pixel definition */
#define fnGUI_GetSysPixelIndex  (*tpDL_GUITable->GetSysPixelIndex)

#define PIXEL_INVALID       -1
#define PIXEL_TRANSPARENT   fnGUI_GetSysPixelIndex(0)
#define PIXEL_DARKBLUE      fnGUI_GetSysPixelIndex(1)
#define PIXEL_DARKGREEN     fnGUI_GetSysPixelIndex(2)
#define PIXEL_DARKCYAN      fnGUI_GetSysPixelIndex(3)
#define PIXEL_DARKRED       fnGUI_GetSysPixelIndex(4)
#define PIXEL_DARKMAGENTA   fnGUI_GetSysPixelIndex(5)
#define PIXEL_DARKYELLOW    fnGUI_GetSysPixelIndex(6)
#define PIXEL_DARKGRAY      fnGUI_GetSysPixelIndex(7)
#define PIXEL_LIGHTGRAY     fnGUI_GetSysPixelIndex(8)
#define PIXEL_BLUE          fnGUI_GetSysPixelIndex(9)
#define PIXEL_GREEN         fnGUI_GetSysPixelIndex(10)
#define PIXEL_CYAN          fnGUI_GetSysPixelIndex(11)
#define PIXEL_RED           fnGUI_GetSysPixelIndex(12)
#define PIXEL_MAGENTA       fnGUI_GetSysPixelIndex(13)
#define PIXEL_YELLOW        fnGUI_GetSysPixelIndex(14)
#define PIXEL_LIGHTWHITE    fnGUI_GetSysPixelIndex(15)
#define PIXEL_BLACK         fnGUI_GetSysPixelIndex(16)
/* Compatiblity definitions */
#define COLOR_INVALID       PIXEL_INVALID
#define COLOR_TRANSPARENT   PIXEL_TRANSPARENT
#define COLOR_DARKRED       PIXEL_DARKRED
#define COLOR_DARKGREEN     PIXEL_DARKGREEN
#define COLOR_DARKYELLOW    PIXEL_DARKYELLOW
#define COLOR_DARKBLUE      PIXEL_DARKBULE
#define COLOR_DARKMAGENTA   PIXEL_DARKMAGENTA
#define COLOR_DARKCYAN      PIXEL_DARKCYAN
#define COLOR_LIGHTGRAY     PIXEL_LIGHTGRAY
#define COLOR_DARKGRAY      PIXEL_DARKGRAY
#define COLOR_RED           PIXEL_RED
#define COLOR_GREEN         PIXEL_GREEN
#define COLOR_YELLOW        PIXEL_YELLOW
#define COLOR_BLUE          PIXEL_BLUE
#define COLOR_MAGENTA       PIXEL_MAGENTA
#define COLOR_CYAN          PIXEL_CYAN
#define COLOR_LIGHTWHITE    PIXEL_LIGHTWHITE
#define COLOR_BLACK         PIXEL_BLACK

#define SCREENHDC           0
#define HDC_SCREEN          SCREENHDC
#define HDC_INVALID         0

#define GDCAP_COLORNUM      0
#define GDCAP_HPIXEL        1
#define GDCAP_VPIXEL        2
#define GDCAP_MAXX          3
#define GDCAP_MAXY          4
#define GDCAP_DEPTH         5
#define GDCAP_BPP           6



/****** DC support *******************************************************/
#define fnGUI_GetGDCapability  (*tpDL_GUITable->GetGDCapability)
#define fnGUI_GetDC  (*tpDL_GUITable->GetDC)
#define fnGUI_GetClientDC  (*tpDL_GUITable->GetClientDC)
#define fnGUI_ReleaseDC  (*tpDL_GUITable->ReleaseDC)
#define fnGUI_CreateCompatibleDC (*tpDL_GUITable->CreateCompatibleDC)
#define fnGUI_DeleteCompatibleDC  (*tpDL_GUITable->DeleteCompatibleDC)
#define fnGUI_CreatePrivateDC  (*tpDL_GUITable->CreatePrivateDC)
#define fnGUI_CreatePrivateClientDC  (*tpDL_GUITable->CreatePrivateClientDC)
#define fnGUI_GetPrivateClientDC  (*tpDL_GUITable->GetPrivateClientDC)
#define fnGUI_DeletePrivateDC  (*tpDL_GUITable->DeletePrivateDC)




/****** General drawing attributes support *******************************************************/
#define BM_TRANSPARENT        1
#define BM_OPAQUE             0
#define fnGUI_GetBkColor (*tpDL_GUITable->GetBkColor)
#define fnGUI_GetBkMode  (*tpDL_GUITable->GetBkMode)
#define fnGUI_GetTextColor  (*tpDL_GUITable->GetTextColor)
#define fnGUI_SetBkColor  (*tpDL_GUITable->SetBkColor)
#define fnGUI_SetBkMode  (*tpDL_GUITable->SetBkMode)
#define fnGUI_SetTextColor  (*tpDL_GUITable->SetTextColor)
#define fnGUI_GetTabStop  (*tpDL_GUITable->GetTabStop)
#define fnGUI_SetTabStop  (*tpDL_GUITable->SetTabStop)
/* Pen and brush support */
#define PT_SOLID    0
#define BT_SOLID    0
#define fnGUI_GetPenColor  (*tpDL_GUITable->GetPenColor)
#define fnGUI_GetBrushColor  (*tpDL_GUITable->GetBrushColor)
#define fnGUI_GetPenType  (*tpDL_GUITable->GetPenType)
#define fnGUI_GetBrushType  (*tpDL_GUITable->GetBrushType)
#define fnGUI_SetPenColor  (*tpDL_GUITable->SetPenColor)
#define fnGUI_SetBrushColor  (*tpDL_GUITable->SetBrushColor)
#define fnGUI_SetPenType  (*tpDL_GUITable->SetPenType)
#define fnGUI_SetBrushType  (*tpDL_GUITable->SetBrushType)



/****** General drawing support *******************************************************/
#define fnGUI_SetPixel  (*tpDL_GUITable->SetPixel)
#define fnGUI_SetPixelRGB  (*tpDL_GUITable->SetPixelRGB)
#define fnGUI_GetPixel  (*tpDL_GUITable->GetPixel)
#define fnGUI_GetPixelRGB  (*tpDL_GUITable->GetPixelRGB)
#define fnGUI_RGB2Pixel  (*tpDL_GUITable->RGB2Pixel)

#define fnGUI_RGB2Index fnGUI_RGB2Pixel
#define fnGUI_LineTo  (*tpDL_GUITable->LineTo)
#define fnGUI_MoveTo  (*tpDL_GUITable->MoveTo)
#define fnGUI_Polyline  (*tpDL_GUITable->Polyline)
#define fnGUI_Circle  (*tpDL_GUITable->Circle)
#define fnGUI_Rectangle  (*tpDL_GUITable->Rectangle)

#if 0
	#define fnGUI_Ellipse  (*tpDL_GUITable->Ellipse)
	#define fnGUI_Arc  (*tpDL_GUITable->Arc)
#else
	#define fnGUI_Ellipse  (*tpDL_GUITable->Ellipse)
	#define fnGUI_Arc  (*tpDL_GUITable->Arc)
	#define fnGUI_DrawRoundRect  (*tpDL_GUITable->DrawRoundRect)
#endif

#define fnGUI_FocusRect  (*tpDL_GUITable->FocusRect)




/****** mapping support *****************************************************************/
#define MM_TEXT               0
#define MM_ANISOTROPIC        1
#define fnGUI_GetMapMode  (*tpDL_GUITable->GetMapMode)
#define fnGUI_GetViewportExt (*tpDL_GUITable->GetViewportExt)
#define fnGUI_GetViewportOrg  (*tpDL_GUITable->GetViewportOrg)
#define fnGUI_GetWindowExt  (*tpDL_GUITable->GetWindowExt)
#define fnGUI_GetWindowOrg  (*tpDL_GUITable->GetWindowOrg)
#define fnGUI_SetMapMode  (*tpDL_GUITable->SetMapMode)
#define fnGUI_SetViewportExt  (*tpDL_GUITable->SetViewportExt)
#define fnGUI_SetViewportOrg  (*tpDL_GUITable->SetViewportOrg)
#define fnGUI_SetWindowExt  (*tpDL_GUITable->SetWindowExt)
#define fnGUI_SetWindowOrg  (*tpDL_GUITable->SetWindowOrg)



/****** Coordinate system transfer support *******************************************************/
#define fnGUI_SPtoLP  (*tpDL_GUITable->SPtoLP)
#define fnGUI_LPtoSP  (*tpDL_GUITable->LPtoSP)
#define fnGUI_DPtoLP  (*tpDL_GUITable->DPtoLP)
#define fnGUI_LPtoDP  (*tpDL_GUITable->LPtoDP)



/****** Clipping support *******************************************************/
#define fnGUI_ExcludeClipRect  (*tpDL_GUITable->ExcludeClipRect)

#define fnGUI_IncludeClipRect  (*tpDL_GUITable->IncludeClipRect)

#define fnGUI_ClipRectIntersect  (*tpDL_GUITable->ClipRectIntersect)
#define fnGUI_SelectClipRect  (*tpDL_GUITable->SelectClipRect)
#define fnGUI_SelectClipRegion  (*tpDL_GUITable->SelectClipRegion)
#define fnGUI_GetBoundsRect  (*tpDL_GUITable->GetBoundsRect)
#define fnGUI_PtVisible  (*tpDL_GUITable->PtVisible)
#define fnGUI_RectVisible  (*tpDL_GUITable->RectVisible)



/****** bitmap support *******************************************************/
#define fnGUI_SaveScreenBox  (*tpDL_GUITable->SaveScreenBox)
#define fnGUI_SaveCoveredScreenBox  (*tpDL_GUITable->SaveCoveredScreenBox)
#define fnGUI_PutSavedBoxOnScreen  (*tpDL_GUITable->PutSavedBoxOnScreen)
#define fnGUI_PutSavedBoxOnDC  (*tpDL_GUITable->PutSavedBoxOnDC)

#define fnGUI_DrawHVDotLine  (*tpDL_GUITable->DrawHVDotLine)

#define fnGUI_DrawHDotLine(hdc, x, y, w) fnGUI_DrawHVDotLine (hdc, x, y, w, TRUE);
#define fnGUI_DrawVDotLine(hdc, x, y, h) fnGUI_DrawHVDotLine (hdc, x, y, h, FALSE);

#define fnGUI_FillBox  (*tpDL_GUITable->FillBox)
#define fnGUI_FillBoxWithBitmap  (*tpDL_GUITable->FillBoxWithBitmap)

#define fnGUI_FillBoxWithBitmapPart  (*tpDL_GUITable->FillBoxWithBitmapPart)

#define fnGUI_BitBlt  (*tpDL_GUITable->BitBlt)


#define fnGUI_StretchBlt (*tpDL_GUITable->StretchBlt)



/****** icon support *******************************************************/
#define HICON_INVALID 0
#ifdef GUI_FILESUPPORT
	#define fnGUI_LoadIconFromFile  (*tpDL_GUITable->LoadIconFromFile)
#endif
#ifdef GUI_MEMORYSUPPORT
	#define fnGUI_LoadIconFromMemory  (*tpDL_GUITable->LoadIconFromMemory)
#endif

#define fnGUI_CreateIcon  (*tpDL_GUITable->CreateIcon)

#define fnGUI_DestroyIcon  (*tpDL_GUITable->DestroyIcon)
#define fnGUI_DrawIcon  (*tpDL_GUITable->DrawIcon)

typedef struct T_GUI_Icon {
    T_WORD wWidth;
    T_WORD wHeight;
    T_VOID* vAndBits;
    T_VOID* vXorBits;
}T_GUI_Icon;
typedef T_GUI_Icon* T_GUI_pIcon;


/****** Rectangle support *******************************************************/
#define fnGUI_SetRect (*tpDL_GUITable->SetRect)
#define fnGUI_SetRectEmpty  (*tpDL_GUITable->SetRectEmpty)
#define fnGUI_CopyRect  (*tpDL_GUITable->CopyRect)
#define fnGUI_IsRectEmpty  (*tpDL_GUITable->IsRectEmpty)
#define fnGUI_EqualRect  (*tpDL_GUITable->EqualRect)
#define fnGUI_NormalizeRect  (*tpDL_GUITable->NormalizeRect)
#define fnGUI_IntersectRect  (*tpDL_GUITable->IntersectRect)
#define fnGUI_IsCovered  (*tpDL_GUITable->IsCovered)
#define fnGUI_DoesIntersect  (*tpDL_GUITable->DoesIntersect)
#define fnGUI_UnionRect  (*tpDL_GUITable->UnionRect)
#define fnGUI_GetBoundRect  (*tpDL_GUITable->GetBoundRect)
#define fnGUI_SubtractRect  (*tpDL_GUITable->SubtractRect)
#define fnGUI_OffsetRect  (*tpDL_GUITable->OffsetRect)
#define fnGUI_InflateRect  (*tpDL_GUITable->InflateRect)
#define fnGUI_InflateRectToPt  (*tpDL_GUITable->InflateRectToPt)
#define fnGUI_PtInRect (*tpDL_GUITable->PtInRect)

#define T_RECTWP(prc)  (prc->right - prc->left)
#define T_RECTHP(prc)  (prc->bottom - prc->top)
#define T_RECTW(rc)    (rc.right - rc.left)
#define T_RECTH(rc)    (rc.bottom - rc.top)



/****** System font support *******************************************************/
#define fnGUI_SetSysType  (*tpDL_GUITable->SetSysType)  /* add 2002.02.01 */
#define fnGUI_GetSysCharset (*tpDL_GUITable->GetSysCharset)
#define fnGUI_DoesSupportCharset  (*tpDL_GUITable->DoesSupportCharset)
#define fnGUI_SetSysCharset  (*tpDL_GUITable->SetSysCharset)
#define fnGUI_GetSysCharWidth  (*tpDL_GUITable->GetSysCharWidth)
#define fnGUI_GetSysCCharWidth  (*tpDL_GUITable->GetSysCCharWidth)
#define fnGUI_GetSysCharHeight  (*tpDL_GUITable->GetSysCharHeight)
#define fnGUI_GetSysTabbedTextExtent  (*tpDL_GUITable->GetSysTabbedTextExtent)

/* Compatiblity definitions */
#define fnGUI_GetCharWidth fnGUI_GetSysCharWidth
#define fnGUI_GetCCharWidth fnGUI_GetSysCCharWidth
#define fnGUI_GetCharHeight fnGUI_GetSysCharHeight
/* Font support */
#define INV_LOGFONT     0
#define fnGUI_CreateLogFont  (*tpDL_GUITable->CreateLogFont)



#define fnGUI_CreateLogFontIndirect  (*tpDL_GUITable->CreateLogFontIndirect)
#define fnGUI_DestroyLogFont  (*tpDL_GUITable->DestroyLogFont)
#define fnGUI_GetLogFontInfo  (*tpDL_GUITable->GetLogFontInfo)

#define SYSLOGFONT_DEFAULT          0
#define fnGUI_GetSystemFont  (*tpDL_GUITable->GetSystemFont)
#define fnGUI_GetCurFont  (*tpDL_GUITable->GetCurFont)
#define fnGUI_SelectFont  (*tpDL_GUITable->SelectFont)

#ifdef _BIG5_SUPPORT  /* 2002-03-14 */
#define fnGUI_Gb2Big	(*tpDL_GUITable->Gb2Big)
#define fnGUI_Unic2Big	(*tpDL_GUITable->Unic2Big)
#endif
#ifdef _GB_SUPPORT
#define fnGUI_Big2Gb	(*tpDL_GUITable->Big2Gb)
#define fnGUI_Unic2Gb	(*tpDL_GUITable->Unic2Gb)
#endif
#ifdef _ToUnic_SUPPORT
#define fnGUI_Gb2Unic	(*tpDL_GUITable->Gb2Unic)
#define fnGUI_Big2Unic	(*tpDL_GUITable->Big2Unic)
#endif

/****** text support *******************************************************/
#define fnGUI_GetTextMCharInfo  (*tpDL_GUITable->GetTextMCharInfo)

#define fnGUI_GetTextWordInfo  (*tpDL_GUITable->GetTextWordInfo)

#define fnGUI_GetFirstMCharLen  (*tpDL_GUITable->GetFirstMCharLen)
#define fnGUI_GetFirstWord  (*tpDL_GUITable->GetFirstWord)

#define fnGUI_GetTextExtentPoint  (*tpDL_GUITable->GetTextExtentPoint)


#define fnGUI_GetFontHeight  (*tpDL_GUITable->GetFontHeight)
#define fnGUI_GetMaxFontWidth  (*tpDL_GUITable->GetMaxFontWidth)
#define fnGUI_GetTextExtent  (*tpDL_GUITable->GetTextExtent)
//#define fnGUI_GetTabbedTextExtent  (*tpDL_GUITable->GetTabbedTextExtent0
#define fnGUI_GetTextCharacterExtra  (*tpDL_GUITable->GetTextCharacterExtra)
//#define fnGUI_SetTextCharacterExtra  (*tpDL_GUITable->SetTextCharacterExtra)
#define fnGUI_GetTextAboveLineExtra (*tpDL_GUITable->GetTextAboveLineExtra)
#define fnGUI_SetTextAboveLineExtra  (*tpDL_GUITable->SetTextAboveLineExtra)
#define fnGUI_GetTextBellowLineExtra  (*tpDL_GUITable->GetTextBellowLineExtra)
#define fnGUI_SetTextBellowLineExtra  (*tpDL_GUITable->SetTextBellowLineExtra)

#define fnGUI_TextOutLen  (*tpDL_GUITable->TextOutLen)
#define fnGUI_GetLastTextOutPos  (*tpDL_GUITable->GetLastTextOutPos)

#define fnGUI_TextOut(hdc, x, y, text)    fnGUI_TextOutLen (hdc, x, y, text, -1)

#define DT_TOP              0x00000000
#define DT_LEFT             0x00000000
#define DT_CENTER           0x00000001
#define DT_RIGHT            0x00000002
#define DT_VCENTER          0x00000004
#define DT_BOTTOM           0x00000008
#define DT_WORDBREAK        0x00000010
#define DT_SINGLELINE       0x00000020
#define DT_EXPANDTABS       0x00000040
#define DT_TABSTOP          0x00000080
#define DT_NOCLIP           0x00000100
#define DT_EXTERNALLPADING  0x00000200
#define DT_CALCRECT         0x00000400
#define DT_NOPREFIX         0x00000800
#define DT_INTERNAL         0x00001000

#define fnGUI_DrawTextEx  (*tpDL_GUITable->DrawTextEx)

#define fnGUI_DrawText(hdc, text, n, rc, format)      fnGUI_DrawTextEx (hdc, text, n, rc, 0, format)



/************************** Bitmap file load/save support ******************/
#define GUI_BMP_FLOW_DOWN   1
#define GUI_BMP_FLOW_UP     2

#define GUI_LOADBMP_FLAG_GRAYSCALE  0x00000001
#define GUI_LOADBMP_FLAG_NONE       0x00000000

#define GUI_RGB_ORDER_RGB   0
#define GUI_RGB_ORDER_BGR   1

typedef struct T_GUI_MyBitmap
{
    T_WORD depth;
    T_WORD w, h;
    T_WORD size;
    T_WORD pitch;
    T_WORD frames;
    T_WORD flow;
    T_WORD rgb_order;
    T_WORD transparent;    /* palette index of transparent pixel. */
    T_BYTE* bits;
    T_DWORD flags;
} T_GUI_MyBitmap;
typedef T_GUI_MyBitmap* T_GUI_pMyBitmap;

#define GUI_ERR_BMP_ATHEAD			1	/* added by qq for gif shown 2002.9.29 */
#define GUI_ERR_BMP_OK              0
#define GUI_ERR_BMP_IMAGE_TYPE      -1
#define GUI_ERR_BMP_UNKNOWN_TYPE    -2
#define GUI_ERR_BMP_CANT_READ       -3
#define GUI_ERR_BMP_CANT_SAVE       -4
#define GUI_ERR_BMP_NOT_SUPPORTED   -5
#define GUI_ERR_BMP_MEM             -6
#define GUI_ERR_BMP_LOAD            -7
#define GUI_ERR_BMP_FILEIO          -8
#define GUI_ERR_BMP_OTHER           -9

#ifdef GUI_FILESUPPORT
	#define fnGUI_LoadMyBitmapFromBmpFile (*tpDL_GUITable->LoadMyBitmapFromBmpFile)
	#define fnGUI_LoadBitmapFromBmpFile  (*tpDL_GUITable->LoadBitmapFromBmpFile)
    #define fnGUI_SaveBmpFileFromMyBitmap  (*tpDL_GUITable->SaveBmpFileFromMyBitmap)
	#define fnGUI_SaveBmpFileFromBitmap  (*tpDL_GUITable->SaveBmpFileFromBitmap)
#endif /* GUI_FILESUPPORT */

#ifdef GUI_MEMORYSUPPORT
	#define fnGUI_LoadMyBitmapFromBmpMemory (*tpDL_GUITable->LoadMyBitmapFromBmpMemory)
	#define fnGUI_LoadBitmapFromBmpMemory  (*tpDL_GUITable->LoadBitmapFromBmpMemory)
	#define fnGUI_SaveBmpMemoryFromMyBitmap  (*tpDL_GUITable->SaveBmpMemoryFromMyBitmap)
	#define fnGUI_SaveBmpMemoryFromBitmap  (*tpDL_GUITable->SaveBmpMemoryFromBitmap)
#endif /* GUI_MEMORYSUPPORT */

#define fnGUI_UnLoadBitmap  (*tpDL_GUITable->UnloadBitmap)
#define fnGUI_ExpandMyBitmap  (*tpDL_GUITable->ExpandMyBitmap)
#define fnGUI_ExpandMonoBitmap  (*tpDL_GUITable->ExpandMonoBitmap)

#define fnGUI_Expand4CBitmap	(*tpDL_GUITable->Expand4CBitmap)

#define fnGUI_Expand16CBitmap  (*tpDL_GUITable->Expand16CBitmap)

#define fnGUI_Expand256CBitmap  (*tpDL_GUITable->Expand256CBitmap)

#define fnGUI_CompileRGBBitmap  (*tpDL_GUITable->CompileRGBBitmap)


#define fnGUI_ReplaceBitmapColor  (*tpDL_GUITable->ReplaceBitmapColor)



/*************************************** GIF adn JPG support*****************************************/
#define ERR_IMG_OK		0
#define ERR_IMG_FAILED	-1

#define fnGUI_LoadMyBitmapFromJpgMemory (*tpDL_GUITable->LoadMyBitmapFromJpgMemory)

#ifdef GUI_FILESUPPORT
	#define fnGUI_LoadMyBitmapFromGifFile (*tpDL_GUITable->LoadMyBitmapFromGifFile)
	#define fnGUI_LoadBitmapFromGifFile  (*tpDL_GUITable->LoadBitmapFromGifFile)
	#define fnGUI_ShowDynamicGifFile  (*tpDL_GUITable->ShowDynamicGifFile)
	#define fnGUI_LoadBitmapFromJpgFile  (*tpDL_GUITable->LoadBitmapFromJpgFile)
#endif /* GUI_FILESUPPORT */

#ifdef GUI_MEMORYSUPPORT
	#define fnGUI_LoadMyBitmapFromGifMemory  (*tpDL_GUITable->LoadMyBitmapFromGifMemory)
	#define fnGUI_LoadBitmapFromGifMemory  (*tpDL_GUITable->LoadBitmapFromGifMemory)
	#define fnGUI_ShowDynamicGifMemory  (*tpDL_GUITable->ShowDynamicGifMemory)
	#define fnGUI_LoadBitmapFromJpgMemory  (*tpDL_GUITable->LoadBitmapFromJpgMemory)
#endif /* GUI_MEMORYSUPPORT */

#ifdef __cplusplus
}
#endif  /* __cplusplus */

#endif  /* _GUIGDI_H */


