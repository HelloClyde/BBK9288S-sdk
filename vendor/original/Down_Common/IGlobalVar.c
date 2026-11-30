//定义系统级全局变量（SRAM）

#include	"dsys.h"


//start from 0x3fc0 (dummy 0x3f80~0x3fbf)
volatile	TimeInfo		gAlarmInfo;					//8byte
volatile	U8	wake_up_flag ;
volatile	U8	gAlarmComing ;
volatile	U8	gAmrResidentFlag ;						//判断当前IRAM中是否存在amr代码
T_POINT 		gCalibratePoint;
float			gfStep_X;		// step x value
float			gfStep_Y;		// step y value
int			g_ZWImeSave;						//保存中文输入法
U8				gPowerOffState	;//主要区别特别的情况下关机（exp 校准界面关机，则开机后还需要重新校准,相当于复位）
U8 cTimeFlag					;//wym控制24/12时制转换
//3ffc~3fff		内存签名