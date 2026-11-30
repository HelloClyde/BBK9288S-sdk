#ifndef _Systemsetting_H
#define _Systemsetting_H
#ifdef	DL_DOWN
#define fnSysSetting_SetToDefaultValue		(*tpDL_GUITable->SetToDefaultValue)
#define fnSysSetting_Backlight_Set			(*tpDL_GUITable->Backlight_Set)
#define fnSysSetting_Backlight_Get			(*tpDL_GUITable->Backlight_Get)
#define fnSysSetting_Brightness_Set			(*tpDL_GUITable->Brightness_Set)
#define fnSysSetting_Brightness_Get			(*tpDL_GUITable->Brightness_Get)

#define fnSysSetting_Speech_Set				(*tpDL_GUITable->Speech_Set)
#define fnSysSetting_Speech_Get				(*tpDL_GUITable->Speech_Get	)
#define fnSysSetting_MusicVoice_Set			(*tpDL_GUITable->MusicVoice_Set)
#define fnSysSetting_MusicVoice_Get			(*tpDL_GUITable->MusicVoice_Get)
#define fnSysSetting_SpeechOC_Set			(*tpDL_GUITable->SpeechOC_Set)

#define fnSysSetting_SpeechOC_Get				(*tpDL_GUITable->SpeechOC_Get)
#define fnSysSetting_MusicVoiceOC_Set				(*tpDL_GUITable->MusicVoiceOC_Set	)
#define fnSysSetting_MusicVoiceOC_Get			(*tpDL_GUITable->MusicVoiceOC_Get)
#define fnSysSetting_ChangePage_Get			(*tpDL_GUITable->ChangePage_Get)
#define fnSysSetting_AutoShutDown_Set			(*tpDL_GUITable->AutoShutDown_Set)

#define fnSysSetting_AutoShutDown_Get				(*tpDL_GUITable->SpeechOC_Get)
#define fnSysSetting_AutoCloseLcd_Set				(*tpDL_GUITable->AutoCloseLcd_Set	)
#define fnSysSetting_AutoCloseLcd_Get			(*tpDL_GUITable->AutoCloseLcd_Get)
#define fnSysSetting_ChangePage_Set			(*tpDL_GUITable->ChangePage_Set)
#define fnSysSetting_InitSetting				(*tpDL_GUITable->InitSetting)

#define fnSysSetting_KeyVoiceOC_Set				(*tpDL_GUITable->KeyVoiceOC_Set		)
#define fnSysSetting_KeyVoiceOC_Get			(*tpDL_GUITable->KeyVoiceOC_Get	)
#else

 //************************************************************************
//保存默认的系统设置信息
//************************************************************************
 T_BOOL fnSysSetting_SetToDefaultValue();
 /************************************************************************/
/* 系统设置
	设置背光     
nMinute:几分钟   
 T_BOOL bSetImmediately:是否立即保存到文件中,外部调用一般都要设置为TRUE*/
/************************************************************************/
 T_BOOL fnSysSetting_Backlight_Set(U8 nMinute,T_BOOL bSetImmediately);
 /************************************************************************/
/* 系统设置
	获取 背光     
nMinute:几分钟                                                                */
/************************************************************************/
 U8 fnSysSetting_Backlight_Get();

 /************************************************************************/
/* 系统设置
	屏幕亮度     
屏幕亮度 0到60 默认30    
 T_BOOL bSetImmediately:是否立即保存到文件中,外部调用一般都要设置为TRUE*/
/************************************************************************/
 T_BOOL fnSysSetting_Brightness_Set(U8 nVar,T_BOOL bSetImmediately);
 /************************************************************************/
/* 系统设置
	获取屏幕亮度     
屏幕亮度 0到60 默认30                                                           */
/************************************************************************/
 U8 fnSysSetting_Brightness_Get();
 /************************************************************************/
/* 系统设置
单词发音音量,百分之多少 0到99 默认50     
 T_BOOL bSetImmediately:是否立即保存到文件中,外部调用一般都要设置为TRUE*/
/************************************************************************/
 T_BOOL fnSysSetting_Speech_Set(U8 nVar,T_BOOL bSetImmediately);
 /************************************************************************/
/* 系统设置
单词发音音量,百分之多少 0到99 默认50                                                          */
/************************************************************************/
 U8 fnSysSetting_Speech_Get();
 /************************************************************************/
/* 系统设置
音乐发音音量,百分之多少 0到99 默认50   
 T_BOOL bSetImmediately:是否立即保存到文件中,外部调用一般都要设置为TRUE*/
/************************************************************************/
 T_BOOL fnSysSetting_MusicVoice_Set(U8 nVar,T_BOOL bSetImmediately);
 /************************************************************************/
/* 系统设置
音乐发音音量,百分之多少 0到99 默认50                                                        */
/************************************************************************/
 U8 fnSysSetting_MusicVoice_Get();

 /************************************************************************/
/* 系统设置
设置单词发音开关    
 T_BOOL bSetImmediately:是否立即保存到文件中,外部调用一般都要设置为TRUE*/
/************************************************************************/
 T_BOOL fnSysSetting_SpeechOC_Set( T_BOOL  bVar,T_BOOL bSetImmediately);
/************************************************************************/
/* 系统设置
获取单词发音开关                                                          */
/************************************************************************/
 T_BOOL  fnSysSetting_SpeechOC_Get();
//////////////////////////////////////////////////////////////////////////
////////////////////////音乐发音音量,百分之多少 0到99 默认50/////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////

/************************************************************************/
/* 系统设置
设置音乐发音开关              
 T_BOOL bSetImmediately:是否立即保存到文件中,外部调用一般都要设置为TRUE*/
/************************************************************************/
 T_BOOL fnSysSetting_MusicVoiceOC_Set( T_BOOL bVar,T_BOOL bSetImmediately);
/************************************************************************/
/* 系统设置
获取音乐发音开关                                                        */
/************************************************************************/
 T_BOOL fnSysSetting_MusicVoiceOC_Get();
 
/************************************************************************/
/* 系统设置
设置按键发音开关         
 T_BOOL bSetImmediately:是否立即保存到文件中,外部调用一般都要设置为TRUE*/
/************************************************************************/
 T_BOOL fnSysSetting_KeyVoiceOC_Set( T_BOOL bVar,T_BOOL bSetImmediately);
 /************************************************************************/
/* 系统设置
获取按键发音开关                                                         */
/************************************************************************/
 T_BOOL fnSysSetting_KeyVoiceOC_Get();

 /************************************************************************/
/* 系统设置
自动关机时间, 1到120分钟 默认3分钟  
 T_BOOL bSetImmediately:是否立即保存到文件中,外部调用一般都要设置为TRUE*/
/************************************************************************/
 T_BOOL fnSysSetting_AutoShutDown_Set(U8 nVar,T_BOOL bSetImmediately);
 /************************************************************************/
/* 系统设置
自动关机时间, 1到120分钟 默认3分钟                                                       */
/************************************************************************/
U8 fnSysSetting_AutoShutDown_Get();
/************************************************************************/
/* 系统设置
自动关屏时间, 1到30分钟 默认5分钟      
T_BOOL bSetImmediately:是否立即保存到文件中,外部调用一般都要设置为TRUE                                                 */
/************************************************************************/
 T_BOOL fnSysSetting_AutoCloseLcd_Set(U8 nVar,T_BOOL bSetImmediately);
 /************************************************************************/
/* 系统设置
自动关屏时间, 1到30分钟 默认5分钟                                                        */
/************************************************************************/
U8 fnSysSetting_AutoCloseLcd_Get();
 /************************************************************************/
/* 系统设置
翻页时间 0到30秒 0表示手动 默认 20秒                                                       */
/************************************************************************/
 U8 fnSysSetting_ChangePage_Get();

/************************************************************************/
/* 系统设置
翻页时间 0到30秒 0表示手动 默认 20秒    
 T_BOOL bSetImmediately:是否立即保存到文件中,外部调用一般都要设置为TRUE*/
/************************************************************************/
 T_BOOL fnSysSetting_ChangePage_Set(U8 nVar,T_BOOL bSetImmediately);
  //************************************************************************
//读取系统设置信息到内存中
//************************************************************************
 T_BOOL fnSysSetting_InitSetting();
// /************************************************************************/
///* 通过对比度来获得电压值      
//(per-per0)/对比度跨度100 = (v - v0)/电压跨度                                                               */
///************************************************************************/
// T_MODULE double GetVoltageOfConstrast(double ConstrastPercent);




#endif
#endif