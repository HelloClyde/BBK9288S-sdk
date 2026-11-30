//guiExt.h
#ifndef _GUI_EXT_H
#define _GUI_EXT_H

#include "audio.h"



#define		PROJECTNAME		"e688"
#define		PROJECTVER		0x100

//
//宏定义区
//
// added by fanoble
#ifndef		NOT_DECLARE_SIZE
extern int g_nWidth;
extern int g_nHeight;
extern int g_nLandscape;
#endif

#define	SCR_LANDSCAPE_NORMAL		0		// 正常
#define	SCR_LANDSCAPE_RIGHT			1		// 右旋
#define	SCR_LANDSCAPE_LEFT			2		// 左旋


//Panel type definition
#ifndef		DL_DOWN
#define SCREEN_WIDTH				g_nWidth
#define SCREEN_HEIGHT				g_nHeight
#endif		//DL_DOWN

#define SCREEN_MAX_WIDTH			240
#define SCREEN_VRAM_SIZE			(160 * 240 / 4)

//
////Panel type definition
//#define SCREEN_WIDTH			160
//#define SCREEN_HEIGHT			240
#define	DISPLAY_BITCOUNT			2


#define	POWERON					0x55	//复位和上电标识
#define	WAKEUP					0xaa	//开机标识
#define	WAKEUP_FLAG				*(volatile unsigned char*)0x3ffb		//判断是开机还是复位


//mfg
#define		SYS_DATA_ADDRESS			0x3FF8		//sram addr
#define		SAVE_BRIGHTNESS_MAX			*(volatile unsigned char*)(SYS_DATA_ADDRESS - 0)
#define		SAVE_BRIGHTNESS_MIN			*(volatile unsigned char*)(SYS_DATA_ADDRESS - 1)
#define		SAVE_BRIGHTNESS_DEFAULT		*(volatile unsigned char*)(SYS_DATA_ADDRESS - 2)
#define		SAVE_LOW_POWER_FULL			*(volatile unsigned char*)(SYS_DATA_ADDRESS - 3)	// 满格
#define		SAVE_LOW_POWER_VOICE		*(volatile unsigned char*)(SYS_DATA_ADDRESS - 4)	// 半格
#define		SAVE_LOW_POWER_NORMAL		*(volatile unsigned char*)(SYS_DATA_ADDRESS - 5)	// 空格
#define		SAVE_LOW_POWER_FORCEDOWN	*(volatile unsigned char*)(SYS_DATA_ADDRESS - 6)	// 闪烁

#define		SDRAM_START_ADDR			0x2000000

#define		LCD_VOL_CONVERT(v)			(unsigned char)(((float)(v) - 18.0f) * 256.0f / 12.0f)

// ======== 系统缺省 参数表 开始 =============
#define		SYS_BRIGHTNESS_MAX			LCD_VOL_CONVERT(25.0f)		// 亮度最大值
#define		SYS_BRIGHTNESS_DEFAULT		LCD_VOL_CONVERT(22.5f)		// 亮度缺省值
#define		SYS_BRIGHTNESS_MIN			LCD_VOL_CONVERT(20.0f)		// 亮度最小值
#define		SYS_DELTA_BRIGHTNESS		(unsigned char)(1.0f * 256.0f / 12.0f)	// 1V

//满格       半格    空格    闪烁    关机
//-------2.6-----2.3-----2.2-----2.0------
#define		SYS_LOW_POWER_BASE			100							// 基准
#define		SYS_LOW_POWER_FULL			(260 - SYS_LOW_POWER_BASE)	// 满格 值  2.6V
#define		SYS_LOW_POWER_VOICE			(230 - SYS_LOW_POWER_BASE)	// 语音低电 值  2.3V
#define		SYS_LOW_POWER_NORMAL		(220 - SYS_LOW_POWER_BASE)	// 常规低电 值  2.2V
#define		SYS_LOW_POWER_FORCE_DOWN	(200 - SYS_LOW_POWER_BASE)	// 强制关机低电 值 2.0V
// ======== 系统缺省 参数表 结束 =============


//自定义消息
#define MSG_IME_STATE				MSG_USER-1				//0x0800		输入法切换消息
#define MSG_HOTKEY			        MSG_USER-2     		 	//系统热键消息
#define MSG_HELP                    MSG_USER-3
#define MSG_SETTING                 MSG_USER-4				//状态条发出的设置消息
#define	MSG_ALARM					MSG_USER-5				//报警消息
#define MSG_SPEAK					MSG_USER-6
#define MSG_IME						MSG_USER-7
#define MSG_BATTERY					MSG_USER-8
#define MSG_IMECHANGE				MSG_USER-9
#define MSG_CALLAP					MSG_USER-10
#define MSG_COM						MSG_USER-11

//dict
#define MSG_DV_SetText      		MSG_USER+10     		/*向DictView窗体发送文本*/
#define MSG_DV_AllScreen    		MSG_USER+11     		/*全屏显示DictView窗体*/
#define MSG_DV_FONTSET      		MSG_USER+12     		/*DictView中用于改变字体大小的消息*/
#define		MSG_DV_CLOSE      		MSG_USER+13    
#define	MSG_DV_CTRL_WORD			MSG_USER+14
//recite
#define MSG_INSERTWORD_TO_DIFFICULTWORD	MSG_USER+15  		//用于在Ebbinghaus挑选难词,插入难词到难词库里面
#define MSG_BROSEWORD 				MSG_USER+16				//用于Ebbinghaus,浏览单词消息
#define MSG_ENTER_BROSERWORD 		MSG_USER+17				//用于Ebbinghaus,进入浏览单词消息
#define MSG_GETDANCIXUHAO  			MSG_USER+18 			//用于Ebbinghaus,获得单词序号
#define MSG_DANCILIULAN    			MSG_USER+19				//用于Ebbinghaus,单词浏览
#define MSG_FILLWORD  				MSG_USER+20   	    	//用于Ebbinghaus,单词填空 
#define MSG_FILLWORD_FINISHED 		MSG_USER+21				//填空单词完毕返回的消息  kjs
#define MSG_RWB_WORD_BROWSE			MSG_USER+22    			//rctview单词浏览
#define MSG_RWB_WORD_FILL			MSG_USER+23   			//单词填空
#define MSG_RWB_WORD_CHOOSEEXP      MSG_USER+24             //选择词义
#define MSG_XUANZE_FINISHED 		MSG_USER+25 			//释义选择完毕返回的消息 
#define MSG_XUANZE_JUDGE   			MSG_USER+26

//录音机
#define		MSG_REC_PLAY_PLAY		MSG_USER+27
#define		MSG_REC_PLAY_STOP		MSG_USER+28
#define		MSG_REC_PLAY_PAUSE		MSG_USER+29
#define		MSG_REC_PLAY_FASTUP		MSG_USER+30
#define		MSG_REC_PLAY_FASTDOWN	MSG_USER+31
#define		MSG_REC_READY_PLAY		MSG_USER+32
#define		MSG_REC_REC_PLAY		MSG_USER+33
#define		MSG_REC_REC_STOP		MSG_USER+34

//MP3
#define		MSG_MP3_PLAY			MSG_USER+35
#define		MSG_MP3_STOP			MSG_USER+36
#define		MSG_MP3_PAUSE			MSG_USER+37
#define		MSG_MP3_GETNEXT			MSG_USER+38
#define		MSG_MP3_FASTUP			MSG_USER+39
#define		MSG_MP3_FASTDOWN		MSG_USER+40

//guidlg.c
#define		MSG_FDLG_CTRLDOWN		MSG_USER+41
#define		MSG_FDLG_CTRLUP			MSG_USER+42
#define		MSG_FDLG_SHIFTDOWN		MSG_USER+43
#define		MSG_FDLG_SHIFTUP		MSG_USER+44
#define		MSG_FDLG_ALLDOWN		MSG_USER+45
#define		MSG_FDLG_ALLUP			MSG_USER+46

#define 	MSG_HIDE_IME_WND		MSG_USER+47				//隐藏输入法窗口
#define		MSG_DICT_RETURN_DIR		MSG_USER+48
#define		MSG_USB_ATTACH			MSG_USER+49
#define		MSG_USB_DETACH			MSG_USER+50

#define MSG_MainInterface_Statusbar_Click_start		MSG_USER +49//点击任务栏的"开始"
#define MSG_MainInterface_Statusbar_Click_Setting	MSG_USER +50//点击任务栏的"设置"
#define MSG_MainInterface_Statusbar_Click_Speak		MSG_USER +51//点击任务栏的"发音"
#define MSG_MainInterface_Statusbar_Click_Ime		MSG_USER +52//点击任务栏的"输入法"
#define MSG_MainInterface_Statusbar_Click_Time		MSG_USER +53//点击任务栏的"时间"
#define MSG_MainInterface_Statusbar_Click_Backlight	MSG_USER +54//点击任务栏的"背光"

#define MSG_UpdateAppList			MSG_USER+55
#define MSG_DV_EnterRSMenu   		MSG_USER+56

#define		SYSTIMER_ID_START			10			//gui定时器分为系统(10~15)和应用(0~9) 。 
#define 	MSGBOX_GUITIMER_NO		12
#define 	TIP_GUITIMER_NO			14

#define		RST_SECOND		55
#define		RST_Minute		0
#define		RST_HOUR		12
#define		RST_DAY			1
#define		RST_MONTH		5
#define		RST_YEAR		2006

#define TP_STATUS_PENUP			(0x3)
#define TP_STATUS_PENDOWN		(0x1)
#define TP_STATUS_PENMOVE		(0x2)

#define		GUI_TIMER_TICK		(25)
#define		TIME_MS(milltime)		((milltime*10)/GUI_TIMER_TICK)

#define 	RTN_OK					1
#define 	RTN_ERR					-1

#define		STATUSBAR_HEIGHT		20
#define		STATUSBAR_WIDTH			SCREEN_WIDTH

#define		MEGICNUM				0x12345678
#define		AP_VMA					(0x2700000 )

#ifndef		_RLS_
#ifdef		WIN32
#		include	"assert.h"
#		define	ASSERT(x)		assert(x)
#else			// WIN32
#		define	ASSERT(x)		
#		define		assert(x)				
#endif			// WIN32
#else			// _RLS_
#		define		ASSERT(x)		
#		define		assert(x)		
#endif			// _RLS_


//电压定义
#define V_Constrast_Min       3		//最低电压
#define V_Constrast_Best      4.8	//最佳电压
#define V_Constrast_Max       5		//最高电压
#define Contrast_Min          70    //亮度起始值
#define Contrast_Max          130    //亮度最大值

#define		FORCE_TYPE			4
#define		VOICE_TYPE			2
#define		NORMAL_TYPE			1
#define		NOPOWER_TYPE		0

//满格       半格    空格    闪烁    关机
//-------2.6-----2.3-----2.2-----2.0------
//#define		FULLVOLT			(2.6/3.3)*(0x3ff)
////#define		EMPTYVOLT			(2.4/3.3)*(0x3ff/2)
////#define		WARNINGVOLT			(2.2/3.3)*(0x3ff/2)
//#define		VOICEVOLT			(2.3/3.3)*(0x3ff)
//#define		NORMALVOLT			(2.2/3.3)*(0x3ff)
//#define		FORCEVOLT			(2.0/3.3)*(0x3ff)
#define		TIME_DETECTVOLT		1							//相当于1～2分钟

//T_VOID fnGUI_ShowBatteryStatus(U8 iBatteryStatus)  参数使用,用于显示于状态栏
#define		BATTERY_NONE		0//0:禁止使用
#define		BATTERY_WARNING		1//1:电量警告
#define		BATTERY_EMPTY		2//2:电量不足
#define		BATTERY_HALF		3//3:半电量                                                                   
#define		BATTERY_FULL		4//4:电量满


#define		FORCECLOSE_INDEX			1
#define		NORMALLOWPOWER_INDEX		2
#define		VOICELOWPOWER_INDEX			3
#define		AUTOPOWEROFF_INDEX			4
#define		STANDBY_INDEX				5
#define		ALARM_INDEX					6
#define		USB_INDEX					7
#define		ABHS_INDEX					8

#define NR_KEYS 9 /*its value temporarily as 128*/

//
//类型定义区
//


typedef struct
{
	U16		stuctsize;			//文件头大小,目前为16byte
	U16		dataoffset;			//数据偏移大小	,目前为16byte
	U8		type;				//暂且为0
	U8		bitcount;			//每像素所点的位数
	U8		compress;			//压缩 暂为0
	U8		attr;				//暂为0				//bit0 - have palette?
	U16		width;				//图片宽度
	U16		height;				//图片高度
	U32		datasize;			//数据大小s
}BMP_HEADER;

typedef struct{
	unsigned short x;
	unsigned short y;
} T_POINT;

typedef		struct		tagTimeInfo
{
	U8 	hour ;
	U8	minute ;
	U8  second ;
	U8  attr ;						//at alarm :bit 0 ~ alarm OC , bit 5~ alarm clock , bit6 ~ sheduler ,bit7 ~ recite
	U16 millsec  ;
	U16 dayfrom1900 ;
}TimeInfo ,*PtrTimeInfo;

typedef		struct		tagDateInfo
{
	U16 year ;
	U8	month ;
	U8	day ;
	U8	week ;
	U8	reserved;
}DateInfo ,*PtrDateInfo;

typedef	struct  menuiteminfotag
{
	char				item_str[20] ;					//表项字符串
	T_GUI_HICON			icon_picdata ;					//表项图标
}MenuItemInfo , *PMenuItemInfo;	

typedef	struct  menuinfotag
{
	long				item_num ;						//表项数
	PMenuItemInfo		pfirstmenuitem ;				//表项数据指针
	char				menucaption[20] ;				//标题
	T_GUI_Rect			rc ;							//区域
	T_GUI_HICON			icon ;							//图标	
	T_UWORD				style ;							//窗口风格
	T_UWORD				defitem ;						//默认选中项，（0～x）
}MenuInfo , *PMenuInfo ;

//    1。块1，标准文件头，128个字节，至少需要包括如下信息，如预留空间不够，可通过dfSize调节。
typedef struct tagDataFileHeadBlk1
{
       unsigned char   dfID[4]           ;//( 4)块的ID
       unsigned long   dfSize            ;//( 4)块长度
       unsigned long   dfFileSize        ;//( 4)数据文件大小
       unsigned char   dfType[4]         ;//( 4)数据类型
       unsigned long   dfVerType         ;//( 4)版本号1：数据版本类型,如背诵数据之
       unsigned long   dfVerHist         ;//( 4)版本号2：数据修改历史
       unsigned char   dfPWType          ;//( 1)加密信息，数据加密方式(把压缩数据也当成一种加密模式)
       unsigned char   dfCodeType        ;//( 1)字库的编码方式，包括简体、繁体、英文、其他
       unsigned char   dfAttr            ;//
       unsigned char   dfVoiceMode       ;//( 1)发音模式，分自带音库和不可自带音库两种
       unsigned char   dfTitle[32]       ;//(32)标题
       unsigned char   dfCorpName[16]    ;//(16)公司名称
       unsigned char   dfReserved[52]    ;//(52)保留位
}DataFileHeadBlk1 , *pDataFileHeadBlk1 ;       



//    1。块1，标准文件头，128个字节，至少需要包括如下信息，如预留空间不够，可通过dfSize调节。
typedef struct tagExeFileHeadBlk1
{
       unsigned char   pfID[4]           ;//( 4)块的ID
       unsigned long   pfSize            ;//( 4)块长度
       unsigned long   pfFileSize        ;//( 4)程序文件大小
       unsigned char   pfType[4]         ;//( 4)程序类型
       unsigned long   pfProjectId       ;//( 4)即立项时定的专案号
       unsigned long   pfOsVersion         ;//( 4)OS版本号
       unsigned long   pfRevision        ;//( 4)OS版本修改记录
       unsigned char   pfAttr[4]         ;//( 4)bit 0-可执行否，bit 7-是否为单独下载项
       unsigned char   pfErrIfor[32]     ;//(32)错误提示信息
       unsigned char   pfCorpName[16]    ;//(16)公司名称
       unsigned long   MagicNum			 ;//
       unsigned long   pfApVersion		 ;//应用程序版本号
       unsigned char   pfReserved[40]    ;//(44)保留位
}ExeFileHeadBlk1 , *pExeFileHeadBlk1 ;

//    2。块2，程序
typedef struct tagExeFileHeadBlk2
{
       unsigned char	dbID[4]  			;//( 4)块的ID
       unsigned long	dbSize   			;//( 4)块数据长度
       unsigned long	BigIconOffset		;//32x32
       unsigned long	BigIconSize			;//32x32
       unsigned long	SmlIconOffset		;//16x16		
       unsigned long	SmlIconSize			;//16x16		
       unsigned long	CodeOffset			;//代码偏移
       unsigned long	CodeSize			;//代码大小
       unsigned long	ResOffset			;//资源偏移
       unsigned long	ResSize				;//资源大小
       unsigned long	DataOffset			;//自定义数据偏移
       unsigned long	DataSize			;//自定义数据大小
       unsigned char    Title[80]		 	;//标题
}ExeFileHeadBlk2 , *pExeFileHeadBlk2 ;		

typedef struct tagExeFileHead
{
	ExeFileHeadBlk1		blk1 ;
	ExeFileHeadBlk2		blk2 ;
}ExeFileHead , *pExeFileHead;


typedef T_WORD (*PFUN)(T_WORD param);

typedef struct tagAppEntry
{
	char attr ;								//bit0 0->固化,1->下载
	PFUN	pfun ;							//固化的入口 
	char filename[300] ;					//下载的文件名
	char title[32] ;
	T_GUI_HICON hico ;
}AppEntry , pAppEntry ;

typedef struct fileopentag 
{
	char*	strinitdir ;     				//a://b//c
	unsigned char attrib ;					//READONLY .. 
	char*   strfilepath;
}T_GUI_FileOpen , *T_GUI_PtrFileOpen;


//系统设置结构体定义

typedef struct VoiceInfo 
{
	T_BOOL bSpeechOC;						//单词声音开关 默认开
	T_BOOL bMusicVoiceOC;					//音乐声音开关 默认开
	T_BOOL bKeyVoiceOC;						//按键声音开关
	U8     iSpeechPercent;					//单词发音音量,百分之多少 0到99 默认50
	U8	   iMusicVoicePercent;				//音乐发音音量,百分之多少 0到99 默认50
}VoiceInfo;

typedef struct AutoChangeTime 
{
	U8 iPage;								//翻页时间 0到72秒 0表示手动 默认 20秒
}AutoChangeTime;

//结构定义
typedef	struct SysSettingVarInfo
{
	U8 BacklightTime;						//背光设置,单位分. 0表示永久背光 1到120分钟 默认3分钟
	U8 ReadSpeed;							//朗读语速 0:慢速 1:正常 2:快速 默认正常
	U8 Brightness;							//屏幕亮度 0到60 默认30
	VoiceInfo voice;						//声音信息,包含单词及音乐声音设置 
	AutoChangeTime AutoChange;				//自动翻页换行
	U8 AutoShutDown;						//自动关机时间, 1到120分钟 默认3分钟
	U8 AutoCloseLcd;						//自动关屏时间, 1到30分钟 默认5分钟
	U8 TimeToHandwrite;					//手写识别时间 百分之多少秒（0.2到1秒），用的时候请转换为零点几秒
	U8 iShowTipsEveryday;					//显示每日提示中的第几条，第一次默认为第一条，为零则不再提醒
}SysSettingVarInfo;


//mp3背景播放
typedef struct tagFilePath
{
	//char FilePathStr[MP3_MAX_PATH];	
	T_BOOL				bPlay;				//初始化为1 ,在播放时判断不能播放置0
	char				*FilePathStr;		//路径名
	struct tagFilePath	*next;				//指向下一个
	struct tagFilePath	*pre;				//指向上一个

}FilePath,*pFilePath;
//typedef struct tagMp3_BackPlay
//{
//	AUDIOHANDLE		m_audioHandle;
//	char*			m_fPathName;
//	int				m_playEQ;
//	int				m_playMode;
//	int				m_playStatus;
//	FilePath*		m_pFPHead;				//播放链表头
//	FilePath*		m_pFPTell;				//播放链表头
//	FilePath*		m_pCurNote;				//当前播放结点
//	int				count;					//链表中文件个数,(包含有效&无效文件)
//	T_BOOL			m_isBackFlag;			//= 1 后台 = 0 非后台 
//}Mp3_BackPlay_Struct, *pMp3_BackPlay_Struct;

typedef struct  tagMp3_ChildHWnd
{
	 T_GUI_HWND	 m_hwLrc;		//显示歌词窗口句柄
	 T_GUI_HWND	 m_hwList;		//播放列表句柄
	 T_GUI_HWND	 m_hwMain;		//主窗口句柄
	 T_GUI_HWND	 m_hWProgBar;	//进度条句柄
	 T_GUI_HWND	 m_hwVolume ;	//音量条句柄
	 SliderCtrl* m_scVol ;		//音量滑动条
	 SliderCtrl* m_scProgbar ;
}Mp3_ChildHWnd,*pMp3_ChildHWnd;

typedef struct tagMp3_StatusParam
{
//	int		  m_skin_no;			
	FilePath* m_fPHead; 
	FilePath* m_fPTell;
	FilePath* m_pcurNote;
	
	AUDIOHANDLE m_AudioHandle;		//播放歌曲句柄
	AUDIOHANDLE m_dummyHandle;		//虚打开歌曲句柄
	char m_LrcBuf[1025];				//同步歌词指针
	long m_lrclength;
	int	count ;
	int	m_PlayStatus;	//播放状态	
	int	m_PlayMode0;				//播放模式为10s浏览时保存之前的播放模式,当取消10s浏览时自动恢复之前的模式
	int	m_PlayMode;					//播放模式
	int	m_PlayEQ;					//播放效果
	int	m_Volume;					//音量
	long m_TotalTime;				//单位:Ms
	long m_CurTime;					//单位:Ms
	T_BOOL m_bBackPlay;				//后台播放返回
	T_BOOL m_bLRC;					//有同步歌词标志 =1 有 ,= 0 无
	T_BOOL m_bStandBy;				//是否进入过待机 =1 是 =0 否			
}Mp3_StatusParam, Mp3_BackPlay_Struct, *pMp3_StatusParam;

typedef	struct	tagLowPowerVolt
{
	long			fullvolt ;				//				>= 满 
	long			voicevolt ;				//语音低电		>= 半
	long			normalvolt ;			//低电			>= 空
	long			forcevolt ;				//强制关机 		（闪烁）
}LowPowerVolt , *pLowPowerVolt ;

/*
	unsigned char FontTypeIndex		指定字体索引
*/
#define FONT_TYPE_12_NORMAL			0		//12点阵常规字体
#define FONT_TYPE_12_BOLD			1		//12点阵粗体字体
#define FONT_TYPE_12_ITALIC			2		//12点阵斜体字体
#define FONT_TYPE_12_BOLD_ITALIC	3		//12点阵粗斜字体

#define FONT_TYPE_16_NORMAL			4		//16点阵常规字体
#define FONT_TYPE_16_BOLD			5		//16点阵粗体字体
#define FONT_TYPE_16_ITALIC			6		//16点阵斜体字体
#define FONT_TYPE_16_BOLD_ITALIC	7		//16点阵粗斜字体

#define FONT_TYPE_24_NORMAL			8  		//24点阵常规字体
#define FONT_TYPE_24_BOLD			9		//24点阵粗体字体
#define FONT_TYPE_24_ITALIC			10		//24点阵斜体字体
#define FONT_TYPE_24_BOLD_ITALIC	11		//24点阵粗斜字体

#ifdef	DL_DOWN
#define fnGUI_SetHdcFont	(*tpDL_GUITable->SetHdcFont)
#define fnGUI_GetHdcFont	(*tpDL_GUITable->GetHdcFont)
#define fnGUI_SetSysFont	(*tpDL_GUITable->SetSysFont)
#define fnGUI_ClrScr	(*tpDL_GUITable->ClrScr)
#define fnGUI_InitSystemRTC_Clock	(*tpDL_GUITable->InitSystemRTC_Clock)
#define fnGUI_SetCurrDateTime	(*tpDL_GUITable->SetCurrDateTime)
#define fnGUI_GetCurrDateTime	(*tpDL_GUITable->GetCurrDateTime)
#define fnGUI_SetAlarmTime	(*tpDL_GUITable->SetAlarmTime)
#define fnGUI_DisableAlarmTime	(*tpDL_GUITable->DisableAlarmTime)
#define fnGUI_GetWeek	(*tpDL_GUITable->GetWeek)

//========游戏相关部分 开始,在gui.a中实现=====================
#define fnGUI_bbk_SysShowPicV		(*tpDL_GUITable->SysShowPicV)
#define fnGUI_bbk_SysShowPicS		(*tpDL_GUITable->SysShowPicS)
#define fnGUI_bbk_ReverseScr		(*tpDL_GUITable->ReverseScr)
#define fnGUI_bbk_GetPartPicData	(*tpDL_GUITable->GetPartPicData)
#define fnGUI_bbk_SysBltFrame		(*tpDL_GUITable->SysBltFrame)
#define fnGUI_bbk_SysAscii			(*tpDL_GUITable->SysAscii)
#define fnGUI_bbk_SysHz				(*tpDL_GUITable->SysHz)
#define fnGUI_bbk_SysPrintString	(*tpDL_GUITable->SysPrintString)

//========游戏相关部分 结束,在gui.a中结束=====================

#define fnGUI_GetHdcTabbedFontTextExtent	(*tpDL_GUITable->GetHdcTabbedFontTextExtent)
#define fnGUI_ClearRect						(*tpDL_GUITable->ClearRect)

#define fnGUI_bbk_SetBrightness				(*tpDL_GUITable->SetBrightness)
#define fnGUI_bbk_GetBrightness				(*tpDL_GUITable->GetBrightness)
#define fnGUI_Help               			(*tpDL_GUITable->Help)
#define fnGUI_Help2               			(*tpDL_GUITable->Help2)
#define fnGUI_Menu							(*tpDL_GUITable->Menu)
#define fnGUI_GetOsVersion					(*tpDL_GUITable->GetOsVersion)
#define fnGUI_PutImage						(*tpDL_GUITable->PutImage)
#define fnGUI_GetImageHeaderInfo			(*tpDL_GUITable->GetImageHeaderInfo)
#define fnGUI_EnableKeyBoard				(*tpDL_GUITable->EnableKeyBoard)
#define fnGUI_DisableKeyBoard				(*tpDL_GUITable->DisableKeyBoard)
#define fnGUI_PutSubImageArea				(*tpDL_GUITable->PutSubImageArea)
#define fnGUI_FindActiveWindow				(*tpDL_GUITable->FindActiveWindow)
#define fnGUI_bbk_ShowStatusBarAndDesktop	(*tpDL_GUITable->ShowStatusBarAndDesktop)
#define fnGUI_UpdateNewestAlarmInfo			(*tpDL_GUITable->UpdateNewestAlarmInfo)
#define fnGUI_ReverseRect					(*tpDL_GUITable->ReverseRect)
#define Mp3_GetBackPlayStruct				(*tpDL_GUITable->GetBackPlayStruct)
#define Mp3_Back_PlayFinishedProc			(*tpDL_GUITable->Back_PlayFinishedProc)
#define fnGUI_User_GetUserFolder			(*tpDL_GUITable->User_GetUserFolder)
#define	fnGUI_User_GetUserLoginInfo			(*tpDL_GUITable->User_GetUserLoginInfo)
#define	fnTime_GetNewestAlarmInfo			(*tpDL_GUITable->GetNewestAlarmInfo)
#define dbg_memsize							(*tpDL_GUITable->_memsize)
#define dbg_meminfo							(*tpDL_GUITable->_meminfo)

#ifndef	_RLS_
#define dbg_puts							(*tpDL_DictTable->_puts)
#define dbg_printf							(*tpDL_DictTable->_printf)
#else
#define dbg_puts
#define dbg_printf
#endif

#define	fnGUI_ScanKeyForGameComboKeys		(*tpDL_GUITable->ScanKeyForGameComboKeys)
#define	IsHalfHz							(*tpDL_GUITable->_IsHalfHz)
#define	fnGUI_ResetAutoCloseTimer			(*tpDL_GUITable->ResetAutoCloseTimer)
#define	fnGUI_ResetAutoCloseLCD				(*tpDL_GUITable->ResetAutoCloseLCD)
#define	fnGUI_ResetAutoCloseLED				(*tpDL_GUITable->ResetAutoCloseLED)

#define	Mp3_GetChildHWnd					(*tpDL_GUITable->GetChildHWnd)
#define	fnGUI_SaveScreen					(*tpDL_GUITable->SaveScreen)
#define	fnGUI_RestoreScreen					(*tpDL_GUITable->RestoreScreen)

#define	fnGUI_SetLandscape					(*tpDL_GUITable->SetLandscape)
#define	fnGUI_GetLandscape					(*tpDL_GUITable->GetLandscape)
#define	fnGUI_GetScrWidth					(*tpDL_GUITable->GetScrWidth)
#define	fnGUI_GetScrHeight					(*tpDL_GUITable->GetScrHeight)
#define	fnGUI_JudgeUser						(*tpDL_GUITable->JudgeUser)
#define	SearchAllDownloadApp				(*tpDL_GUITable->_SearchAllDownloadApp)
#define	fnGUI_RectReverse					(*tpDL_GUITable->RectReverse)

#define	fnGUI_DisableGUITimer				(*tpDL_GUITable->DisableGUITimer)
#define	fnGUI_EnableGUITimer				(*tpDL_GUITable->EnableGUITimer)

#define	fs_get_used_handle					(*tpDL_GUITable->get_used_handle)
#define	fnGUI_EnableStandBy					(*tpDL_GUITable->EnableStandBy)

#define	heap_trace_init						(*tpDL_GUITable->_trace_init)
#define	heap_trace_start					(*tpDL_GUITable->_trace_start)
#define	heap_trace_stop						(*tpDL_GUITable->_trace_stop)
#define	heap_trace_display					(*tpDL_GUITable->_trace_display)

#define	GUI_TextOutLen						(*tpDL_GUITable->FastTextOutLen)

#define	fnSYS_JudgeStandBy					(*tpDL_GUITable->JudgeStandBy)

#define	fnUSB_AttachEnable					(*tpDL_GUITable->AttachEnable)

/************************************************************************/
/* 获得背光状态:是否打开
孔今生
06.3.3                                                                     */
/************************************************************************/
#define	fnGUI_GetBacklightStatus			(*tpDL_GUITable->GetBacklightStatus)

#define	fnGUI_IsSystemLowPower				(*tpDL_GUITable->IsSystemLowPower)

#define	Mp3_AP_LyricProc					(*tpDL_GUITable->Mp3_LyricProc)

#define	fnGUI_DisplayBacklightStatus		(*tpDL_GUITable->DisplayBacklightStatus)

#define	fnGUI_IsStatusBarShown			(*tpDL_GUITable->IsStatusBarShown)

#define	D300_Timesetup					(*tpDL_GUITable->Timesetup)

#define fnGUI_WaitPainted				(*tpDL_GUITable->WaitPainted)


#define TickTimerOpen					(*tpDL_GUITable->_TickTimerOpen)
#define TickGetCount					(*tpDL_GUITable->_TickGetCount)
#define TickTimerClose					(*tpDL_GUITable->_TickTimerClose)
#define fnSYS_InfoTip					(*tpDL_GUITable->SYS_InfoTip)	
#define fnSys_ClearRepeatMsg			(*tpDL_GUITable->Sys_ClearRepeatMsg)

//函数功能	：关闭和打开背光
//参数		：非0～打开 ， 0～关闭
//返回值	：无
#define	fnGUI_LED							(*tpDL_GUITable->GUI_LED)

#define SCREEN_WIDTH						fnGUI_GetScrWidth()
#define SCREEN_HEIGHT						fnGUI_GetScrHeight()
#else

T_GUI_pLogFont fnGUI_SetHdcFont(T_GUI_HDC hdc,unsigned char FontTypeIndex);
unsigned char fnGUI_GetHdcFont(void);
T_BOOL fnGUI_SetSysFont(unsigned char FontTypeIndex);


/*
函数名称: 	unsigned char DevGetKeyState(unsigned char KeyScanCodeValue)
	功能:	检测指定键是否按下
	参数:	KeyScanCodeValue 指定键的扫描码
	返回:	1:按下		0:没有按下
其他说明:	如果需要检测SHIFT键,请使用另外一个函数: unsigned char fnGUI_GetShiftKeyState(void)
*/
//extern unsigned char DevGetKeyState(unsigned char KeyScanCodeValue);

/*
清屏函数:	fnGUI_ClrScr(void)
	功能:	清除整个LCD
	注意:	本函数数不依赖于任何设备上下文,窗口.
*/
extern  void fnGUI_ClrScr(void);

/*
函数:fnGUI_ScanCode2AscLwr()
扫描码转ASC,把字母键,转成小写字母
*/
//extern unsigned char fnGUI_ScanCode2AscLwr(unsigned char ScanCode);
/*
函数:fnGUI_ScanCode2AscUpr()
扫描码转ASC,把字母键,转成大写字母
*/
//extern unsigned char fnGUI_ScanCode2AscUpr(unsigned char ScanCode);

//========下面是日期,时间相关函数声明,这些函数在 guidrv.a 中实现=============
/*
系统时钟初始化,只要系统上电时调用一次即可.用户不要调用次函数
*/
extern void fnGUI_InitSystemRTC_Clock(void);


/*===========================================================================================
函数:fnGUI_SetCurrDateTime
功能:设置当前的系统日期,时间
参数:
	unsigned char SecondData	[0,59]
	unsigned char MinuteData	[0,59]
	unsigned char HourData		[0,23]
	unsigned short DateData		[1,31]
	unsigned short MonthData	[1,12]
	unsigned short YearData		[1901,2049]

*/
void fnGUI_SetCurrDateTime(TimeInfo timeinfo ,DateInfo dateinfo );

/*==============================================================
函数:fnGUI_GetCurrDateTime
功能:取得当前系统日期,时间
参数:
	unsigned char *pSecondData		返回的秒[0,59]
	unsigned char *pMinuteData		返回的分[0,59]
	unsigned char *pHourData		返回的时[0,23]
	unsigned short *pDateData       返回的日[1,31]
	unsigned short *pMonthData		返回的月[1,12]
	unsigned short *pYearData       返回的年[1901,2049]

*/
void fnGUI_GetCurrDateTime(TimeInfo *timeinfo ,DateInfo *dateinfo );
/*=================================================================
函数:fnGUI_SetAlarmTime
功能:设置闹铃
参数:
	unsigned char SecondData		秒(目前忽略次参数,永远认为是0秒)
	unsigned char MinuteData		分
	unsigned char HourData			时
说明:CPU只支持一组闹铃,如果需要多组闹铃,用户需要自己动态调整
*/

void fnGUI_SetAlarmTime(TimeInfo timeinfo);

/*=================================================================
函数:fnGUI_DisableAlarmTime
功能:禁止闹铃
*/
extern void fnGUI_DisableAlarmTime(void);


/*
函数:	fnGUI_GetWeek
功能:	计算今天是星期几
返回值:
		0---星期一
		1---星期二
		2---星期三
		3---星期四
		4---星期五
		5---星期六
		6---星期日

说明:这个函数直接从CPU的积存器中取得天数.快速.
*/

extern unsigned char fnGUI_GetWeek(void);


//===========下面是游戏接口函数,在Gui.a中实现========================

/*=========================================================================================
函数名称:fnGUI_bbk_SysShowPicV()
说明: 显示图片到虚拟屏幕
参数:
	T_WORD x				x,y-显示图片的屏幕位置(可以为负 超出屏幕请裁剪)
	T_WORD y
	T_WORD width			图片的宽度
	T_WORD height			图片的高度
	T_CONST T_BYTE* pic		整个图片数据首地址
	T_BYTE* VscrAddr		虚拟屏幕指针
	unsigned char mode		显示模式(0-正常 1-与 2-或 3-非)
返回值: 无

说明: 游戏接口函数,对应函数:3、SysShowPicV(short x,short y,short wid,short hgt,unsigned char *pic,unsigned char *vscr,unsigned char mode);

*/
extern T_WORD fnGUI_bbk_SysShowPicV(T_WORD x ,T_WORD y ,T_WORD width,T_WORD height,	T_BYTE* pic,T_BYTE* VscrAddr,unsigned char mode);



/*====================================================================================
函数:	fnGUI_bbk_SysShowPicS()
参数:
	T_GUI_HDC hdc
	T_WORD x ,T_WORD y ,T_WORD width,T_WORD height,T_BYTE* pic,
	unsigned char mode	-显示模式(0-正常 1-与 2-或 3-非)
功能:	显示图片到屏幕
说明:	这是游戏接口函数, 对应 2、SysShowPicS(short x,short y,short wid,short hgt,unsigned char *pic,unsigned char mode);

		输入参数: x,y-显示图片的屏幕位置(可以为负 超出屏幕请裁剪)
返回值  : 无

直接封装 fnGUI_bbk_SysShowPicV 即可实现

*/
extern T_VOID fnGUI_bbk_SysShowPicS(T_GUI_HDC hdc,T_WORD x ,T_WORD y ,T_WORD width,T_WORD height,T_BYTE* pic,unsigned char mode);


/*===============================================================================
函数:	fnGUI_bbk_ReverseScr()
功能:	一块屏幕区域反显
参数:
说明:	反显范围包括x2,y2
*/
extern T_VOID fnGUI_bbk_ReverseScr(T_GUI_HDC hdc,T_WORD x1 ,T_WORD y1 ,T_WORD x2 ,T_WORD y2 );



/*=====================================================================
函数: fnGUI_bbk_GetPartPicData()
说明: 从指定的图片指定区域截取图片数据
参数:
		T_WORD width,T_WORD height,					图片的宽度和高度
		T_WORD x1,T_WORD y1,T_WORD x2,T_WORD y2,	范围,包含右下边缘
		T_BYTE* SrcBuf,								源缓冲区
		T_BYTE* DstBuf								目标缓冲区

返回值  : 1-操作成功		0-操作失败
对应游戏要求:	bool GetPartPicData(U16 pwid,U16 phgt,U16 x1,U16 y1,U16 x2,U16 y2,U8 *sbuf,U8 *abuf)

*/
extern T_BOOL fnGUI_bbk_GetPartPicData(T_WORD width,T_WORD height,T_WORD x1,T_WORD y1,T_WORD x2,T_WORD y2,T_BYTE* SrcBuf,T_BYTE* DstBuf);

/*================================================================
函数: fnGUI_bbk_SysBltFrame()
说明: 将虚拟屏幕拷贝到屏幕
参数:
			T_GUI_HDC hdc,
			unsigned char *VirtualScr		虚拟屏幕指针
返回值: 无
对应游戏要求:	SysBltFrame(unsigned char *VirtualScr);
*/
extern T_VOID fnGUI_bbk_SysBltFrame(T_GUI_HDC hdc,unsigned char *VirtualScr);


/*=================================================================
函数: fnGUI_bbk_SysAscii()
说明: 显示字符串到虚拟屏幕
参数:
		T_GUI_HDC hdc,
		T_WORD x,T_WORD y,			位置
		unsigned char AscCode,		ASC
		unsigned char *VirtualScr	虚拟屏幕指针
返回值  : 无

对应游戏要求:	SysAscii(short x,short y,U8 asccode,unsigned char *VirtualScr)
*/
extern T_VOID fnGUI_bbk_SysAscii(T_GUI_HDC hdc,T_WORD x,T_WORD y, unsigned char AscCode, unsigned char *VirtualScr);

/*==================================================================
函数: fnGUI_bbk_SysHz()
说明: 显示字符串到虚拟屏幕
参数:
		T_GUI_HDC hdc,
		T_WORD x,T_WORD y,		汉字显示的屏幕坐标
		T_WORD hzcode,			汉字码: 低8位是汉字第1码,高8位是第2码:例如: 啊==>0xA1B0
		unsigned char *VirtualScr	-虚拟屏幕指针
返回值  : 无
对应游戏要求:	SysHz(short x,short y,U16 hzcode,unsigned char *VirtualScr)
*/
extern T_VOID fnGUI_bbk_SysHz(T_GUI_HDC hdc,T_WORD x,T_WORD y,U16 hzcode,unsigned char *VirtualScr);


/*==================================================================
函数: fnGUI_bbk_SysPrintString()
说明: 显示字符串到虚拟屏幕
参数:
		T_GUI_HDC hdc,
		T_WORD x,T_WORD y,			汉字显示的屏幕坐标
		unsigned char *strBuf,		字符串buf
		unsigned char *VirtualScr	虚拟屏幕指针
返回值: 无
对应游戏要求:	SysPrintString(short x,short y,unsigned char *strBuf,unsigned char *VirtualScr)
*/
extern T_VOID fnGUI_bbk_SysPrintString(T_GUI_HDC hdc,T_WORD x,T_WORD y,unsigned char *strBuf,unsigned char *VirtualScr);


//===========上面是游戏接口函数,在Gui.a中实现========================

//下面的还没有同步到下载环境
/*
新增函数:fnGUI_GetHdcTabbedFontTextExtent()
功能:取得HDC字体的格式化串宽度
说明:取代 fnGUI_GetSysTabbedFontTextExtent()函数
*/
extern T_VOID  fnGUI_GetHdcTabbedFontTextExtent(T_GUI_HDC hdc, T_CONST T_BYTE *spText, T_GUI_Extent* pSize);

/*
函数: fnGUI_ClearRect(T_GUI_HDC hdc,T_WORD x1 ,T_WORD y1 ,T_WORD x2 ,T_WORD y2 )
功能: 清除屏幕上的一个举行区域
参数:	T_GUI_HDC hdc
		T_WORD x1 ,T_WORD y1 ,T_WORD x2 ,T_WORD y2
说明: 清除的范围包括右下边缘
*/
extern T_VOID  fnGUI_ClearRect(T_GUI_HDC hdc,T_WORD x1 ,T_WORD y1 ,T_WORD x2 ,T_WORD y2 );


/*
函数:fnGUI_bbk_SetBrightness()
功能:设置lcd亮度
参数:
	unsigned char nBrightness   范围[0,255],亮度由小到大
*/
extern void fnGUI_bbk_SetBrightness(unsigned char nBrightness);

/*
函数: fnGUI_bbk_GetBrightness()
功能: 取得上次设置的亮度值
返回值:上次设置的亮度值
*/
extern unsigned char fnGUI_bbk_GetBrightness(void);

/*===========================================================================
//函数: fnGUI_ScanKeyForGameComboKeys(unsigned char *KeyBuf)
//功能: 取得游戏需要的组合键的状态,只有小机器有用.
//参数: unsigned char *KeyBuf,	6个字节的键缓冲区,分别代表下面的6个键的状态	 ;=0 没有键    ;=1 有键
//键状态:
//	Offset	Name
//	+00	right
//	+01	left
//	+02	down
//	+03 up
//	+04 esc	
//	+05 enter
//返回值:
//	0	没有键按下
//	1	有键按下
*/
unsigned char fnGUI_ScanKeyForGameComboKeys(unsigned char *KeyBuf);


//函数功能	：菜单函数
//参数		：pmenuinfo － 菜单信息结构指针
//返回值	：-1 － 无效，0～n － 选中某个item
T_WORD fnGUI_Menu(MenuInfo *pmenuinfo );

//函数功能	：打开文件
//参数		：hWnd 当前主窗口 ， pfileopen － 打开文件所需的信息结构体指针
//返回值	：IDCANCEL   -- 未选中文件 , IDOK	   -- 选中某个文件
//T_WORD fnGUI_FileOpen(T_GUI_HWND hWnd ,  T_GUI_FileOpen  *pfileopen );

//函数功能	：取得当前os版本号
//参数		：无
//返回值	：版本号 － 0X0100
T_UWORD fnGUI_GetOsVersion();

/**************************************************************************************
* 名    称: T_WORD fnGUI_PutImage(T_GUI_HDC hdc,  T_WORD x, T_WORD y , T_WORD width, 
										T_WORD height, const U16 id)
* 功    能: 贴图函数
* 参    数: const T_GUI_HDC hdc				上下文dc
			T_WORD x						起始坐标x
			T_WORD y						起始坐标y
			T_WORD width					图片宽度
			T_WORD height					图片高度
			const U16 id
* 返 回 值:	0	 成功
			-2 堆申请失败
			-1 文件操作失败
			-3 图片位深度不是4
			-4 图片是有压缩的格式
						
*备		注: 应用程
* 修改历史:
*   版本    日期     作者     改动内容和原因
*   ----------------------------------------------------
*   1.0   2005.10.29  龚金华    基本的功能完成
**************************************************************************************/
T_WORD fnGUI_PutImage(T_GUI_HDC hdc,  T_WORD x, T_WORD y , T_WORD width, T_WORD height, const U16 id);

//函数功能	：取得资源中图片信息头
//参数		：返回的图片信息头指针 ， id
//返回值	：是否成功 0 - success , -1 - fail
T_WORD fnGUI_GetImageHeaderInfo(BMP_HEADER *pbmp_header, const U16 id);

//函数功能	：局部贴图
//参数		：delta_x 图片内x方向偏移 ， delta_y 图片内y方向偏移 , 其他参数同putimagearea
//返回值	：无
T_VOID fnGUI_PutSubImageArea(T_GUI_HDC hdc ,T_WORD x ,T_WORD y ,T_WORD w ,T_WORD h ,T_UBYTE  *buf ,T_WORD delta_x ,T_WORD delta_y) ;

//调试用。
#ifndef	_RLS_
int  dbg_puts(const char* str);
int  dbg_printf(const char* fmt, ...);      
#else
#define	dbg_puts
#define	dbg_printf
#endif

//函数功能	：查找并返回焦点窗口
//参数		：无
//返回值	：返回找到的焦点窗口的句柄（注意，只查找非TopMost属性窗口）
T_GUI_HWND fnGUI_FindActiveWindow();

//函数功能	：显示隐藏状态栏或主窗口
//参数		：状态条显示否 ， 主界面显示否
//返回值	：无
T_VOID fnGUI_bbk_ShowStatusBarAndDesktop(T_BOOL bStatusDisplay,T_BOOL bDesktopDisplay);

//函数功能	：更新最新的报警信息
//参数		：无
//返回值	：无
void fnGUI_UpdateNewestAlarmInfo(void);

//函数功能	：反显示矩形
//参数		：
//返回值	：无
T_VOID fnGUI_ReverseRect(	T_GUI_HWND	hwnd,T_UWORD		x,T_UWORD		y,T_UWORD		w,T_UWORD		h) ;

//mp3 背景播放
Mp3_BackPlay_Struct* Mp3_GetBackPlayStruct(void) ; 
int		Mp3_Back_PlayFinishedProc(AUDIOHANDLE handle, int errno);

//函数功能	：得到最新的alarm信息并设置到底层
//参数		：返回最新的alarm信息
//返回值	：1:行程;        2:闹钟;       3:每日背
T_WORD	fnTime_GetNewestAlarmInfo(void);

//函数功能	：串口打印堆的信息
//参数		：打印出的标识符
//返回值	：无
void dbg_meminfo(unsigned char * DisStr) ;

//函数功能	：得到堆的大小
//参数		：无
//返回值	：堆的大小
int dbg_memsize() ;


//函数功能	：判断图片的有效性
//参数		：图片数据指针 ， 图片应有的长宽等
//返回值	：有效 1 ， 无效 0
//注意		：这里判断的图片指我们自定义的图片格式
T_UWORD fnGUI_JudgeBmpValid(char* pbmp, T_UWORD w , T_UWORD h , T_UWORD bitcount) ;


//函数:IsHalfHz
//功能:判断串的指定偏移处是否为半个汉字
//  参数:  str  要检验的字符串， offset 需要判断是否半个汉字的位置。(base 0)
//返回值:
//        0       不是半个汉字
//        1       是半个汉字
//        2       超过串尾
int IsHalfHz(unsigned char* str, unsigned long offset);

/*
函数: T_VOID fnGUI_SetLandscape(int dir);
功能: 设置屏幕方向
返回: 无
参数：0～竖屏 ， 1～横屏
*/
T_VOID fnGUI_SetLandscape(int dir);

/*
函数: int fnGUI_GetLandscape(void);
功能: 取得屏幕方向
返回: 0～竖屏 ， 1～横屏
参数：无
*/
int fnGUI_GetLandscape(void);


/*
函数: int fnGUI_ResetAutoCloseTimer(void)
功能: 复位系统自动关机
返回: 无
参数：无
*/
void fnGUI_ResetAutoCloseTimer(void);

/*
函数: int fnGUI_ResetAutoCloseLCD(void)
功能: 复位系统自动关屏
返回: 无
参数：无
*/
void fnGUI_ResetAutoCloseLCD(void);

/*
函数: int fnGUI_ResetAutoCloseLED(void)
功能: 复位系统自动关背光
返回: 无
参数：无
*/
void fnGUI_ResetAutoCloseLED(void);

Mp3_ChildHWnd* Mp3_GetChildHWnd(void);


//函数功能	：保存屏幕
//参数		：无
//返回值	：1～10 保存第几次 ， 无效 0
//注意		：最多保存10次
U8 fnGUI_SaveScreen(void) ;

//函数功能	：恢复屏幕
//参数		：无
//返回值	：1～10 恢复第几次 , 无效 0
//注意		：最多恢复10次
U8 fnGUI_RestoreScreen(void) ;

U16	fnGUI_GetScrWidth();
U16	fnGUI_GetScrHeight();


//函数功能	：判断用户权限
//参数		：无
//返回值	：0～ 普通用户，无权限， 1～无用户或管理员，有权限
U8	fnGUI_JudgeUser() ;

//函数功能	：重新启动系统
//参数		：无
//返回值	：无
void	fnGUI_ResetSystem();

//函数功能	：关闭和打开背光
//参数		：非0～打开 ， 0～关闭
//返回值	：无
void	fnGUI_LED(U8 oc) ;
//////////////////////////////////////////////////////////////////////////
//搜索所有的应用程序
//孔金生  2006.1
//////////////////////////////////////////////////////////////////////////
T_VOID SearchAllDownloadApp();

//函数功能	：找到显示的窗口并刷新
//参数		：
//返回值	：
void fnGUI_RefreshWindow();

//函数功能	：显示帮助信息
//参数		：
//返回值	：
void	fnGUI_Help(T_GUI_HWND hWnd,unsigned char * helpStr) ;

//函数功能	：全屏显示帮助信息
//参数		：
//返回值	：
void	fnGUI_Help2(T_GUI_HWND hWnd,unsigned char * helpStr) ;

//函数功能	：反显矩形框
//参数		：
//返回值	：
T_VOID fnGUI_RectReverse(T_GUI_HWND	hwnd, int x,int y,int w,int h);

void	fnGUI_DisableGUITimer(void);
void	fnGUI_EnableGUITimer(void);

//函数功能	：USB连接使能否
//参数		：0~ 不使能 ， 非0 ～使能
//返回值	：
void	fnUSB_AttachEnable(U8 state) ;

//函数功能	：打开tick
//参数		：
//返回值	：
void TickTimerOpen() ; 
//函数功能	：关闭tick
//参数		：
//返回值	：计数值(x*100us)
unsigned long TickTimerClose() ;
//函数功能	：得到计数值
//参数		：
//返回值	：计数值(x*100us)
unsigned long TickGetCount();

//函数功能	：得到当前文件句柄个数
//参数		：
//返回值	：文件句柄个数
int fs_get_used_handle(void) ; 

//函数: fnGUI_EnableStandBy
//功能: 使能待机
//参数		：非0~ 使能待机 ， 0～不使能待机
//返回值	：
void fnGUI_EnableStandBy(U8 benable) ;


T_WORD GUI_TextOutLen(T_GUI_HDC hdc ,T_WORD x ,T_WORD y ,  T_BYTE* spText ,T_WORD len,unsigned char mode);

//在一些系统弹出的对话框前需要判断是否在standby模式，如果是，则需要退出standby模式，然后再显示对话框
//低电框 ，闹钟 ，每日背 ，自动关机 ，
U8 fnSYS_JudgeStandBy(void) ;


//dummy

void	fnGUI_EnableKeyBoard(void);
void	fnGUI_DisableKeyBoard(void);


/************************************************************************/
/* 获得背光状态:是否打开
孔今生
06.3.3                                                                     */
/************************************************************************/
T_BOOL fnGUI_GetBacklightStatus();

/*
函数: int fnGUI_IsSystemLowPower()
功能: 系统产生低电否:
返回:   ;=0    没有低电
		其他:低电,  ;=1 强制关机低电	;=2 语音低电   ;=3常规低电
来自: LowPower.c
*/
int fnGUI_IsSystemLowPower();

int Mp3_AP_LyricProc(const LYRICTAG *plrc);

T_VOID fngui_DisplayBacklightStatus(T_BOOL Open);
#define	fnGUI_DisplayBacklightStatus	fngui_DisplayBacklightStatus

T_BOOL fnGUI_IsStatusBarShown();

T_WORD D300_Timesetup(void);

T_WORD fnGUI_WaitPainted(T_GUI_HWND hWnd) ;

U8 fnSYS_ScanKey();

void fnSYS_InfoTip(U8 index);
void fnSys_ClearRepeatMsg(void);

#endif		//DL_DOWN
#endif		//_GUI_EXT_H