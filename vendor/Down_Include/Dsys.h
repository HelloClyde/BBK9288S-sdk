#ifndef _DSYS_H_
#define _DSYS_H_

#ifdef __cplusplus
extern "C" {
#endif  /* __cplusplus */

//#define		_SYS_DEBUG_

#include "stdlib.h"
#include "stdio.h"
#include "stdarg.h"
#include "string.h"
#include "time.h"
#include "math.h"
#include "sysCOMM.h"
#include "ros33\ros33.h"
#include "ros33\itron.h"
#include "sysGUI.h"
#include "audio.h"
#include "fsystem.h"
#include "Systemsetting.h"
#include ".\rt_table\RelocationTable.h"
#include ".\CRTL\malloc.h"
#include "uart.h"
extern T_GUI_RelocationTable      * tpDL_GUITable;
extern T_CRTL_RelocationTable     * tpDL_CRTLTable; 
extern T_FS_RelocationTable       * tpDL_FSTable; 
extern T_ROS33_RelocationTable    * tpDL_ROS33Table;
extern T_Audio_RelocationTable    * tpDL_AudioTable;
extern T_Dict_RelocationTable     * tpDL_DictTable;

#define DWORD  unsigned  int
#define WORD   unsigned  int

#ifndef WIN32
#define _inline        inline
#endif

#ifdef __cplusplus
}
#endif  /* __cplusplus */
#endif
