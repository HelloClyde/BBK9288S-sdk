#ifndef		_AUDIO_H_
#define		_AUDIO_H_

#ifndef		DL_DOWN					// 调试环境
#include	"ros33\itron.h"
#else
#include	"sysCOMM.h"
#endif

#ifdef		__cplusplus
extern "C"	{
#endif

///////////////////////////////////////////////////////////////////////////////////////
//                          Audio Application Interface                              //
///////////////////////////////////////////////////////////////////////////////////////

// macro definitions

#define		ID_TSK_AUDIO			5				// Audio Task ID
#define		ID_AUDIO_SEM			2				// Audio Task Semaphore
#define		MAX_AUDIO_FILE			10
#define		MAX_AUDIO_PARSER		8

///////////////////////////////////////////////////////////////////////////////////////

#define		AUDIOHANDLE				int
#define		AHANDLE_GLOBAL			0

/* audio open type */
#define		AOT_AUTO				(-1)
#define		AOT_NONE				(-1)
#define		AOT_MP3					0
#define		AOT_ASF					1
#define		AOT_WAV					2
#define		AOT_MID					3
#define		AOT_PCM					4
#define		AOT_ADP					5
#define		AOT_BLM					6
#define		AOT_MIX					7
#define		AOT_OGG					8
#define		AOT_AAC					9

/* audio open mode */
#define		AOM_PLAYBACK			0x00000001
#define		AOM_RECORD				0x00000002
#define		AOM_STEREO				0x00000004
#define		AOM_MEMORY				0x00000008
#define		AOM_LINEIN				0x00000010		// 录音时选择线路输入
#define		AOM_NOLYRIC				0x80000000

/* audio device status */
#define		ASTATUS_READY			0
#define		ASTATUS_STOPPED			1
#define		ASTATUS_PLAYING			2
#define		ASTATUS_PAUSED			3
#define		ASTATUS_RECORDING		2
#define		ASTATUS_RUNNING			2

/* audio EQ mode */
#define		AUDIO_EQ_NORMAL			0
#define		AUDIO_EQ_ROCK			1
#define		AUDIO_EQ_POP			2
#define		AUDIO_EQ_CLASSIC		3
#define		AUDIO_EQ_JAZZ			4
#define		AUDIO_EQ_BASS			5

/* audio channel */
#define		AUDIO_CH_STEREO			0
#define		AUDIO_CH_LEFT			1
#define		AUDIO_CH_RIGHT			2

/* audio error code */
#define		AUDIO_ERR_NONE			0	// 无错误
#define		AUDIO_ERR_DISK			1	// 磁盘错误(读写)
#define		AUDIO_ERR_FORMAT		2	// 文件格式错误
#define		AUDIO_ERR_MEMORY		3	// 内存错误
#define		AUDIO_ERR_PARAM			4	// 参数错误
#define		AUDIO_ERR_NOTSUPPORT	5	// 不支持的操作或类型
#define		AUDIO_ERR_TOOMANYFILE	6	// 打开太多文件
#define		AUDIO_ERR_NOTFOUND		7	// 文件未找到
#define		AUDIO_ERR_LOWVOLTAGE	8	// 低电
#define		AUDIO_ERR_DECODER		9	// 解码器未响应
#define		AUDIO_ERR_DISKFULL		10	// 磁盘满

// callback function index
#define		CALLBACK_FINISH			0
#define		CALLBACK_LYRIC			1
#define		CALLBACK_DATAREQ		2

// etc
#define		MAX_LYRIC_TIME			0x7FFFFFFF		// 歌词时间最大值
#define		ASF_PACKET_APPEND		2	// ASF定位时附加包的数量
										// 小了无法定位, 2 基本上可以
										// 满足目前的播放要求, 太大了
										// 会使ASF的SEEK变慢

///////////////////////////////////////////////////////////////////////////////////////

// structures

typedef struct tagLYRICTAG
{
	long			Time;			// 标签时间
	const char*		CurText;		// 当前文本
	const char*		AllText;		// 所有文本
	long			Offset;			// 当前文本偏移
	long			Length;			// 当前文本长度
} LYRICTAG;

typedef struct	tagAUDIOOPENPARAM
{
	int			Type;													// 类型
	int			Mode;													// 模式
	char*		Filename;												// 文件名
	long		SamplingRate;											// 采样率
	int			(*FinishedProc)(AUDIOHANDLE handle, int errno);			// 结束回调
	int			(*LyricProc)(const LYRICTAG* plrc);						// 歌词回调
	long		(*DataReqProc)(void* buf, long length);					// 数据回调
	int			ErrCode;												// 返回错误码
} AUDIOOPENPARAM;

typedef struct	tagAUDIOPLAYPARAM
{
	long		Start;			// 起始时间
	long		End;			// 结束时间, 0 为整个文件
	long		Loop;			// 循环次数, 0 为一直循环
} AUDIOPLAYPARAM;

typedef struct	tagAUDIORECORDPARAM
{
	long		Time;			// 录音时间, 0 为一直录
} AUDIORECORDPARAM;

typedef struct	tagAUDIOSTATUS
{
	BOOL		IsRunning;		// 被占用
	BOOL		PlayStatus;		// playing, stopped, paused
	long		TotalTime;		// 总时间
	long		CurrentTime;	// 当前时间
	long		BitRate;		// 比特率
	long		SamplingRate;	// 采样率
	BOOL		IsVBR;			// 是否为VBR格式
	BOOL		IsStereo;		// 是否为立体声
} AUDIOSTATUS;

typedef struct	tagMEDIAFILEINFO
{
	unsigned long	dwFileLength;		// 文件长度
	unsigned long	dwDuration;			// 播放时间
	unsigned long	dwBitRate;			// 比特率
	unsigned long	dwSampleRate;		// 采样率
	unsigned char	bSampleSize;		// 采样大小
	unsigned char	bChannels;			// 声道数目
	unsigned char	bIsVBR;				// 是否为变速
	unsigned char	bIsProtected;		// 是否受保护
	unsigned long	dwNumOfFrames;		// 帧数量
	unsigned long	dwFrameSize;		// 帧大小
	unsigned long	dwFrameDuration;	// 帧播放时间
	unsigned long	dwFrameOffset;		// 首帧偏移
	const char*		szArtist;			// 艺术家
	const char*		szAlbumTitle;		// 专辑名
	unsigned short	wYear;				// 年
	unsigned short	wTrackNumber;		// 音轨号
	const char*		szGenre;			// 流派
	const char*		szLyrics;			// 文本歌词
	const char*		szTitle;			// 名称
	const char*		szComments;			// 备注
} MEDIAFILEINFO;

#ifndef		DL_DOWN					// 调试环境

///////////////////////////////////////////////////////////////////////////////////////
// function declarations

/**************************************************************************************
*                                  Main Functions 
**************************************************************************************/

/**************************************************************************************
* 名    称: AudioTask
* 功    能: 音频任务
* 参    数: 无
* 返 回 值: 不返回
**************************************************************************************/
void			AudioTask		(void);

/**************************************************************************************
* 名    称: AudioOpen
* 功    能: 打开音频文件
* 参    数: paop : 参数
* 返 回 值: 成功返回句柄,失败返回0
**************************************************************************************/
AUDIOHANDLE		AudioOpen		(AUDIOOPENPARAM* paop);

/**************************************************************************************
* 名    称: AudioClose
* 功    能: 关闭音频文件
* 参    数: handle : 句柄
* 返 回 值: 成功返回 TRUE ,失败返回 FALSE
* 注    意: 调用前要确认音频处于停止状态
**************************************************************************************/
BOOL			AudioClose		(AUDIOHANDLE handle);

/**************************************************************************************
* 名    称: AudioCloseAll
* 功    能: 关闭所有音频文件
* 参    数: 无
* 返 回 值: 成功返回 TRUE ,失败返回 FALSE
**************************************************************************************/
BOOL			AudioCloseAll	(void);

/**************************************************************************************
* 名    称: AudioSeek
* 功    能: 音频文件定位
* 参    数: handle : 句柄
*           time   : 时间
*           whence : 起始 ( SEEK_SET, SEEK_CUR, SEEK_END )
* 返 回 值: 成功返回 TRUE ,失败返回 FALSE
**************************************************************************************/
BOOL			AudioSeek		(AUDIOHANDLE handle, long time, int whence);

/**************************************************************************************
* 名    称: AudioPlay
* 功    能: 播放音频文件
* 参    数: handle : 句柄
*           papp   : 播放参数
* 返 回 值: 成功返回 TRUE ,失败返回 FALSE
**************************************************************************************/
BOOL			AudioPlay		(AUDIOHANDLE handle, AUDIOPLAYPARAM* papp);

/**************************************************************************************
* 名    称: AudioRecord
* 功    能: 录制音频文件
* 参    数: handle : 句柄
*           parp   : 录音参数
* 返 回 值: 成功返回 TRUE ,失败返回 FALSE
**************************************************************************************/
BOOL			AudioRecord		(AUDIOHANDLE handle, AUDIORECORDPARAM* parp);

/**************************************************************************************
* 名    称: AudioPause
* 功    能: 暂停播放音频文件
* 参    数: handle : 句柄
* 返 回 值: 成功返回 TRUE ,失败返回 FALSE
**************************************************************************************/
BOOL			AudioPause		(AUDIOHANDLE handle);

/**************************************************************************************
* 名    称: AudioResume
* 功    能: 恢复播放音频文件
* 参    数: handle : 句柄
* 返 回 值: 成功返回 TRUE ,失败返回 FALSE
**************************************************************************************/
BOOL			AudioResume		(AUDIOHANDLE handle);

/**************************************************************************************
* 名    称: AudioStop
* 功    能: 停止播放音频文件
* 参    数: handle : 句柄
* 返 回 值: 成功返回 TRUE ,失败返回 FALSE
**************************************************************************************/
BOOL			AudioStop		(AUDIOHANDLE handle);

/**************************************************************************************
* 名    称: AudioRead
* 功    能: 读音频流数据 (流式录音 AOM_MEMORY)
* 参    数: handle : 句柄
*           buf    : 缓冲区
*           length : 长度
* 返 回 值: 返回实际读取字节数
**************************************************************************************/
long			AudioRead		(AUDIOHANDLE handle, void* buf, long length);

/**************************************************************************************
* 名    称: AudioWrite
* 功    能: 写音频流数据 (流式放音 AOM_MEMORY)
* 参    数: handle : 句柄
*           buf    : 缓冲区
*           length : 长度
* 返 回 值: 返回实际写入字节数
**************************************************************************************/
long			AudioWrite		(AUDIOHANDLE handle, const void* buf, long length);

/**************************************************************************************
* 名    称: AudioGetStatus
* 功    能: 获取音频文件状态
* 参    数: handle : 句柄
*           pas    : 保存结果
* 返 回 值: 成功返回 TRUE , 失败返回 FALSE
**************************************************************************************/
BOOL			AudioGetStatus	(AUDIOHANDLE handle, AUDIOSTATUS* pas);

/**************************************************************************************
* 名    称: AudioGetMediaInfo
* 功    能: 获取音频文件信息
* 参    数: handle : 句柄
*           pmfi   : 保存结果
* 返 回 值: 成功返回 TRUE , 失败返回 FALSE
**************************************************************************************/
BOOL			AudioGetMediaInfo	(AUDIOHANDLE handle, MEDIAFILEINFO* pmfi);

/**************************************************************************************
* 名    称: AudioSetCallBack
* 功    能: 设置回调函数
* 参    数: handle : 句柄
*           index  : 函数索引
*           pfun   : 函数指针
* 返 回 值: 成功返回 TRUE , 失败返回 FALSE
**************************************************************************************/
BOOL			AudioSetCallBack	(AUDIOHANDLE handle, int index, void* pfun);

///////////////////////////////////////////////////////////////////////////////////////
//                      Extended Functions (lyric etc.)                              //
///////////////////////////////////////////////////////////////////////////////////////

/**************************************************************************************
* 名    称: AudioGetLyric
* 功    能: 获取歌词信息
* 参    数: tag_cnt : 保存歌词标签数目
* 返 回 值: 指向歌词信息的指针,无歌词返回 0
* 注    意: 返回的歌词数据只读
**************************************************************************************/
const LYRICTAG*	AudioGetLyric	(unsigned long* tag_cnt);

/* audio driver functions */
void			AudioDriverSetVolume(int volume);
int				AudioDriverGetVolume(void);
void			AudioDriverSetEQ	(int eq);
int				AudioDriverGetEQ	(void);
void			AudioDriverMute		(BOOL IsOn);

void*			AudioGetFavParam	(void);

void			AudioDriverSetChannel	(int ch);
int				AudioDriverGetChannel	(void);

#else			// 下载环境 DL_DOWN

///////////////////////////////////////////////////////////////////////////////////////
// function declarations

/**************************************************************************************
*                                  Main Functions 
**************************************************************************************/

/**************************************************************************************
* 名    称: AudioOpen
* 功    能: 打开音频文件
* 参    数: paop : 参数
* 返 回 值: 成功返回句柄,失败返回0
**************************************************************************************/
//AUDIOHANDLE	AudioOpen		(AUDIOOPENPARAM* paop);
#define			AudioOpen		(*tpDL_AudioTable->Open)

/**************************************************************************************
* 名    称: AudioClose
* 功    能: 关闭音频文件
* 参    数: handle : 句柄
* 返 回 值: 成功返回 TRUE ,失败返回 FALSE
**************************************************************************************/
//BOOL			AudioClose		(AUDIOHANDLE handle);
#define			AudioClose		(*tpDL_AudioTable->Close)

/**************************************************************************************
* 名    称: AudioCloseAll
* 功    能: 关闭所有音频文件
* 参    数: 无
* 返 回 值: 成功返回 TRUE ,失败返回 FALSE
**************************************************************************************/
//BOOL			AudioCloseAll	(void);
#define			AudioCloseAll	(*tpDL_AudioTable->CloseAll)

/**************************************************************************************
* 名    称: AudioSeek
* 功    能: 音频文件定位
* 参    数: handle : 句柄
*           time   : 时间
*           whence : 起始 ( SEEK_SET, SEEK_CUR, SEEK_END )
* 返 回 值: 成功返回 TRUE ,失败返回 FALSE
**************************************************************************************/
//BOOL			AudioSeek		(AUDIOHANDLE handle, long time, int whence);
#define			AudioSeek		(*tpDL_AudioTable->Seek)

/**************************************************************************************
* 名    称: AudioPlay
* 功    能: 播放音频文件
* 参    数: handle : 句柄
*           papp   : 播放参数
* 返 回 值: 成功返回 TRUE ,失败返回 FALSE
**************************************************************************************/
//BOOL			AudioPlay		(AUDIOHANDLE handle, AUDIOPLAYPARAM* papp);
#define			AudioPlay		(*tpDL_AudioTable->Play)

/**************************************************************************************
* 名    称: AudioRecord
* 功    能: 录制音频文件
* 参    数: handle : 句柄
*           parp   : 录音参数
* 返 回 值: 成功返回 TRUE ,失败返回 FALSE
**************************************************************************************/
//BOOL			AudioRecord		(AUDIOHANDLE handle, AUDIORECORDPARAM* parp);
#define			AudioRecord		(*tpDL_AudioTable->Record)

/**************************************************************************************
* 名    称: AudioPause
* 功    能: 暂停播放音频文件
* 参    数: handle : 句柄
* 返 回 值: 成功返回 TRUE ,失败返回 FALSE
**************************************************************************************/
//BOOL			AudioPause		(AUDIOHANDLE handle);
#define			AudioPause		(*tpDL_AudioTable->Pause)

/**************************************************************************************
* 名    称: AudioResume
* 功    能: 恢复播放音频文件
* 参    数: handle : 句柄
* 返 回 值: 成功返回 TRUE ,失败返回 FALSE
**************************************************************************************/
//BOOL			AudioResume		(AUDIOHANDLE handle);
#define			AudioResume		(*tpDL_AudioTable->Resume)

/**************************************************************************************
* 名    称: AudioStop
* 功    能: 停止播放音频文件
* 参    数: handle : 句柄
* 返 回 值: 成功返回 TRUE ,失败返回 FALSE
**************************************************************************************/
//BOOL			AudioStop		(AUDIOHANDLE handle);
#define			AudioStop		(*tpDL_AudioTable->Stop)

/**************************************************************************************
* 名    称: AudioRead
* 功    能: 读音频流数据 (流式录音 AOM_MEMORY)
* 参    数: handle : 句柄
*           buf    : 缓冲区
*           length : 长度
* 返 回 值: 返回实际读取字节数
**************************************************************************************/
//long			AudioRead		(AUDIOHANDLE handle, void* buf, long length);
#define			AudioRead		(*tpDL_AudioTable->Read)

/**************************************************************************************
* 名    称: AudioWrite
* 功    能: 写音频流数据 (流式放音 AOM_MEMORY)
* 参    数: handle : 句柄
*           buf    : 缓冲区
*           length : 长度
* 返 回 值: 返回实际写入字节数
**************************************************************************************/
//long			AudioWrite		(AUDIOHANDLE handle, const void* buf, long length);
#define			AudioWrite		(*tpDL_AudioTable->Write)

/**************************************************************************************
* 名    称: AudioGetStatus
* 功    能: 获取音频文件状态
* 参    数: handle : 句柄
*           pas    : 保存结果
* 返 回 值: 成功返回 TRUE , 失败返回 FALSE
**************************************************************************************/
//BOOL			AudioGetStatus	(AUDIOHANDLE handle, AUDIOSTATUS* pas);
#define			AudioGetStatus	(*tpDL_AudioTable->GetStatus)

/**************************************************************************************
* 名    称: AudioGetMediaInfo
* 功    能: 获取音频文件信息
* 参    数: handle : 句柄
*           pmfi   : 保存结果
* 返 回 值: 成功返回 TRUE , 失败返回 FALSE
**************************************************************************************/
//BOOL			AudioGetMediaInfo	(AUDIOHANDLE handle, MEDIAFILEINFO* pmfi);
#define			AudioGetMediaInfo	(*tpDL_AudioTable->GetMediaInfo)

/**************************************************************************************
* 名    称: AudioSetCallBack
* 功    能: 设置回调函数
* 参    数: handle : 句柄
*           index  : 函数索引
*           pfun   : 函数指针
* 返 回 值: 成功返回 TRUE , 失败返回 FALSE
**************************************************************************************/
//BOOL			AudioSetCallBack	(AUDIOHANDLE handle, int index, void* pfun);
#define			AudioSetCallBack	(*tpDL_AudioTable->SetCallBack)

///////////////////////////////////////////////////////////////////////////////////////
//                      Extended Functions (lyric etc.)                              //
///////////////////////////////////////////////////////////////////////////////////////

/**************************************************************************************
* 名    称: AudioGetLyric
* 功    能: 获取歌词信息
* 参    数: tag_cnt : 保存歌词标签数目
* 返 回 值: 指向歌词信息的指针,无歌词返回 0
* 注    意: 返回的歌词数据只读
**************************************************************************************/
//const LYRICTAG*	AudioGetLyric	(unsigned long* tag_cnt);
#define			AudioGetLyric		(*tpDL_AudioTable->GetLyric)

/* audio driver functions */
#define			AudioDriverMute			(*tpDL_AudioTable->Mute)
#define			AudioDriverSetVolume	(*tpDL_AudioTable->SetVolume)
#define			AudioDriverGetVolume	(*tpDL_AudioTable->GetVolume)
#define			AudioDriverSetEQ		(*tpDL_AudioTable->SetEQ)
#define			AudioDriverGetEQ		(*tpDL_AudioTable->GetEQ)

#define			AudioDriverSetChannel	(*tpDL_AudioTable->SetChannel)
#define			AudioDriverGetChannel	(*tpDL_AudioTable->GetChannel)

#endif			// DL_DOWN

///////////////////////////////////////////////////////////////////////////////////////
//                              A U D I O  M I X E R                                 //
///////////////////////////////////////////////////////////////////////////////////////

#define		MAX_MIXER_CHANNEL	8
#define		AMPF_WAIT			0
#define		AMPF_IMMEDIATE		1

typedef struct tagMIXEROPENPARAM
{
	long	dwSampleRate;		// 音源采样率
	int		nChannels;			// 音源声道
	long	dwBufferSize;		// 混音缓冲区大小
	long	dwReserved;
} MIXEROPENPARAM;

typedef struct tagMIXERSOURCE
{
	void*	lpData;
	long	dwLength;
	long	dwReserved[6];
} MIXERSOURCE;

// for internal use
typedef struct tagMIXERCONTEXT
{
	struct tagMIXERCONTEXT*	pnext;
	MIXERSOURCE*			pms;

	short*	psample;
	short*	peos;		// end of sound

	int		loop;
	int		flag;
} MIXERCONTEXT;

#ifndef		DL_DOWN					// 调试环境

/**************************************************************************************
* 名    称: MixerSourceOpen
* 功    能: 打开音源
* 参    数: pms : 音源指针
* 返 回 值: 成功返回 TRUE , 失败返回 FALSE
**************************************************************************************/
BOOL			MixerSourceOpen	(MIXERSOURCE* pms);

/**************************************************************************************
* 名    称: MixerSourceClose
* 功    能: 关闭音源
* 参    数: pms : 音源指针
* 返 回 值: 成功返回 TRUE , 失败返回 FALSE
**************************************************************************************/
BOOL			MixerSourceClose(MIXERSOURCE* pms);

/**************************************************************************************
* 名    称: MixerInit
* 功    能: 混音器初始化
* 参    数: 无
* 返 回 值: 成功返回 TRUE , 失败返回 FALSE
**************************************************************************************/
BOOL			MixerInit		(void);

/**************************************************************************************
* 名    称: MixerOpen
* 功    能: 打开混音器
* 参    数: pmop : 打开参数指针
* 返 回 值: 成功返回 TRUE , 失败返回 FALSE
**************************************************************************************/
BOOL			MixerOpen		(MIXEROPENPARAM* pmop);

/**************************************************************************************
* 名    称: MixerSetChannel
* 功    能: 设置混音器通道
* 参    数: channel : 通道号
*           pms     : 音源指针
*           loop    : 循环次数, 小于 1 时一直循环
*           flag    : 播放标志
* 返 回 值: 成功返回 TRUE , 失败返回 FALSE
**************************************************************************************/
BOOL			MixerSetChannel	(int channel, MIXERSOURCE* pms, int loop, int flag);

/**************************************************************************************
* 名    称: MixerStart
* 功    能: 启动混音器
* 参    数: 无
* 返 回 值: 成功返回 TRUE , 失败返回 FALSE
**************************************************************************************/
BOOL			MixerStart		(void);

/**************************************************************************************
* 名    称: MixerStop
* 功    能: 停止混音器
* 参    数: 无
* 返 回 值: 成功返回 TRUE , 失败返回 FALSE
**************************************************************************************/
BOOL			MixerStop		(void);

/**************************************************************************************
* 名    称: MixerClose
* 功    能: 关闭混音器
* 参    数: 无
* 返 回 值: 成功返回 TRUE , 失败返回 FALSE
**************************************************************************************/
BOOL			MixerClose		(void);

#else			// 下载环境 DL_DOWN

/**************************************************************************************
* 名    称: MixerSourceOpen
* 功    能: 打开音源
* 参    数: pms : 音源指针
* 返 回 值: 成功返回 TRUE , 失败返回 FALSE
**************************************************************************************/
//BOOL			MixerSourceOpen	(MIXERSOURCE* pms);
#define			MixerSourceOpen		(*tpDL_AudioTable->MSourceOpen)

/**************************************************************************************
* 名    称: MixerSourceClose
* 功    能: 关闭音源
* 参    数: pms : 音源指针
* 返 回 值: 成功返回 TRUE , 失败返回 FALSE
**************************************************************************************/
//BOOL			MixerSourceClose(MIXERSOURCE* pms);
#define			MixerSourceClose	(*tpDL_AudioTable->MSourceClose)

/**************************************************************************************
* 名    称: MixerOpen
* 功    能: 打开混音器
* 参    数: pmop : 打开参数指针
* 返 回 值: 成功返回 TRUE , 失败返回 FALSE
**************************************************************************************/
//BOOL			MixerOpen		(MIXEROPENPARAM* pmop);
#define			MixerOpen		(*tpDL_AudioTable->MOpen)

/**************************************************************************************
* 名    称: MixerSetChannel
* 功    能: 设置混音器通道
* 参    数: channel : 通道号
*           pms     : 音源指针
*           loop    : 循环次数, 小于 1 时一直循环
*           flag    : 播放标志
* 返 回 值: 成功返回 TRUE , 失败返回 FALSE
**************************************************************************************/
//BOOL			MixerSetChannel	(int channel, MIXERSOURCE* pms, int loop, int flag);
#define			MixerSetChannel		(*tpDL_AudioTable->MSetChannel)

/**************************************************************************************
* 名    称: MixerStart
* 功    能: 启动混音器
* 参    数: 无
* 返 回 值: 成功返回 TRUE , 失败返回 FALSE
**************************************************************************************/
//BOOL			MixerStart		(void);
#define			MixerStart		(*tpDL_AudioTable->MStart)

/**************************************************************************************
* 名    称: MixerStop
* 功    能: 停止混音器
* 参    数: 无
* 返 回 值: 成功返回 TRUE , 失败返回 FALSE
**************************************************************************************/
//BOOL			MixerStop		(void);
#define			MixerStop		(*tpDL_AudioTable->MStop)

/**************************************************************************************
* 名    称: MixerClose
* 功    能: 关闭混音器
* 参    数: 无
* 返 回 值: 成功返回 TRUE , 失败返回 FALSE
**************************************************************************************/
//BOOL			MixerClose		(void);
#define			MixerClose		(*tpDL_AudioTable->MClose)

#define			AudioGetFavParam	(*tpDL_AudioTable->GetFavParam)

#endif			// DL_DOWN

#ifdef		__cplusplus
}
#endif

#endif		/* _AUDIO_H_ */

/**************************************************************************************
                                   END  OF  FILE
**************************************************************************************/