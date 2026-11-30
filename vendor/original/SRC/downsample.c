#include	"dsys.h"

#define		APP_TITLE			"AppDemo"

#define		MAX_APP_FILE		100
#define		MAX_PATH_DEPTH		100
#define		MSG_APP_LST_CLICK	(MSG_USER + 27)

static char*		ppFileName[MAX_APP_FILE];
static char			nFileAttrib[MAX_APP_FILE];
static int			nFolderSel[MAX_PATH_DEPTH];
static int			nFolderSP;
static int			f_cnt;
static T_GUI_HWND	hMainWnd;

static const char str_app_help[] =
"APP Help\n"
"-----------------\n"
".................\n";

static
int flist_init(void)
{
	f_cnt     = 0;
	nFolderSP = 0;

	memset(ppFileName,  0, sizeof(char*) * MAX_APP_FILE);
	memset(nFileAttrib, 0, sizeof(char)  * MAX_APP_FILE);
	memset(nFolderSel,  0, sizeof(int)   * MAX_PATH_DEPTH);
	return 0;
}

static
int flist_find(T_GUI_HWND hlist)
{
	struct ffblk	f;
	int				res;
	char*			p_curd;

	f_cnt = 0;

	p_curd = fs_getcwd(0, 512);
	if (p_curd)
	{
		//fnGUI_MessageBox(0, p_curd, 0, MB_OK);
		if (strcmp("\\", p_curd))
		{
			if (ppFileName[f_cnt] = malloc(4))
			{
				strcpy(ppFileName[f_cnt], "..");
				nFileAttrib[f_cnt] = DA_DIR;
				fnGUI_SendMessage(hlist, MSG_LB_ADDSTRING, 0, (T_GUI_LPARAM)"<·µ»Ø>");
				f_cnt++;
			}
		}
		free(p_curd);
	}

	res = fs_findfirst("*.*", DA_HIDDEN | DA_SYSTEM | DA_DIR, &f);

	while (0 == res)
	{
		int		len = strlen(f.ff_name) + 1;

		if (ppFileName[f_cnt] = malloc(len))
		{
			char*	p;

			strcpy(ppFileName[f_cnt], f.ff_name);
			nFileAttrib[f_cnt] = DA_DIR;

			if (p = malloc(len + 2))
			{
				sprintf(p, "[%s]", f.ff_name);
				fnGUI_SendMessage(hlist, MSG_LB_ADDSTRING, 0, (T_GUI_LPARAM)p);
				free(p);
			}

			f_cnt++;
		}

		res = fs_findnext(&f);
	}

	fs_findclose(&f);

	res = fs_findfirst("*.*", DA_HIDDEN | DA_SYSTEM, &f);

	while (0 == res)
	{
		if (ppFileName[f_cnt] = malloc(strlen(f.ff_name) + 1))
		{
			strcpy(ppFileName[f_cnt], f.ff_name);
			nFileAttrib[f_cnt] = 0;

			fnGUI_SendMessage(hlist, MSG_LB_ADDSTRING, 0, (T_GUI_LPARAM)ppFileName[f_cnt]);

			f_cnt++;
		}

		res = fs_findnext(&f);
	}

	fs_findclose(&f);

	res = fs_findfirst("*.*", DA_HIDDEN | DA_SYSTEM, &f);

	while (0 == res)
	{
		if (ppFileName[f_cnt] = malloc(strlen(f.ff_name) + 1))
		{
			strcpy(ppFileName[f_cnt], f.ff_name);
			nFileAttrib[f_cnt] = 0;

			fnGUI_SendMessage(hlist, MSG_LB_ADDSTRING, 0, (T_GUI_LPARAM)ppFileName[f_cnt]);

			f_cnt++;
		}

		res = fs_findnext(&f);
	}

	fs_findclose(&f);

	return 0;
}

static
int flist_release(T_GUI_HWND hlist)
{
	int		i;

	for (i = 0; i < f_cnt; i++)
		free(ppFileName[i]);

	fnGUI_SendMessage(hlist, MSG_LB_RESETCONTENT, 0, 0);

	f_cnt = 0;

	return 0;
}

T_MODULE
T_WORD WaitPainted(T_GUI_HWND hWnd)
{
#if		0
	T_GUI_Msg	Msg;
	int			is_painted = 0;

	while (fnGUI_GetMessage(&Msg, hWnd))
	{
		fnGUI_TranslateMessage(&Msg);
		fnGUI_DispatchMessage(&Msg);

		if (is_painted) break;
		if (MSG_PAINT == Msg.message) is_painted = 1;
	}
#endif
	return 0;
}

T_MODULE
void DoSth(T_GUI_HWND hlist, int sel)
{
	if (-1 != sel)
	{
		if (f_cnt)
		{
			if (DA_DIR == nFileAttrib[sel])
			{
				int		is_go_parent = 0;

				// dir
				if (0 == sel)
					if (0 == strcmp("..", ppFileName[0]))
						is_go_parent = 1;

				if (0 == fs_chdir(ppFileName[sel]))
				{
					if (is_go_parent)
						sel = nFolderSel[--nFolderSP];
					else
						nFolderSel[nFolderSP++] = sel;

					flist_release(hlist);
					flist_find(hlist);

					fnGUI_SendMessage(hlist, MSG_LB_SETCURSEL, 0, 0);

					if (is_go_parent)
						fnGUI_SendMessage(hlist, MSG_LB_SETCURSEL, sel, 0);
				}
			}
			else
			{
				// file
				{
					int ret;

//					ret = Foo(ppFileName[sel]);
					fnSys_ClearRepeatMsg();
				}

				fnGUI_ThrowAwayMessages(hMainWnd);
			}
		}
	}
}

T_MODULE
T_WORD TestWinProc(T_GUI_HWND hWnd, T_WORD message, T_GUI_WPARAM wParam, T_GUI_LPARAM lParam)
{
	static T_GUI_HWND		hlist;
	static T_GUI_LogFont*	pFnt12 = 0;

	switch (message) 
	{
		case MSG_CREATE:
			hlist = fnGUI_CreateWindow(	CTRL_LISTBOX,
										"AppFileList",
										WS_THINFRAME | WS_VISIBLE | WS_VSCROLL | STY_LB_NOTIFY,
										0,
										0, 0,
										160, 179,
										hWnd,
										0);

			pFnt12 = fnGUI_CreateLogFont(	NULL,
											"song",
											"GBK",
											FONT_WEIGHT_REGULAR,
											FONT_SLANT_ROMAN,
											FONT_SETWIDTH_NORMAL,
											FONT_SPACING_CHARCELL,
											FONT_UNDERLINE_NONE,
											FONT_STRUCKOUT_NONE,
											12, 0);

			flist_find(hlist);
			fnGUI_SendMessage(hlist, MSG_LB_SETCURSEL, 0, 0);
			fnGUI_SetFocus(hlist);
			break;

		case MSG_APP_LST_CLICK:
			DoSth(hlist, fnGUI_SendMessage(hlist, MSG_LB_GETCURSEL, 0, 0));
			break;

		case MSG_COMMAND:
			switch (wParam >> 16)
			{
				case SIG_LB_CLICKED:
					WaitPainted(hMainWnd);
					fnGUI_PostMessage(hWnd, MSG_APP_LST_CLICK, 0, 0);
					break;
			}
			break;

		case MSG_KEYDOWN:
			if (SCANCODE_ENTER == LOUHWORD(wParam))
			{
//				fnGUI_PostMessage(hWnd, MSG_APP_LST_CLICK, 0, 0);
			}
			else if (SCANCODE_ESCAPE == LOUHWORD(wParam))
			{
				fnGUI_PostMessage(hWnd, MSG_CLOSE, 0, 0);
			}
			break;

		case MSG_ERASEBKGND:
			return 0;

		case MSG_PAINT: {
			T_GUI_HDC	hdc;
			hdc = fnGUI_BeginPaint(hWnd);
			fnGUI_SelectFont(hdc, pFnt12);
			fnGUI_Draw3DControlFrame(hdc,  0, 179,  79, 199, PIXEL_LIGHTGRAY, FALSE);
			fnGUI_Draw3DControlFrame(hdc, 80, 179, 159, 199, PIXEL_LIGHTGRAY, FALSE);

//			fnGUI_SetPenColor(hdc, PIXEL_LIGHTWHITE);
//			fnGUI_MoveTo(hdc, 0, 178);
//			fnGUI_LineTo(hdc, 159, 178);

			fnGUI_SetBkColor(hdc, PIXEL_LIGHTGRAY);
			fnGUI_TextOut(hdc,  24, 183, "????");
			fnGUI_TextOut(hdc, 100, 183, "HELP");
			fnGUI_EndPaint(hWnd, hdc);
			break;
		}

		case MSG_LBUTTONDOWN:
			{
				int x, y;

				x = LOUHWORD(lParam);
				y = HIUHWORD(lParam);

			}
			break;

		case MSG_HELP:
			fnGUI_Help(hWnd, (unsigned char*)str_app_help);
			//fnGUI_SetFocus(hWnd);
			break;

		case MSG_CLOSE:
			flist_release(hlist);
			fnGUI_DestroyWindow(hlist);
			fnGUI_DestroyMainWindow(hWnd);
			fnGUI_PostQuitMessage(hWnd);
			fnGUI_DestroyLogFont(pFnt12);
			return 0;
	}	

	return fnGUI_DefaultMainWinProc(hWnd, message, wParam, lParam);
}

T_MODULE T_VOID InitCreateInfo(T_GUI_pMainWinCreate pCreateInfo)
{
	pCreateInfo->dwStyle        = WS_VISIBLE | WS_CAPTION;
	pCreateInfo->dwExStyle      = WS_EX_NONE;
	pCreateInfo->spCaption      = APP_TITLE;
	pCreateInfo->hMenu          = 0;
	pCreateInfo->hIcon          = 0;
	pCreateInfo->MainWindowProc = TestWinProc;
	pCreateInfo->lx             = 0;
	pCreateInfo->ty             = 0;
	pCreateInfo->rx             = SCREEN_WIDTH;
	pCreateInfo->by             = 220;
	pCreateInfo->iBkColor       = COLOR_LIGHTWHITE;
	pCreateInfo->dwAddData      = 0;
	pCreateInfo->hHosting       = HWND_DESKTOP;
}

T_WORD App_Main(void)
{
	T_GUI_Msg			Msg;
	T_GUI_MainWinCreate	CreateInfo;

//	fnGUI_EnableStandBy(0);

	flist_init();

	InitCreateInfo(&CreateInfo);

	hMainWnd = fnGUI_CreateMainWindow(&CreateInfo);

	while (fnGUI_GetMessage(&Msg, hMainWnd))
	{
		fnGUI_TranslateMessage(&Msg);
		fnGUI_DispatchMessage(&Msg);
	}

	fnGUI_ThrowAwayMessages(hMainWnd);
	fnGUI_MainWindowCleanup(hMainWnd);

//	fnGUI_EnableStandBy(1);

	return 0;
}
