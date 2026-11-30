/*	$id:sysSem.h	V1.0	2001/12/03	*/

/*******************************************************************************
 *	This source code has been made available to you by EPSON on an AS-IS
 *	basis. Anyone receiving this source is licensed under EPSON 
 *	copyrights to use it in any way he or she deems fit, including 
 *	copying it, modifying it, compiling it, and redistributing it either 
 *	with or without modifications.
 *
 *	Any person who transfers this source code or any derivative work 
 *	must include the EPSON copyright notice, this paragraph, and the 
 *	preceding two paragraphs in the transferred software.
 *
 *	COPYRIGHT	EPSON CORPORATION	2001
 *	LICENSED MATERIAL	-	PROGRAM PROPERTY OF EPSON
 ******************************************************************************/

/******************************************************************************
 *	File	:	sysSem.h
 *	MODULE	:	Semphore
 *
 *	PURPOSE	:
 *
 *	AUTHOR	:	Zhou Xiaohu
 *	GROUP	:	Kernel Group
 *	DATE CREATED			:	2001/12/03
 *	REFERENCE DOCUMENT ID	:
 *	MODIFICATION:
 *		DATE		userName		Description
 *		2001/12/03	Zhou Xiaohu		start
 *****************************************************************************/

#ifndef _SYSSEM_H
#define _SYSSEM_H

#ifdef __cplusplus
extern "C" {
#endif

/* system reserved */
#if 0
#define SYS_SYSSEM1_ID	1
#define SYS_SYSSEM2_ID	2
#endif

/* File System */
#define SYS_FSSEM1_ID	1
#define SYS_FSSEM2_ID	2
#define SYS_FSSEM3_ID	3
#define SYS_FSSEM4_ID	4

/* Database */
#define SYS_DBSEM1_ID	5
#define SYS_DBSEM2_ID	6

/* GUI */
#define SYS_GUISEM1_ID	7
#define SYS_GUISEM2_ID	8

/* Dynamic Loading */


#ifdef __cplusplus
}
#endif

#endif