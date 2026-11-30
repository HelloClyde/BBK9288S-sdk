/********************************************************************
* 文件名称：D300 输入法头文件
*
* 说    明：中文输入法占五行, 其他占三行
*
*********************************************************************/

#ifndef D300_IME_H
#define D300_IME_H

#ifndef IME_SHOUXIE_DEBUG
#define  IME_SHOUXIE_DEBUG   //用来控制调试时,在输入法选择列表中显示手写输入项,下单版中不显示
#endif

#ifndef IME_DEBUG
//#define IME_DEBUG
#endif
# define IME_FILE_PATH "a:\\系统\\数据\\ime.bin"


//输入法过滤控制宏
#ifdef  IME_SHOUXIE_DEBUG
# define IME_NONE		0x00			//无
# define IME_ENGLISH	0x01			//英文			1101,0001
# define IME_PINYIN		0x02			//拼音
# define IME_WUBI		0x04			//五笔
# define IME_BIHUA		0x08			//笔划
# define IME_SHUZI		0x10			//数字
# define IME_FUHAO		0x20			//符号
# define IME_SHOUXIE	0x40			//手写
# define IME_QPSHOUXIE	0x80			//全屏
# define IME_GUAN		0x100			//关闭
# define IME_ALL		0xffff			//全部便能
# define IME_LIANXIANG	0x55			//全部便能
#else
# define IME_NONE		0x00			//无
# define IME_ENGLISH	0x01			//英文			1101,0001
# define IME_PINYIN		0x02			//拼音
# define IME_WUBI		0x04			//五笔
# define IME_BIHUA		0x08			//笔划
# define IME_SHUZI		0x10			//数字
# define IME_FUHAO		0x20			//符号
# define IME_GUAN		0x40			//关闭
# define IME_SHOUXIE	0				//手写
# define IME_QPSHOUXIE	0				//全屏

# define IME_ALL		0xffff			//全部便能
# define IME_LIANXIANG	0x55			//全部便能
#endif
#ifdef	DL_DOWN

#define		fnGUI_InitIme	 			(*tpDL_GUITable->InitIme)							//输入法系统初始化:只要系统启动时调用一次即可.
#define		fnGUI_OpenImeWindow			(*tpDL_GUITable->OpenImeWindow)
#define		fnGUI_CloseIMEWindow		(*tpDL_GUITable->CloseIMEWindow)						//关闭输入法
#define		fnGUI_SetCurIme				(*tpDL_GUITable->SetCurIme)						//设置输入类型
#define		fnGUI_GetCurIme				(*tpDL_GUITable->GetCurIme)
#define		fnGUI_SetImeFilter			(*tpDL_GUITable->SetImeFilter)
#define		fnGUI_GetImeFilter			(*tpDL_GUITable->GetImeFilter)
#define		fnGUI_GetImeWindowRect		(*tpDL_GUITable->GetImeWindowRect)
#define		fnGUI_ResumeIme				(*tpDL_GUITable->ResumeIme)
#define     fnGUI_IsImeWindowOpen		(*tpDL_GUITable->IsImeWindowOpen)
#else

//d300 输入法函数
void	fnGUI_InitIme(void);				//系统初始化,系统调用一次就行了
T_BOOL	fnGUI_OpenImeWindow(T_GUI_HWND);			//打开输入法
void	fnGUI_CloseIMEWindow(void);			//关闭输入法
void	fnGUI_SetCurIme(int type);			//设置打开输入法窗口时默认输入法类型
int		fnGUI_GetCurIme(void);				//得到当前输入法
void	fnGUI_SetImeFilter(int filter);		//设置输入法过滤参数
int		fnGUI_GetImeFilter(void);			//得到当前输入法过滤参数
void	fnGUI_GetImeWindowRect(T_GUI_pRect pRect);	//得到当前输入法的rect信息
int 	fnGUI_ResumeIme(void);					//恢复输入法
T_BOOL  fnGUI_IsImeWindowOpen(void);				//判断输入法窗口是否打开,=TRUE 打开 = Fasle 没有

#endif

#endif 