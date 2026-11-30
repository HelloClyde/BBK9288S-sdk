/*************************************************************************************/
/*                           Slider Control by fanoble                               */
/*                               Dec 9th, 2005                                       */
/*************************************************************************************/

#ifndef		_SLIDERCTRL_H_
#define		_SLIDERCTRL_H_

#define		SLIDER_CTRL_NAME		"SLIDERCTRL"

#define		TBS_AUTOTICKS			0x0001
#define		TBS_VERT				0x0002
#define		TBS_HORZ				0x0000
#define		TBS_TOP					0x0004
#define		TBS_BOTTOM				0x0000
#define		TBS_LEFT				0x0004
#define		TBS_RIGHT				0x0000
#define		TBS_BOTH				0x0008
#define		TBS_NOTICKS				0x0010
#define		TBS_ENABLESELRANGE		0x0020
#define		TBS_FIXEDLENGTH			0x0040
#define		TBS_NOTHUMB				0x0080
#define		TBS_TOOLTIPS			0x0100

typedef struct tagSliderCtrl
{
	// member varible
	T_GUI_HWND			m_hwnd;			// 对应窗口句柄
	T_UWORD				m_dwStyle;		// 样式
	int					m_nThumbState;
	T_CONST T_UBYTE*	m_pBgPic;
	T_CONST T_UBYTE*	m_pThumbPicNormal;
	T_CONST T_UBYTE*	m_pThumbPicDown;
	T_UWORD				m_nID;
	int					m_nPos;			// 当前位置
	int					m_nLineSize;	// 行大小
	int					m_nPageSize;	// 页大小
	int					m_nRangeMax;	// 最大范围
	int					m_nRangeMin;	// 最小范围
	int					m_nRangeDelta;
	int					m_nChannelWidth;
	int					m_nSelStart;	// 选择起始
	int					m_nSelEnd;		// 选择结束
	T_UWORD				m_dwNumTics;	// 标志个数
	T_UWORD*			m_pTicArray;	// 标志数组
	T_GUI_Rect			m_rtChannel;
	T_GUI_Rect			m_rtThumb;
	T_BOOL				m_bEnable;

	void		(*Destroy)			(struct tagSliderCtrl* pthis);

	int			(*GetLineSize)		(struct tagSliderCtrl* pthis);
	int			(*SetLineSize)		(struct tagSliderCtrl* pthis, int nSize);
	int			(*GetPageSize)		(struct tagSliderCtrl* pthis);
	int			(*SetPageSize)		(struct tagSliderCtrl* pthis, int nSize);
	int			(*GetRangeMax)		(struct tagSliderCtrl* pthis);
	int			(*GetRangeMin)		(struct tagSliderCtrl* pthis);

	void		(*GetRange)			(struct tagSliderCtrl* pthis, int* pMin, int* pMax);
	void		(*SetRangeMin)		(struct tagSliderCtrl* pthis, int nMin, T_BOOL bRedraw);
	void		(*SetRangeMax)		(struct tagSliderCtrl* pthis, int nMax, T_BOOL bRedraw);
	void		(*SetRange)			(struct tagSliderCtrl* pthis, int nMin, int nMax, T_BOOL bRedraw);
	void		(*GetSelection)		(struct tagSliderCtrl* pthis, int* pMin, int* pMax);
	void		(*SetSelection)		(struct tagSliderCtrl* pthis, int nMin, int nMax);
	void		(*GetChannelRect)	(struct tagSliderCtrl* pthis, T_GUI_Rect* lprc);
	void		(*GetThumbRect)		(struct tagSliderCtrl* pthis, T_GUI_Rect* lprc);

	int			(*GetPos)			(struct tagSliderCtrl* pthis);
	void		(*SetPos)			(struct tagSliderCtrl* pthis, int nPos);
	T_UWORD		(*GetNumTics)		(struct tagSliderCtrl* pthis);
	T_UWORD*	(*GetTicArray)		(struct tagSliderCtrl* pthis);
	int			(*GetTic)			(struct tagSliderCtrl* pthis, int nTic);
	int			(*GetTicPos)		(struct tagSliderCtrl* pthis, int nTic);
	T_BOOL		(*SetTic)			(struct tagSliderCtrl* pthis, int nTic);
	void		(*SetTicFreq)		(struct tagSliderCtrl* pthis, int nFreq);
	T_GUI_HWND	(*GetBuddy)			(struct tagSliderCtrl* pthis, T_BOOL fLocation);
	T_GUI_HWND	(*SetBuddy)			(struct tagSliderCtrl* pthis, T_GUI_HWND hBuddy, T_BOOL fLocation);

	void		(*ClearSel)			(struct tagSliderCtrl* pthis, T_BOOL bRedraw);
	void		(*VerifyPos)		(struct tagSliderCtrl* pthis);
	void		(*ClearTics)		(struct tagSliderCtrl* pthis, T_BOOL bRedraw);
	void		(*Enable)			(struct tagSliderCtrl* pthis);
	void		(*Disable)			(struct tagSliderCtrl* pthis);
} SliderCtrl;


#ifdef	DL_DOWN
#define	Slider_Create	(*tpDL_GUITable->slider_create)

#else

T_BOOL		RegisterSliderCtrl		(T_VOID);
T_VOID		UnregisterSliderCtrl	(T_VOID);
SliderCtrl*	Slider_Create			(	T_UWORD				dwStyle,
										T_CONST T_GUI_Rect*	pRect,
										T_CONST T_UBYTE*	pBgPic,
										T_CONST T_GUI_Rect*	prtThumb,
										T_CONST T_UBYTE*	pThumbPicNormal,
										T_CONST T_UBYTE*	pThumbPicDown,
										T_GUI_HWND			hParentWnd,
										T_UWORD				nID);
#endif	//DL_DOWN

#endif		// _SLIDERCTRL_H_

/*************************************************************************************/
/*                               E N D  O F  F I L E                                 */
/*************************************************************************************/