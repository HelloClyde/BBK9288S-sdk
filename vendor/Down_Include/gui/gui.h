/* $id:gui.h  V1.0 2001/10/10 */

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
 *  FILE: gui.h
 *
 *  MODULE: System predefined data types
 *
 *  PURPOSE: Define some system level data types and some key macros
 *
 *  AUTHOR(S):Chen Hong
 *
 *  GROUP:GUI_GROUP
 *
 *  DATE CREATED:2001/010/015
 *
 *  REFERENCE DOCUMENT ID:
 *
 *  MODIFICATIONS:
 *  Date          user Name       Description
 *  2001/10/15    Chen Hong       Create this file
 *********************************************************************************/

#ifndef _GUI_H
#define _GUI_H

#ifdef __cplusplus
extern "C" {
#endif  /* __cplusplus */

/************************* desktop support ********************************/

#define fnGUI_SetDesktopRect (*tpDL_GUITable->SetDesktopRect)
#define fnGUI_GetDesktopRect  (*tpDL_GUITable->GetDesktopRect)


/********************************** Init support *******************************/
#define fnGUI_InitGUI (*tpDL_GUITable->InitGUI)
#define fnGUI_TerminateGUI (*tpDL_GUITable->TerminateGUI)


/********************************** Miscellouse ******************************/

#define fnGUI_Draw3DUpFrame  (*tpDL_GUITable->Draw3DUpFrame)
#define fnGUI_Draw3DDownFrame  (*tpDL_GUITable->Draw3DDownFrame)
#define fnGUI_Draw3DUpThickFrame      fnGUI_Draw3DUpFrame
#define fnGUI_Draw3DDownThickFrame    fnGUI_Draw3DDownFrame
#define fnGUI_Draw3DUpThinFrame (*tpDL_GUITable->Draw3DUpThinFrame)
#define fnGUI_Draw3DDownThinFrame (*tpDL_GUITable->Draw3DDownThinFrame)
#define fnGUI_Draw3DBorder  (*tpDL_GUITable->Draw3DBorder)
#define fnGUI_DisabledTextOut (*tpDL_GUITable->DisabledTextOut)

#ifdef __cplusplus
}
#endif  /* __cplusplus */

#endif /*_GUI_H*/


