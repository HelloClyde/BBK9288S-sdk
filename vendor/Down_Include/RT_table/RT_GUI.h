#ifndef __RT_GUI_H__
#define __RT_GUI_H__

/******************************************************************************
*	Name:   GUI   relocation   table
*
*	MODULE : GUI
*
* 	LOG: Start   2002.1.6
*
*******************************************************************************/

typedef struct {
	/* the funcitons belong to gui.h(2001.12.14 9:47)   total number is 10 2002.02.01 */

	/************************* desktop support ********************************/
	T_BOOL (*SetDesktopRect)(T_WORD lx, T_WORD ty, T_WORD rx, T_WORD by);
	T_VOID (*GetDesktopRect)(T_WORD* lx, T_WORD* ty, T_WORD* rx, T_WORD* by);

	/**************************** Init support *******************************/
	T_BOOL (*InitGUI)(T_VOID);
	T_VOID (*TerminateGUI)();

	/******************************* Miscellouse ******************************/
	T_VOID (*Draw3DUpFrame)(T_GUI_HDC hDC, T_WORD l, T_WORD t, T_WORD r, T_WORD b, T_WORD fillc);
	T_VOID (*Draw3DDownFrame)(T_GUI_HDC hDC, T_WORD l, T_WORD t, T_WORD r, T_WORD b, T_WORD fillc);
	T_VOID (*Draw3DUpThinFrame)(T_GUI_HDC hDC,T_WORD l, T_WORD t, T_WORD r, T_WORD b, T_WORD fillc);
	T_VOID (*Draw3DDownThinFrame)(T_GUI_HDC hDC,T_WORD l,T_WORD t,T_WORD r, T_WORD b, T_WORD fillc);
	T_VOID (*Draw3DBorder)(T_GUI_HDC hdc, T_WORD l, T_WORD t, T_WORD r, T_WORD b);
	T_VOID (*DisabledTextOut)(T_GUI_HDC hDC, T_WORD x, T_WORD y, T_CONST T_BYTE* szText);

	/* Gui  Control (2002.4.24 21:26)     total number is 2 2002.02.01 */
	T_VOID (*Draw3DControlFrame)(T_GUI_HDC hdc,
							     T_WORD x0,
								 T_WORD y0,
								 T_WORD x1,
								 T_WORD y1,
								 T_WORD fillc,
								 T_BOOL updown);

	T_VOID (*DrawFlatControlFrameEx)(T_GUI_HDC hdc,
									 T_WORD x0,
									 T_WORD y0,
									 T_WORD x1,
									 T_WORD y1,
									 T_WORD fillc,
									 T_WORD corner,
									 T_WORD updown);
	/*******   guiWindow  functions **************************
	*          file time: guiWindow 2002-5-21  11:03         *
	**********************************************************/
	T_WORD (*GetMessage) (T_GUI_pMsg pMsg, T_GUI_HWND hMainWnd);
	T_BOOL (*HavePendingMessage) (T_GUI_HWND hMainWnd);
	T_BOOL (*PeekPostMessage) (T_GUI_pMsg pMsg, T_GUI_HWND hWnd, T_WORD iMsgFilterMin,
                        			T_WORD iMsgFilterMax, T_GUI_UINT uRemoveMsg);
	T_WORD (*PostMessage) (T_GUI_HWND hWnd, T_WORD iMsg, T_GUI_WPARAM wParam, T_GUI_LPARAM lParam);
	T_WORD (*SendMessage) (T_GUI_HWND hWnd, T_WORD iMsg, T_GUI_WPARAM wParam, T_GUI_LPARAM lParam);
	T_WORD (*SendNotifyMessage)(T_GUI_HWND hWnd, T_WORD iMsg, T_GUI_WPARAM wParam, T_GUI_LPARAM lParam);
	T_WORD (*BroadcastMessage) (T_WORD iMsg, T_GUI_WPARAM wParam, T_GUI_LPARAM lParam);
	T_WORD (*PostQuitMessage) (T_GUI_HWND hWnd);
	T_WORD (*TranslateMessage) (T_GUI_pMsg pMsg);
	T_WORD (*DispatchMessage) (T_GUI_pMsg pMsg);
	T_WORD (*ThrowAwayMessages) (T_GUI_HWND pMainWnd);
	T_BOOL (*EmptyMessages) (T_GUI_HWND hWnd);  /* numID 12 */

/******************************* Hooks support *******************************/
	T_GUI_HHOOK (*RegisterKeyMsgHook) (T_GUI_HWND hWnd, T_GUI_KeyMsgHook hook);
	T_GUI_HHOOK (*RegisterMouseMsgHook) (T_GUI_HWND hWnd, T_GUI_MouseMsgHook hook);
	T_WORD (*UnregisterHook) (T_GUI_HHOOK hHook);
	/******************************************/
	#ifdef GUI_CURSORSUPPORT

	T_WORD (*GetCursorX)();//added by qq for cursor 2002.8.20
	T_WORD (*GetCursorY)();
	T_WORD (*SetCursorStep)(T_WORD step);
	T_VOID (*DrawCursor)(T_WORD x,T_WORD y);

	#endif	/* cursor support */

/*********************** Extended Window Styles   ****************************/
	T_WORD (*GetLCDProperty)(T_WORD which);
	T_VOID (*MemToScreen)(T_WORD x1,T_WORD y1,T_WORD x2,T_WORD y2);
	T_VOID (*SetInstantPaint)(T_BOOL bPaint);
	T_BOOL	(*CheckInstantPaint)();
/******************************** Main window support ************************/
	T_BOOL (*ExcludeWindowStyle) (T_GUI_HWND hWnd, T_UWORD dwStyle);
	T_BOOL (*IncludeWindowStyle) (T_GUI_HWND hWnd, T_UWORD dwStyle);

	T_GUI_HWND (*CreateMainWindow) (T_GUI_pMainWinCreate pCreateStruct);
	T_BOOL (*DestroyMainWindow) (T_GUI_HWND hWnd);
	T_WORD (*DefaultMainWinProc) (T_GUI_HWND hWnd, T_WORD message, T_GUI_WPARAM wParam, T_GUI_LPARAM lParam);
	T_WORD (*DefaultControlProc) (T_GUI_HWND hWnd, T_WORD message, T_GUI_WPARAM wParam, T_GUI_LPARAM lParam);

	T_VOID (*UpdateWindow) (T_GUI_HWND hWnd, T_BOOL bErase);
	T_BOOL (*ShowWindow) (T_GUI_HWND hWnd, T_WORD iCmdShow);
	T_BOOL (*EnableWindow) (T_GUI_HWND hWnd, T_WORD fEnable);
	T_BOOL (*IsWindowEnabled) (T_GUI_HWND hWnd);

	T_BOOL (*GetClientRect)(T_GUI_HWND hWnd, T_GUI_pRect prc);

	T_WORD (*GetWindowBkColor) (T_GUI_HWND hWnd);
	T_WORD (*SetWindowBkColor) (T_GUI_HWND hWnd, T_WORD new_bkcolor);
	T_UWORD (*GetWindowStyle) (T_GUI_HWND hWnd);
	T_UWORD (*GetWindowExStyle) (T_GUI_HWND hWnd);

	T_UWORD (*GetWindowAdditionalData) (T_GUI_HWND hWnd);
	T_UWORD (*SetWindowAdditionalData) (T_GUI_HWND hWnd, T_UWORD newData);
	T_UWORD (*GetWindowAdditionalData2) (T_GUI_HWND hWnd);
	T_UWORD (*SetWindowAdditionalData2) (T_GUI_HWND hWnd, T_UWORD newData);
	T_UWORD (*GetWindowClassAdditionalData) (T_GUI_HWND hWnd);
	T_UWORD (*SetWindowClassAdditionalData) (T_GUI_HWND hWnd, T_UWORD newData);
	T_CONST T_BYTE* (*GetWindowCaption) (T_GUI_HWND hWnd);
	T_BOOL (*SetWindowCaption) (T_GUI_HWND hWnd, T_CONST T_BYTE* spCaption);
	T_GUI_WndProc (*GetWindowCallbackProc) (T_GUI_HWND hWnd);
	T_GUI_WndProc (*SetWindowCallbackProc) (T_GUI_HWND hWnd, T_GUI_WndProc newProc);


	T_BOOL (*InvalidateRect)(T_GUI_HWND hWnd, T_CONST T_GUI_Rect* prc, T_BOOL bEraseBkgnd);
	T_GUI_HDC (*BeginPaint)(T_GUI_HWND hWnd);
	T_VOID (*EndPaint)(T_GUI_HWND hWnd, T_GUI_HDC hdc);

	T_WORD (*ClientWidthToWindowWidth) (T_UWORD dwStyle, T_WORD cw);
	T_WORD (*ClientHeightToWindowHeight) (T_UWORD dwStyle, T_WORD ch, T_BOOL hasMenu);

	T_VOID  (*ClientToScreen)(T_GUI_HWND hWnd, T_WORD* x, T_WORD* y);
	T_VOID (*ScreenToClient)(T_GUI_HWND hWnd, T_WORD* x, T_WORD* y);
	T_VOID (*WindowToScreen)(T_GUI_HWND hWnd, T_WORD* x, T_WORD* y);
	T_VOID (*ScreenToWindow)(T_GUI_HWND hWnd, T_WORD* x, T_WORD* y);

	T_BOOL (*IsMainWindow) (T_GUI_HWND hWnd);
	T_BOOL (*IsControl)(T_GUI_HWND hWnd);
	T_BOOL (*IsWindow) (T_GUI_HWND hWnd);
	T_GUI_HWND (*GetParent) (T_GUI_HWND hWnd);
	T_BOOL (*IsWindowVisible) (T_GUI_HWND hWnd);
	T_BOOL (*GetWindowRect) (T_GUI_HWND hWnd, T_GUI_pRect prc);

	T_GUI_HWND (*GetHosting) (T_GUI_HWND hWnd);
	T_GUI_HWND (*GetFirstHosted) (T_GUI_HWND hWnd);
	T_GUI_HWND (*GetNextHosted) (T_GUI_HWND hHosting, T_GUI_HWND hHosted);

	T_WORD (*GetWindowTextLength) (T_GUI_HWND hWnd);
	T_WORD (*GetWindowText) (T_GUI_HWND hWnd, T_BYTE* spString, T_WORD nMaxLen);
	T_BOOL (*SetWindowText) (T_GUI_HWND hWnd, T_CONST T_BYTE* spString);
	T_GUI_HWND (*SetFocus)(T_GUI_HWND hWnd);
	T_GUI_HWND (*GetFocus)(T_VOID);
	T_GUI_HWND (*GetFocusChild) (T_GUI_HWND hMainWnd);

	T_GUI_HWND (*SetActiveWindow)(T_GUI_HWND hMainWnd);
	T_GUI_HWND (*GetActiveWindow)(T_VOID);
	T_GUI_HWND (*SetCapture)(T_GUI_HWND hMainWnd);
	T_GUI_HWND (*GetCapture)(T_VOID);
	T_VOID (*ReleaseCapture)(T_VOID);
	T_BOOL (*MoveWindow) (T_GUI_HWND hWnd, T_WORD x, T_WORD y, T_WORD w, T_WORD h, T_BOOL fPaint);
	T_VOID (*ScrollWindow) (T_GUI_HWND hWnd, T_WORD iOffx, T_WORD iOffy);

	T_BOOL (*EnableScrollBar) (T_GUI_HWND hWnd, T_WORD iSBar, T_BOOL bEnable);
	T_BOOL (*GetScrollPos) (T_GUI_HWND hWnd, T_WORD iSBar, T_WORD* pPos);
	T_BOOL (*GetScrollRange) (T_GUI_HWND hWnd, T_WORD iSBar, T_WORD* pMinPos, T_WORD* pMaxPos);
	T_BOOL (*SetScrollPos) (T_GUI_HWND hWnd, T_WORD iSBar, T_WORD iNewPos);
	T_BOOL (*SetScrollRange) (T_GUI_HWND hWnd, T_WORD iSBar, T_WORD iMinPos, T_WORD iMaxPos);
	T_BOOL (*ShowScrollBar) (T_GUI_HWND hWnd, T_WORD iSBar, T_BOOL bShow);

	T_BOOL (*SetScrollInfo)(T_GUI_HWND, T_WORD, T_GUI_lpcScrollInfo, T_BOOL);
	T_BOOL (*GetScrollInfo)(T_GUI_HWND, T_WORD, T_GUI_lpScrollInfo);
//	T_GUI_HWND (*GetMainWindowHandle)(T_GUI_HWND hWnd);
	T_VOID (*MainWindowCleanup)(T_GUI_HWND hMainWnd);
//	T_WORD (*WaitMainWindowClose)(T_GUI_HWND hWnd, T_VOID** returnval);

	T_WORD (*GetMainWinMetrics)(T_WORD iItem);
	T_GUI_PIXEL (*GetWindowElementColor)(T_WORD iItem);
	T_GUI_pBitmap (*GetSystemBitmap) (T_WORD id);
/*T_GUI_HICON fnGUI_GetLargeSystemIcon (T_WORD id);*/
	T_GUI_HICON (*GetSmallSystemIcon) (T_WORD id);


/********************** Non-Main Window Class Support ************************/
	T_BOOL (*RegisterWindowClass) (T_GUI_pWndClass pWndClass);
	T_BOOL (*UnregisterWindowClass) (T_CONST T_BYTE* szClassName);
	T_BYTE* (*GetClassName) (T_GUI_HWND hWnd);
	T_BOOL (*GetWindowClassInfo) (T_GUI_pWndClass pWndClass);
	T_BOOL (*SetWindowClassInfo) (T_CONST T_GUI_WndClass* pWndClass);

/*************************** Non-Main Window support *************************/
	T_GUI_HWND (*CreateWindowEx) (T_CONST T_BYTE* spClassName, T_CONST T_BYTE* spCaption,
                  T_UWORD dwStyle, T_UWORD dwExStyle, T_WORD id,
                  T_WORD x, T_WORD y, T_WORD w, T_WORD h, T_GUI_HWND hParentWnd, T_UWORD dwAddData);
	T_BOOL (*DestroyWindow) (T_GUI_HWND hWnd);

/******************************** Timer Support ******************************/
	T_BOOL (*SetTimer) (T_GUI_HWND hWnd, T_WORD id, T_WORD speed);
	T_BOOL (*KillTimer) (T_GUI_HWND hWnd, T_WORD id);
//	T_BOOL (*SetTimerSpeed) (T_GUI_HWND hWnd, T_WORD id, T_WORD speed);
	T_BOOL (*IsTimerInstalled) (T_GUI_HWND hWnd, T_WORD id);
	T_BOOL (*ResetTimer) (T_GUI_HWND hWnd, T_WORD id, T_WORD speed);
	T_UWORD (*GetTickCount) (T_VOID);

/******************************** IME Support ********************************/
	T_GUI_HWND (*IMEWindow) (T_GUI_HWND hosting);
	T_WORD (*RegisterIMEWindow) (T_GUI_HWND hWnd);
	T_WORD (*UnregisterIMEWindow) (T_GUI_HWND hWnd);
	T_WORD (*GetIMEStatus) (T_WORD StatusCode);
	T_WORD (*SetIMEStatus) (T_WORD StatusCode, T_WORD Value);

/**************************** Caret support **********************************/
	T_BOOL (*CreateCaret) (T_GUI_HWND hWnd, T_GUI_pBitmap pBitmap, T_WORD nWidth, T_WORD nHeight);
	T_BOOL (*ChangeCaretSize) (T_GUI_HWND hWnd, T_WORD newWidth, T_WORD newHeight);
	T_BOOL (*ActiveCaret) (T_GUI_HWND hWnd);
	T_GUI_UINT (*GetCaretBlinkTime) (T_GUI_HWND hWnd);
	T_BOOL (*SetCaretBlinkTime) (T_GUI_HWND hWnd, T_GUI_UINT uTime);
	T_BOOL (*DestroyCaret) (T_GUI_HWND hWnd);
	T_BOOL (*HideCaret) (T_GUI_HWND hWnd);
	T_BOOL (*ShowCaret) (T_GUI_HWND hWnd);
	T_BOOL (*SetCaretPos) (T_GUI_HWND hWnd, T_WORD x, T_WORD y);
	T_BOOL (*GetCaretPos) (T_GUI_HWND hWnd, T_GUI_pPoint pPt);
	T_BOOL (*BlinkCaret) (T_GUI_HWND hWnd);

/**************************** Control support ********************************/
/* Menu creation */
	T_GUI_HMENU (*CreateMenu) (T_VOID);
	T_GUI_HMENU (*CreatePopupMenu) ( T_GUI_pMenuItemInfo pmii);
	T_GUI_HMENU (*CreateSystemMenu) (T_GUI_HWND hwnd, T_UWORD dwStyle);
	T_WORD (*InsertMenuItem) (T_GUI_HMENU hmnu, T_WORD item,
                            T_BOOL flag, T_GUI_pMenuItemInfo pmii);
	T_WORD (*RemoveMenu) (T_GUI_HMENU hmnu, T_WORD item, T_GUI_UINT flags);
	T_WORD (*DeleteMenu) (T_GUI_HMENU hmnu, T_WORD item, T_GUI_UINT flags);
	T_WORD (*DestroyMenu) (T_GUI_HMENU hmnu);
	T_BOOL (*IsMenu) (T_GUI_HMENU hmnu);
	T_GUI_HMENU (*SetMenu) (T_GUI_HWND hwnd, T_GUI_HMENU hmnu);
	T_GUI_HMENU (*GetMenu) (T_GUI_HWND hwnd);
	T_VOID (*DrawMenuBar) (T_GUI_HWND hwnd);
	T_WORD (*TrackMenuBar) (T_GUI_HWND hwnd, T_WORD pos);
	T_WORD (*TrackPopupMenu) (T_GUI_HMENU hmnu, T_GUI_UINT uFlags, T_WORD x, T_WORD y, T_GUI_HWND hwnd);
	T_GUI_HMENU (*GetMenuBarItemRect) (T_GUI_HWND hwnd, T_WORD pos, T_GUI_Rect* prc);
	T_BOOL (*HiliteMenuBarItem) (T_GUI_HWND hwnd, T_WORD pos, T_GUI_UINT flags);
	T_WORD (*GetMenuItemCount) (T_GUI_HMENU hmnu);
	T_WORD (*GetMenuItemID) (T_GUI_HMENU hmnu, T_WORD pos);
	T_WORD (*GetMenuItemInfo) (T_GUI_HMENU hmnu, T_WORD item,
                            T_BOOL flag, T_GUI_pMenuItemInfo pmii);
	T_GUI_HMENU (*GetPopupSubMenu) (T_GUI_HMENU hpppmnu);
	T_GUI_HMENU (*StripPopupHead) (T_GUI_HMENU hpppmnu);
	T_GUI_HMENU (*GetSubMenu) (T_GUI_HMENU hmnu, T_WORD pos);
	T_GUI_HMENU (*GetSystemMenu) (T_GUI_HWND hwnd, T_BOOL flag);
	T_GUI_UINT (*EnableMenuItem) (T_GUI_HMENU hmnu, T_WORD item, T_GUI_UINT flags);
	T_WORD (*CheckMenuRadioItem) (T_GUI_HMENU hmnu, T_WORD first, T_WORD last,
                            T_WORD checkitem, T_GUI_UINT flags);
	T_WORD (*SetMenuItemBitmaps) (T_GUI_HMENU hmnu, T_WORD item, T_GUI_UINT flags,
                            T_GUI_pBitmap hBmpUnchecked, T_GUI_pBitmap hBmpChecked);
	T_WORD (*SetMenuItemInfo) (T_GUI_HMENU hmnu, T_WORD item,
                            T_BOOL flag, T_GUI_pMenuItemInfo pmii);

/*************************** Dialog support **********************************/
	T_GUI_HWND (*CreateMainWindowIndirect) (T_GUI_pDlgTemplate pDlgTemplate,
                    T_GUI_HWND hOwner, T_GUI_WndProc WndProc);
	T_BOOL (*DestroyMainWindowIndirect) (T_GUI_HWND hMainWin);
	T_WORD  (*DialogBoxIndirectParam) (T_GUI_pDlgTemplate pDlgTemplate,
                    T_GUI_HWND hOwner, T_GUI_WndProc DlgProc, T_GUI_LPARAM lParam);
	T_BOOL (*EndDialog) (T_GUI_HWND hDlg, T_WORD endCode);
	T_VOID (*DestroyAllControls) (T_GUI_HWND hDlg);
	T_WORD  (*DefaultDialogProc) (T_GUI_HWND hWnd,
                T_WORD message, T_GUI_WPARAM wParam, T_GUI_LPARAM lParam);
	T_GUI_HWND (*GetDlgDefPushButton) (T_GUI_HWND hWnd);
	T_WORD  (*GetDlgCtrlID) (T_GUI_HWND hwndCtl);
	T_GUI_HWND (*GetDlgItem) (T_GUI_HWND hDlg, T_WORD nIDDlgItem);
	T_GUI_UINT (*GetDlgItemInt) (T_GUI_HWND hDlg, T_WORD nIDDlgItem, T_BOOL *lpTranslated,
                    T_BOOL bSigned);
	T_WORD  (*GetDlgItemText) (T_GUI_HWND hDlg, T_WORD nIDDlgItem, T_BYTE* lpString,
                    T_WORD nMaxCount);
	T_BYTE* (*GetDlgItemText2) (T_GUI_HWND hDlg, T_WORD id, T_WORD* lenPtr);
	T_GUI_HWND (*GetNextDlgGroupItem) (T_GUI_HWND hDlg, T_GUI_HWND hCtl, T_BOOL bPrevious);
	T_GUI_HWND (*GetNextDlgTabItem) (T_GUI_HWND hDlg, T_GUI_HWND hCtl, T_BOOL bPrevious);
	T_WORD  (*SendDlgItemMessage) ( T_GUI_HWND hDlg, T_WORD nIDDlgItem,
            T_WORD message, T_GUI_WPARAM wParam, T_GUI_LPARAM lParam);
	T_BOOL (*SetDlgItemInt) (T_GUI_HWND hDlg, T_WORD nIDDlgItem, T_GUI_UINT uValue,
    			                T_BOOL bSigned);
	T_BOOL (*SetDlgItemText) (T_GUI_HWND hDlg, T_WORD nIDDlgItem, T_CONST T_BYTE* lpString);

#ifdef _CTRL_BUTTON
	T_VOID (*CheckDlgButton) (T_GUI_HWND hDlg, T_WORD nIDDlgItem, T_WORD nCheck);
	T_VOID (*CheckRadioButton) (T_GUI_HWND hDlg,
    					            T_WORD idFirstButton,
    					             T_WORD idLastButton,
    					              T_WORD idCheckButton);
	T_WORD  (*IsDlgButtonChecked) (T_GUI_HWND hDlg, T_WORD idButton);
#endif

/****** Message Box support *************************************************/
#if defined(_CTRL_STATIC) && defined (_CTRL_BUTTON)
	T_WORD (*MessageBox) (T_GUI_HWND hParentWnd, T_CONST T_BYTE* pszText,
                      T_CONST T_BYTE* pszCaption, T_UWORD dwStyle);
	T_WORD (*RegisterDialogFunc)(T_VOID	(*func)());
	T_VOID (*UnRegisterDialogFunc)();
#endif




/************************************************************************************
*                    guiGdi funcitons define                                        *
*                       guiGdi 2002.3.8 20:34                                                            *
*************************************************************************************/

/*************************** Block data heap operations ***********************/
	T_VOID (*InitBlockDataHeap) (T_GUI_pBlockHeap heap, T_GUI_SIZE bd_size, T_GUI_SIZE heap_size);
	T_VOID* (*BlockDataAlloc) (T_GUI_pBlockHeap heap);
	T_VOID (*BlockDataFree) (T_GUI_pBlockHeap heap, T_VOID* data);
	T_VOID (*DestroyBlockDataHeap) (T_GUI_pBlockHeap heap);

/******************************** Region Support ****************************/
	T_VOID  (*InitClipRgn) (T_GUI_pClipRgn pRgn, T_GUI_pBlockHeap pFreeList);
	T_BOOL (*ClipRgnCopy) (T_GUI_pClipRgn pDstRgn, T_CONST T_GUI_ClipRgn* pSrcRgn);
	T_BOOL (*ClipRgnIntersect) (T_GUI_pClipRgn pDstRgn,
                       T_CONST T_GUI_ClipRgn* pSrcRgn1, T_CONST T_GUI_ClipRgn* pSrcRgn2);
	T_VOID (*GetClipRgnBoundRect) (T_GUI_pClipRgn pRgn, T_GUI_pRect pRect);
	T_BOOL (*SetClipRgn) (T_GUI_pClipRgn pRgn, T_CONST T_GUI_Rect* pRect);
	T_BOOL (*IsEmptyClipRgn) (T_CONST T_GUI_ClipRgn* pRgn);
	T_VOID (*EmptyClipRgn) (T_GUI_pClipRgn pRgn);
	T_BOOL (*AddClipRect) (T_GUI_pClipRgn pRgn, T_CONST T_GUI_Rect* pRect);
	T_BOOL (*IntersectClipRect) (T_GUI_pClipRgn pRgn, T_CONST T_GUI_Rect* pRect);
	T_BOOL (*SubtractClipRect) (T_GUI_pClipRgn pRgn, T_CONST T_GUI_Rect* pRect);

/****** Color support *******************************************************/
	T_GUI_PIXEL (*GetSysPixelIndex)(T_WORD id);

/****** DC support *******************************************************/
	T_WORD (*GetGDCapability) (T_GUI_HDC hdc, T_WORD index);
	T_GUI_HDC (*GetDC)(T_GUI_HWND hwnd);
	T_GUI_HDC (*GetClientDC) (T_GUI_HWND hwnd);
	T_VOID (*ReleaseDC) (T_GUI_HDC hdc);
	T_GUI_HDC (*CreateCompatibleDC) (T_GUI_HDC hdc);
	T_VOID (*DeleteCompatibleDC) (T_GUI_HDC hdc);
	T_GUI_HDC (*CreatePrivateDC) (T_GUI_HWND hwnd);
	T_GUI_HDC (*CreatePrivateClientDC) (T_GUI_HWND hwnd);
	T_GUI_HDC (*GetPrivateClientDC) (T_GUI_HWND hwnd);
	T_VOID (*DeletePrivateDC) (T_GUI_HDC hdc);

/****** General drawing attributes support *******************************************************/
	T_GUI_PIXEL (*GetBkColor) (T_GUI_HDC hdc);
	T_WORD (*GetBkMode) (T_GUI_HDC hdc);
	T_GUI_PIXEL (*GetTextColor) (T_GUI_HDC hdc);
	T_GUI_PIXEL (*SetBkColor) (T_GUI_HDC hdc, T_GUI_PIXEL color);
	T_WORD (*SetBkMode) (T_GUI_HDC hdc, T_WORD mode);
	T_GUI_PIXEL (*SetTextColor) (T_GUI_HDC hdc, T_GUI_PIXEL color);
	T_WORD (*GetTabStop) (T_GUI_HDC hdc);
	T_WORD (*SetTabStop) (T_GUI_HDC hdc, T_WORD new_value);

/* Pen and brush support */
	T_GUI_PIXEL (*GetPenColor) (T_GUI_HDC hdc);
	T_GUI_PIXEL (*GetBrushColor) (T_GUI_HDC hdc);
	T_WORD (*GetPenType) (T_GUI_HDC hdc);
	T_WORD (*GetBrushType) (T_GUI_HDC hdc);
	T_GUI_PIXEL (*SetPenColor) (T_GUI_HDC hdc, T_GUI_PIXEL color);
	T_GUI_PIXEL (*SetBrushColor) (T_GUI_HDC hdc, T_GUI_PIXEL color);
	T_WORD (*SetPenType) (T_GUI_HDC hdc, T_WORD type);
	T_WORD (*SetBrushType) (T_GUI_HDC hdc, T_WORD type);

/****** General drawing support *******************************************************/
	T_VOID (*SetPixel) (T_GUI_HDC hdc, T_WORD x, T_WORD y, T_GUI_PIXEL color);
	T_VOID (*SetPixelRGB) (T_GUI_HDC hdc, T_WORD x, T_WORD y, T_WORD r, T_WORD g, T_WORD b);
	T_GUI_PIXEL (*GetPixel) (T_GUI_HDC hdc, T_WORD x, T_WORD y);
	T_VOID (*GetPixelRGB) (T_GUI_HDC hdc, T_WORD x, T_WORD y, T_WORD* r, T_WORD* g, T_WORD* b);
	T_GUI_PIXEL (*RGB2Pixel) (T_GUI_HDC hdc, T_WORD r, T_WORD g, T_WORD b);

	T_VOID (*LineTo) (T_GUI_HDC hdc, T_WORD x, T_WORD y);
	T_VOID (*MoveTo) (T_GUI_HDC hdc, T_WORD x, T_WORD y);
	T_VOID (*Polyline)(T_GUI_HDC hdc, T_GUI_Point* points, T_WORD point_sum);
	T_VOID (*Circle) (T_GUI_HDC hdc, T_WORD x, T_WORD y, T_WORD r);
	T_VOID (*Rectangle) (T_GUI_HDC hdc, T_WORD x0, T_WORD y0, T_WORD x1, T_WORD y1);
#if 0
	T_VOID (*Ellipse)(T_GUI_HDC hdc,T_WORD x,T_WORD y,T_WORD w,T_WORD h);
	T_VOID (*Arc)(T_GUI_HDC hdc,T_WORD x,T_WORD y,T_WORD w,T_WORD h,T_WORD alfa,T_WORD beta);
#else
	T_VOID (*Ellipse)(T_GUI_HDC hdc,T_WORD x,T_WORD y,T_WORD rx,T_WORD ry, T_WORD startAngle, T_WORD arcAngle, T_BOOL bFill);
	T_VOID (*Arc)(T_GUI_HDC hdc,T_WORD x,T_WORD y,T_WORD ang1,T_WORD ang2,T_WORD r);
	T_VOID (*DrawRoundRect) (T_GUI_HDC hdc, T_WORD x, T_WORD y, T_WORD width, T_WORD height, T_WORD arcWidth, T_WORD arcHeight, T_BOOL bFill);
#endif
	T_VOID (*FocusRect) (T_GUI_HDC hdc, T_WORD x0, T_WORD y0, T_WORD x1, T_WORD y1);

/****** mapping support *****************************************************************/
	T_WORD (*GetMapMode) (T_GUI_HDC hdc);
	T_VOID (*GetViewportExt) (T_GUI_HDC hdc, T_GUI_Point* pPt);
	T_VOID (*GetViewportOrg) (T_GUI_HDC hdc, T_GUI_Point* pPt);
	T_VOID (*GetWindowExt) (T_GUI_HDC hdc, T_GUI_Point* pPt);
	T_VOID (*GetWindowOrg) (T_GUI_HDC hdc, T_GUI_Point* pPt);
	T_VOID (*SetMapMode) (T_GUI_HDC hdc, T_WORD mode);
	T_VOID (*SetViewportExt) (T_GUI_HDC hdc, T_GUI_Point* pPt);
	T_VOID (*SetViewportOrg) (T_GUI_HDC hdc, T_GUI_Point* pPt);
	T_VOID (*SetWindowExt) (T_GUI_HDC hdc, T_GUI_Point* pPt);
	T_VOID (*SetWindowOrg) (T_GUI_HDC hdc, T_GUI_Point* pPt);

/****** Coordinate system transfer support *******************************************************/
	T_VOID (*SPtoLP)(T_GUI_HDC hdc, T_GUI_Point* pPt);
	T_VOID (*LPtoSP)(T_GUI_HDC hdc, T_GUI_Point* pPt);
	T_VOID (*DPtoLP)(T_GUI_HDC hdc, T_GUI_Point* pPt);
	T_VOID (*LPtoDP)(T_GUI_HDC hdc, T_GUI_Point* pPt);

/****** Clipping support *******************************************************/
	T_VOID (*ExcludeClipRect) (T_GUI_HDC hdc, T_WORD left, T_WORD top,
                            T_WORD right, T_WORD bottom);
	T_VOID (*IncludeClipRect) (T_GUI_HDC hdc, T_WORD left, T_WORD top,
                              T_WORD right, T_WORD bottom);
	T_VOID (*ClipRectIntersect) (T_GUI_HDC hdc, T_CONST T_GUI_Rect* pRect);
	T_VOID (*SelectClipRect) (T_GUI_HDC hdc, T_CONST T_GUI_Rect* pRect);
	T_VOID (*SelectClipRegion) (T_GUI_HDC hdc, T_CONST T_GUI_ClipRgn* pRgn);
	T_VOID (*GetBoundsRect) (T_GUI_HDC hdc, T_GUI_Rect* pRect);
	T_BOOL (*PtVisible) (T_GUI_HDC hdc, T_CONST T_GUI_Point* pPt);
	T_BOOL (*RectVisible) (T_GUI_HDC hdc, T_CONST T_GUI_Rect* pRect);

/****** bitmap support *******************************************************/
	T_VOID (*SaveScreenBox) (T_WORD x, T_WORD y, T_WORD w, T_WORD h, T_VOID* pBuffer);
	T_VOID* (*SaveCoveredScreenBox) (T_WORD x, T_WORD y, T_WORD w, T_WORD h);
	T_VOID (*PutSavedBoxOnScreen) (T_WORD x, T_WORD y, T_WORD w, T_WORD h, T_VOID* pBuffer);
	T_VOID (*PutSavedBoxOnDC) (T_GUI_HDC hdc, T_WORD x, T_WORD y, T_WORD w, T_WORD h, T_VOID* pBuffer);
	T_VOID (*DrawHVDotLine) (T_GUI_HDC hdc, T_WORD x, T_WORD y, T_WORD w_h, T_BOOL H_V);
	T_VOID (*FillBox) (T_GUI_HDC hdc, T_WORD x, T_WORD y, T_WORD w, T_WORD h);
	T_VOID (*FillBoxWithBitmap) (T_GUI_HDC hdc, T_WORD x, T_WORD y, T_WORD w, T_WORD h,
                              T_GUI_pBitmap pBitmap);
	T_VOID (*FillBoxWithBitmapPart) (T_GUI_HDC hdc, T_WORD x, T_WORD y, T_WORD w, T_WORD h,
                              T_WORD bw, T_WORD bh, T_GUI_pBitmap pBitmap, T_WORD xo, T_WORD yo);
	T_VOID (*BitBlt) (T_GUI_HDC hsdc, T_WORD sx, T_WORD sy, T_WORD sw, T_WORD sh,
                   T_GUI_HDC hddc, T_WORD dx, T_WORD dy, T_UWORD dwRop);
	T_VOID (*StretchBlt) (T_GUI_HDC hsdc, T_WORD sx, T_WORD sy, T_WORD sw, T_WORD sh,
                       T_GUI_HDC hddc, T_WORD dx, T_WORD dy, T_WORD dw, T_WORD dh, T_UWORD dwRop);

/****** icon support *******************************************************/
#ifdef GUI_FILESUPPORT
	T_GUI_HICON (*LoadIconFromFile)(T_GUI_HDC hDc, T_UBYTE* filename, T_WORD which);
#endif
#ifdef GUI_MEMORYSUPPORT
	T_GUI_HICON (*LoadIconFromMemory)(T_GUI_HDC hDc, T_CONST T_BYTE* pArray, T_WORD which);
#endif
	T_GUI_HICON (*CreateIcon) (T_GUI_HDC hDc, T_WORD w, T_WORD h,
                        T_CONST T_BYTE* AndBits, T_CONST T_BYTE* XorBits, T_WORD ColorNum);
	T_BOOL (*DestroyIcon)(T_GUI_HICON hIcon);
	T_VOID  (*DrawIcon)(T_GUI_HDC hDc, T_WORD x, T_WORD y, T_WORD w, T_WORD h, T_GUI_HICON hIcon);

/****** Rectangle support *******************************************************/
	T_VOID (*SetRect) (T_GUI_Rect* pRect, T_WORD left, T_WORD top, T_WORD right, T_WORD bottom);
	T_VOID (*SetRectEmpty) (T_GUI_Rect* pRect);
	T_VOID (*CopyRect) (T_GUI_Rect* pDstRect, T_CONST T_GUI_Rect* pSrcRect);
	T_BOOL (*IsRectEmpty) (T_CONST T_GUI_Rect* pRect);
	T_BOOL (*EqualRect) (T_CONST T_GUI_Rect* pRect1, T_CONST T_GUI_Rect* pRect2);
	T_VOID (*NormalizeRect) (T_GUI_Rect* pRect);
	T_BOOL (*IntersectRect) (T_GUI_Rect* pDstRect, T_CONST T_GUI_Rect* pSrcRect1, T_CONST T_GUI_Rect* pSrcRect2);
	T_BOOL (*IsCovered) (T_CONST T_GUI_Rect* pRect1, T_CONST T_GUI_Rect* pRect2);
	T_BOOL (*DoesIntersect) (T_CONST T_GUI_Rect* pRect1, T_CONST T_GUI_Rect* pRect2);
	T_BOOL (*UnionRect) (T_GUI_Rect* pDstRect, T_CONST T_GUI_Rect* pSrcRect1, T_CONST T_GUI_Rect* pSrcRect2);
	T_VOID (*GetBoundRect) (T_GUI_pRect pDstRect,  T_CONST T_GUI_Rect* pSrcRect1, T_CONST T_GUI_Rect* pSrcRect2);
	T_WORD (*SubtractRect) (T_GUI_Rect* pDstRects, T_CONST T_GUI_Rect* pSrcRect1, T_CONST T_GUI_Rect* pSrcRect2);
	T_VOID (*OffsetRect) (T_GUI_Rect* pRect, T_WORD x, T_WORD y);
	T_VOID (*InflateRect) (T_GUI_Rect* pRect, T_WORD cx, T_WORD cy);
	T_VOID (*InflateRectToPt) (T_GUI_Rect* pRect, T_WORD x, T_WORD y);
	T_BOOL (*PtInRect) (T_CONST T_GUI_Rect* pRect, T_WORD x, T_WORD y);

/****** System font support *******************************************************/
	T_BOOL (*SetSysType)(T_CONST T_UBYTE* type);   /* add 2002.02.01 */
	T_CONST T_BYTE* (*GetSysCharset) (T_VOID);
	T_BOOL (*DoesSupportCharset) (T_CONST T_BYTE* T_BYTEset);
	T_BOOL (*SetSysCharset) (T_CONST T_BYTE* T_BYTEset);
	T_WORD (*GetSysCharWidth) (T_VOID);
	T_WORD (*GetSysCCharWidth) (T_VOID);
	T_WORD (*GetSysCharHeight) (T_VOID);
	T_VOID (*GetSysTabbedTextExtent) (T_CONST T_BYTE* spText, T_GUI_Extent* pSize);

/* Font support */
	T_GUI_pLogFont (*CreateLogFont) (T_CONST T_BYTE* type, T_CONST T_BYTE* family,
        T_CONST T_BYTE* charset, T_BYTE weight, T_BYTE slant, T_BYTE set_width,
        T_BYTE spacing, T_BYTE underline, T_BYTE struckout,
    	T_WORD size, T_WORD rotation);
	T_GUI_pLogFont (*CreateLogFontIndirect) (T_GUI_LogFont* logfont);
	T_VOID (*DestroyLogFont) (T_GUI_pLogFont log_font);
	T_VOID (*GetLogFontInfo) (T_GUI_HDC hdc, T_GUI_LogFont* log_font);
	T_GUI_pLogFont (*GetSystemFont) (T_VOID);
	T_GUI_pLogFont (*GetCurFont) (T_GUI_HDC hdc);
	T_GUI_pLogFont (*SelectFont) (T_GUI_HDC hdc, T_GUI_pLogFont log_font);
#ifdef _BIG5_SUPPORT
	T_VOID  (*Gb2Big)(T_UBYTE* dest,T_CONST T_UBYTE* mchar);
	T_VOID  (*Unic2Big)(T_UBYTE* dest,T_CONST T_UBYTE* mchar,T_UWORD len);
#endif
#ifdef _GB_SUPPORT
	T_VOID  (*Big2Gb)(T_UBYTE* dest,T_CONST T_UBYTE *mchar);
	T_VOID  (*Unic2Gb)(T_UBYTE* dest,T_CONST T_UBYTE* mchar,T_UWORD len);
#endif
#ifdef _ToUnic_SUPPORT
	T_VOID (*Gb2Unic)(T_UBYTE* dest,T_CONST T_UBYTE* mchar);
	T_VOID (*Big2Unic)(T_UBYTE* dest,T_CONST T_UBYTE* mchar);
#endif
/****** text support *******************************************************/
	T_WORD (*GetTextMCharInfo) (T_GUI_pLogFont log_font, T_CONST T_BYTE* mstr, T_WORD len,
                T_WORD* pos_chars);
	T_WORD (*GetTextWordInfo) (T_GUI_pLogFont log_font, T_CONST T_BYTE* mstr, T_WORD len,
                T_WORD* pos_words, T_GUI_WordInfo* info_words);
	T_WORD (*GetFirstMCharLen) (T_GUI_pLogFont log_font, T_CONST T_BYTE* mstr, T_WORD len);
	T_WORD (*GetFirstWord) (T_GUI_pLogFont log_font, T_CONST T_BYTE* mstr, T_WORD len,
                            T_GUI_WordInfo* word_info);
	T_WORD (*GetTextExtentPoint) (T_GUI_HDC hdc, T_CONST T_BYTE* text, T_WORD len, T_WORD max_extent,
                T_WORD* fit_chars, T_WORD* pos_chars, T_WORD* dx_chars, T_GUI_Extent* size);
	T_WORD (*GetFontHeight) (T_GUI_HDC hdc);
	T_WORD (*GetMaxFontWidth) (T_GUI_HDC hdc);
	T_VOID (*GetTextExtent) (T_GUI_HDC hdc, T_CONST T_BYTE* spText, T_WORD len, T_GUI_Extent* pSize);
//	T_VOID (*GetTabbedTextExtent) (T_GUI_HDC hdc, T_CONST T_BYTE* spText, T_WORD len, T_GUI_Extent* pSize);
	T_WORD (*GetTextCharacterExtra) (T_GUI_HDC hdc);
	T_WORD (*GetTextAboveLineExtra) (T_GUI_HDC hdc);
	T_WORD (*SetTextAboveLineExtra) (T_GUI_HDC hdc, T_WORD extra);
	T_WORD (*GetTextBellowLineExtra) (T_GUI_HDC hdc);
	T_WORD (*SetTextBellowLineExtra) (T_GUI_HDC hdc, T_WORD extra);
	T_WORD (*TextOutLen) (T_GUI_HDC hdc, T_WORD x, T_WORD y, T_CONST T_BYTE* spText, T_WORD len);
	T_VOID (*GetLastTextOutPos) (T_GUI_HDC hdc, T_GUI_Point* pt);
	T_WORD (*DrawTextEx) (T_GUI_HDC hdc, T_CONST T_BYTE* pText, T_WORD nCount,
                T_GUI_Rect* pRect, T_WORD nIndent, T_UWORD nFormat);

#ifdef GUI_FILESUPPORT
	T_WORD (*LoadMyBitmapFromBmpFile)(T_WORD fp, T_GUI_MyBitmap* bmp, T_GUI_Rgb* pal);
	T_WORD (*LoadBitmapFromBmpFile)(T_GUI_HDC hDc,T_GUI_pBitmap pBitmap,T_UBYTE	*spFileName);
	T_WORD (*SaveBmpFileFromMyBitmap)(T_WORD fp, T_GUI_MyBitmap* bmp, T_GUI_Rgb* pal);
	T_WORD (*SaveBmpFileFromBitmap)(T_GUI_HDC hDc,T_GUI_pBitmap pBitmap,T_UBYTE  *spFileName);
#endif /* GUI_FILESUPPORT */

#ifdef GUI_MEMORYSUPPORT
	T_WORD (*LoadMyBitmapFromBmpMemory)(T_CONST T_UBYTE* pData, T_GUI_MyBitmap* bmp, T_GUI_Rgb* pal);
	T_WORD (*LoadBitmapFromBmpMemory)(T_GUI_HDC hDc,T_GUI_pBitmap pBitmap,T_CONST T_UBYTE *pData);
	T_WORD (*SaveBmpMemoryFromMyBitmap)(T_GUI_pBmpBuffer pBuffer,T_GUI_MyBitmap* bmp,T_GUI_Rgb* pal);
	T_WORD (*SaveBmpMemoryFromBitmap)(T_GUI_HDC hDc,T_GUI_pBitmap pBitmap,T_GUI_pBmpBuffer pBuffer);
#endif /* GUI_MEMORYSUPPORT */

	T_VOID (*UnloadBitmap) (T_GUI_pBitmap pBitmap);
	T_WORD (*ExpandMyBitmap)( T_GUI_HDC hDc, T_CONST T_GUI_MyBitmap *pMyBitmap, T_CONST T_GUI_Rgb *pal, T_GUI_pBitmap pBitmap);
	T_VOID (*ExpandMonoBitmap) (T_GUI_HDC hdc, T_WORD w, T_WORD h, T_CONST T_BYTE* bits, T_WORD bits_flow, T_WORD pitch,
                             T_BYTE* bitmap, T_WORD bg, T_WORD fg);
	T_VOID (*Expand4CBitmap)(T_GUI_HDC hdc, T_WORD w, T_WORD h, T_CONST T_BYTE* bits, T_WORD bits_flow, T_WORD pitch,
                            T_BYTE* bitmap, T_CONST T_GUI_Rgb* pal);
	T_VOID (*Expand16CBitmap) (T_GUI_HDC hdc, T_WORD w, T_WORD h, T_CONST T_BYTE* bits, T_WORD bits_flow, T_WORD pitch,
                            T_BYTE* bitmap, T_CONST T_GUI_Rgb* pal);
	T_VOID (*Expand256CBitmap) (T_GUI_HDC hdc, T_WORD w, T_WORD h, T_CONST T_BYTE* bits, T_WORD bits_flow, T_WORD pitch,
                             T_BYTE* bitmap, T_CONST T_GUI_Rgb* pal);
	T_VOID (*CompileRGBBitmap) (T_GUI_HDC hdc, T_WORD w, T_WORD h, T_CONST T_BYTE* bits, T_WORD bits_flow, T_WORD pitch,
                             T_BYTE* bitmap, T_WORD rgb_order);
	T_VOID (*ReplaceBitmapColor) (T_GUI_HDC hdc, T_GUI_pBitmap pBitmap, T_WORD iOColor, T_WORD iNColor);

/*************************************** GIF adn JPG support*****************************************/

#ifdef GUI_FILESUPPORT
	T_WORD (*LoadMyBitmapFromGifFile)(T_WORD fp, T_GUI_MyBitmap* bmp, T_GUI_Rgb* pal);
	T_WORD (*LoadBitmapFromGifFile)(T_GUI_HDC hDc,T_GUI_pBitmap pBitmap,T_UBYTE	*spFileName);
	T_WORD (*ShowDynamicGifFile)(T_GUI_HDC hDc,T_WORD x,T_WORD y,T_WORD w,T_WORD h,T_UBYTE *spNameFile,T_WORD WaitTime);
	T_WORD (*LoadBitmapFromJpgFile)(T_GUI_HDC hDc,T_GUI_pBitmap pBitmap,T_UBYTE	*spFileName);
#endif /* GUI_FILESUPPORT */

#ifdef GUI_MEMORYSUPPORT
	T_WORD (*LoadMyBitmapFromGifMemory)(T_CONST T_UBYTE* pArray, T_GUI_MyBitmap* Bmp, T_GUI_Rgb* Pal);
	T_WORD (*LoadBitmapFromGifMemory)(T_GUI_HDC hDc,T_GUI_pBitmap pBitmap,T_CONST T_UBYTE *pData);
	T_WORD (*ShowDynamicGifMemory)(T_GUI_HDC hDc,T_WORD x,T_WORD y,T_WORD w,T_WORD h,T_CONST T_UBYTE *pData,T_WORD WaitTime);
	T_WORD (*LoadBitmapFromJpgMemory)(T_GUI_HDC hDc,T_GUI_pBitmap pBitmap,T_GUI_pBmpBuffer pBuffer);
#endif /* GUI_MEMORYSUPPORT */

	T_WORD (*LoadMyBitmapFromJpgMemory)(T_GUI_pBmpBuffer pBuffer, T_GUI_MyBitmap* Bmp, T_GUI_Rgb* Pal);

	T_VOID 	(*PutImageArea)(T_GUI_HDC hdc,T_WORD x,	T_WORD y,T_WORD w,T_WORD h,	T_UBYTE *buf );		//新增函数:快速帖图

//==================GuiExt.A 开始==================
	T_GUI_pLogFont (*SetHdcFont)(T_GUI_HDC hdc,unsigned char FontTypeIndex);			//sss
	unsigned char (*GetHdcFont)(void);
	T_BOOL (*SetSysFont)(unsigned char FontTypeIndex);
//	unsigned char (*GetShiftKeyState)(void);
	void (*ClrScr)(void);
//	unsigned char (*ScanCode2AscLwr)(unsigned char ScanCode);
//	unsigned char (*ScanCode2AscUpr)(unsigned char ScanCode);

//==================GuiExt.A 结束==================

//================== Ime.a 开始==================
	void (*InitIme)(void);							//输入法系统初始化:只要系统启动时调用一次即可.
	T_BOOL	(*OpenImeWindow)(T_GUI_HWND);
	void (*CloseIMEWindow)(void);						//关闭输入法
	void (*SetCurIme)(int);						//设置输入类型
	int	 (*GetCurIme)(void);
	void (*SetImeFilter)(int);
	int	 (*GetImeFilter)(void);
	//int	 (*SetCurIMEStatus)(int);
	//int  (*GetCurIMEStatus)(void);
	void (*GetImeWindowRect)(T_GUI_pRect);

//================== Ime.a 结束==================


//================== GuiDrv.a 开始==================新增的时间,日期函数==============
	void (*InitSystemRTC_Clock)(void);
	void (*SetCurrDateTime)(TimeInfo timeinfo ,DateInfo dateinfo);
	void (*GetCurrDateTime)(TimeInfo *timeinfo ,DateInfo *dateinfo );
	void (*dummy)(void);
	void (*DisableAlarmTime)(void);
	unsigned char (*GetWeek)(void);

//================== GuiDrv.a 结束==================新增的时间,日期函数==============

//========游戏相关部分 开始,在gui.a中实现=====================
	T_WORD (*SysShowPicV)(T_WORD x ,T_WORD y ,T_WORD width,T_WORD height,	T_BYTE* pic,T_BYTE* VscrAddr,unsigned char mode);
	T_VOID (*SysShowPicS)(T_GUI_HDC hdc,T_WORD x ,T_WORD y ,T_WORD width,T_WORD height,T_BYTE* pic,unsigned char mode);
	T_VOID (*ReverseScr)(T_GUI_HDC hdc,T_WORD x1 ,T_WORD y1 ,T_WORD x2 ,T_WORD y2 );
	T_BOOL (*GetPartPicData)(T_WORD width,T_WORD height,T_WORD x1,T_WORD y1,T_WORD x2,T_WORD y2,T_BYTE* SrcBuf,T_BYTE* DstBuf);
	T_VOID (*SysBltFrame)(T_GUI_HDC hdc,unsigned char *VirtualScr);
	T_VOID (*SysAscii)(T_GUI_HDC hdc,T_WORD x,T_WORD y, unsigned char AscCode, unsigned char *VirtualScr);
	T_VOID (*SysHz)(T_GUI_HDC hdc,T_WORD x,T_WORD y,U16 hzcode,unsigned char *VirtualScr);
	T_VOID (*SysPrintString)(T_GUI_HDC hdc,T_WORD x,T_WORD y,unsigned char *strBuf,unsigned char *VirtualScr);
//========游戏相关部分 结束,在gui.a中结束=====================

//========扩展函数 ,在gui.a中 开始=====================
	T_VOID  (*GetHdcTabbedFontTextExtent)(T_GUI_HDC hdc, T_CONST T_BYTE *spText, T_GUI_Extent* pSize);
	T_VOID  (*ClearRect)(T_GUI_HDC hdc,T_WORD x1 ,T_WORD y1 ,T_WORD x2 ,T_WORD y2 );

	void (*SetBrightness)(unsigned char nBrightness);
	unsigned char (*GetBrightness)(void);

//========扩展函数 ,在gui.a中结束=====================



//================== GuiDrv.a 结束==================新增函数: 游戏组合键,键盘禁止,使能==============

//	int  (*rt_guiGetIMETpye)();							//得到当前输入法类型

//============================================================================
	void (*Help)(T_GUI_HWND hWnd,unsigned char * helpStr);	//帮助1
//	T_GUI_HWND (*SaveIMEWindowInfo)();						//保存当前输入法状态:存储当前输入法信息:  返回0 没有输入法;  1有输入法
//	T_GUI_HWND (*RestoreIMEWindowInfo)();					//根据上次 fnGUI_SaveIMEWindowInfo() 来恢复输入法信息
//	T_WORD (*MessageBox1)( T_GUI_HWND hParentWnd, T_CONST T_BYTE* pszText, T_CONST T_BYTE* pszCaption, T_UWORD dwStyle, T_UWORD curSelect );

//==============================================================================
//	int (*SetAlarmTimeEx)(unsigned char SecondData, unsigned char MinuteData, unsigned char HourData,
//		unsigned char DateData, unsigned char MonthData, unsigned short YearData,	unsigned char alarmType);

//=====================filedialog======================================
	T_WORD 	(*FileDialog)(const T_GUI_HWND hWHosting , const  T_GUI_pFileDlgInf  pFileDlgInf);
	void  	(*FDlg_MemFree)(T_GUI_pFileDlgFPath pHead);
	int 	(*FDlg_GetPathNameLen)(const T_GUI_FileDlgFPath* pHead) ;
	int 	(*FDlg_GetPathName)(char* fpath, const T_GUI_FileDlgFPath* pHead  ) ;
	int	 	(*FDlg_GetFileName)(char*fname, const T_GUI_FileDlgFPath* pHead);
	int 	(*FDlg_GetFileExt)(char* fext, const T_GUI_FileDlgFPath* pHead);
	int 	(*FDlg_GetFileTitle)(char* ftitle, const T_GUI_FileDlgFPath* pHead);
	int  	(*FDlg_GetStatPosition)(const T_GUI_FileDlgFPath* pHead);
	int 	(*FDlg_GetNextPathName)(char* fpath);
	int 	(*FDlg_GetNextPathNameLen)();
	const T_GUI_FileDlgFPath* (*FDlg_GetFPathHead)(void);
	void 	(*FileDlgInit)(void);

//======================Dsys Ext 2======================================

	T_WORD 	(*Menu)(MenuInfo *pmenuinfo );
	T_UWORD (*GetOsVersion)();
	T_WORD 	(*PutImage)(T_GUI_HDC hdc,  T_WORD x, T_WORD y , T_WORD width, T_WORD height, const U16 id);
	T_WORD (*GetImageHeaderInfo)(BMP_HEADER *pbmp_header, const U16 id);
	void	(*EnableKeyBoard)(void);
	void	(*DisableKeyBoard)(void);
	T_VOID 	(*PutSubImageArea)(T_GUI_HDC hdc ,T_WORD x ,T_WORD y ,T_WORD w ,T_WORD h ,T_UBYTE  *buf ,T_WORD delta_x ,T_WORD delta_y) ;
	T_GUI_HWND (*FindActiveWindow)(void);
	T_VOID (*ShowStatusBarAndDesktop)(T_BOOL bStatusDisplay,T_BOOL bDesktopDisplay);
	void (*dummy01)(void);
	T_VOID (*ReverseRect)(	T_GUI_HWND	hwnd,T_UWORD		x,T_UWORD		y,T_UWORD		w,T_UWORD		h);
	SliderCtrl*	(*slider_create)			(	T_UWORD				dwStyle,
										T_CONST T_GUI_Rect*	pRect,
										T_CONST T_UBYTE*	pBgPic,
										T_CONST T_GUI_Rect*	prtThumb,
										T_CONST T_UBYTE*	pThumbPicNormal,
										T_CONST T_UBYTE*	pThumbPicDown,
										T_GUI_HWND			hParentWnd,
										T_UWORD				nID);
//======================mp3======================================
	Mp3_BackPlay_Struct* (*GetBackPlayStruct)(void) ;
	int		(*Back_PlayFinishedProc)(AUDIOHANDLE handle, int errno)		;
//======================usermanage======================================
//	int (*User_GetUserFolder)(char* folderpath, unsigned long  buflen);
//	void (*User_GetUserLoginInfo)(LoginInf * login);

	int (*User_GetUserFolder_dummy)(void);
	void (*User_GetUserLoginInfo_dummy)(void);

//=====================sysset=======================================
	T_BOOL (*SetToDefaultValue)();
 	T_BOOL (*Backlight_Set)(U8 nMinute, T_BOOL a);
  	U8 (*Backlight_Get)();
	T_BOOL (*Brightness_Set)(U8 nVar, T_BOOL a);
	U8 (*Brightness_Get)();
	T_BOOL (*Speech_Set)(U8 nVar, T_BOOL a);
	U8 (*Speech_Get)();
	T_BOOL (*MusicVoice_Set)(U8 nVar, T_BOOL a);
	U8 (*MusicVoice_Get)();
	T_BOOL (*SpeechOC_Set)( T_BOOL  bVar, T_BOOL a);
	T_BOOL  (*SpeechOC_Get)();
	T_BOOL (*MusicVoiceOC_Set)( T_BOOL bVar, T_BOOL a);
	T_BOOL (*MusicVoiceOC_Get)();
	U8 (*ChangePage_Get)();
	U8 (*AutoShutDown_Get)();
	T_BOOL (*AutoCloseLcd_Set)(U8 nVar, T_BOOL a);
	U8 (*AutoCloseLcd_Get)();
	T_BOOL (*ChangePage_Set)(U8 nVar, T_BOOL a);
	T_BOOL (*AutoShutDown_Set)(U8 nVar, T_BOOL a);
	T_BOOL (*InitSetting)();
	T_BOOL (*KeyVoiceOC_Set)( T_BOOL bVar, T_BOOL a);
	T_BOOL (*KeyVoiceOC_Get)();
//=====================time=======================================
	T_WORD	(*GetNewestAlarmInfo)(void);

//================== GuiDrv.a 开始==================新增函数: 游戏组合键,键盘禁止,使能==============
	unsigned char (*ScanKeyForGameComboKeys)(unsigned char *KeyBuf);
//====================dbg=mem======================
	int (*_memsize)() ;
	void (*_meminfo)(unsigned char * DisStr) ;
//====================uart======================
	int (*_uartopen)(T_GUI_HWND hWnd, int nMode, int nBaud, int nParity);
	void (*_uartclose)(void);
	int (*_uartread)(unsigned char* pBuf, int nBytesToRead, int* pBytesRead);
	int (*_uartwrite)(const unsigned char* pBuf, int nBytesToWrite, int* pBytesWritten);
	int (*_uartgetreceiveddatasize)(void);
	T_GUI_HWND (*_uartgetowner)(void);

	int (*_IsHalfHz)(unsigned char *str, T_WORD offset) ;
	int (*ResumeIme)(void);
	void (*ResetAutoCloseTimer)(void);
	void (*ResetAutoCloseLCD)(void);
	void (*ResetAutoCloseLED)(void);
	T_WORD (*Own_PopuMenu)(PopuMenuInfo *pPMenuInfo ,T_GUI_HWND* hWnd_Own, T_GUI_HWND  hosting);
	Mp3_ChildHWnd* (*GetChildHWnd)(void);

	U8 (*SaveScreen)(void) ;
	U8 (*RestoreScreen)(void) ;

	U16	(*GetScrWidth)();
	U16	(*GetScrHeight)();

	T_VOID (*SetLandscape)(int dir);
	int (*GetLandscape)(void);

	U8	(*JudgeUser)() ;
	T_VOID (*_SearchAllDownloadApp)();

	T_VOID (*RectReverse)(T_GUI_HWND	hwnd, int x,int y,int w,int h) ;

	void	(*DisableGUITimer)(void);
	void	(*EnableGUITimer)(void)	;

	int (*get_used_handle)(void) ;

	void (*EnableStandBy)(U8 benable) ;
	void (*Help2)(T_GUI_HWND hWnd,unsigned char * helpStr);	//帮助2

	//dbg heap
	void (*_trace_init)(void);
	void (*_trace_start)(void);
	void (*_trace_stop)(void);
	int* (*_trace_display)(void);

	T_WORD (*FastTextOutLen)(T_GUI_HDC hdc ,T_WORD x ,T_WORD y ,  T_BYTE* spText ,T_WORD len,unsigned char mode);

	U8 (*JudgeStandBy)(void) ;
	void	(*AttachEnable)(U8 state) ;
	T_BOOL	(*GetBacklightStatus)();

	int		(*IsSystemLowPower)();

	int		(*Mp3_LyricProc)(const LYRICTAG *plrc);

	void	(*GUI_LED)(U8 oc);

	T_VOID	(*DisplayBacklightStatus)(T_BOOL Open);
	T_BOOL	(*IsStatusBarShown)();

	T_WORD (*Timesetup)(void) ;

	T_WORD (*WaitPainted)(T_GUI_HWND hWnd)	;

	void (*_TickTimerOpen)();
	unsigned long (*_TickGetCount)();
	unsigned long (*_TickTimerClose)();

	void (*SYS_InfoTip)(U8 index) ;

	void (*Sys_ClearRepeatMsg)(void);

}T_GUI_RelocationTable;


#endif


