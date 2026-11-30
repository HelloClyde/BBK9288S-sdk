#ifndef		_FILEOPEN_H_
#define		_FILEOPEN_H_
#define		FDLG_MAX_PATH		1024

#define	T_OFN_OVERWRITEPROMP		0x00000001			//保存文件选择对会框选择了一文件后是否有提示语
#define	T_OFN_ALLOWMULTISELECT  	0x00000002			//多选

typedef struct tagFileDlgFPath
{
	U16		len;						//文件路径长度,头接点时表示链表长度(不含表头)
	char*	FPath;						//文件路径
	struct tagFileDlgFPath* next;		//指向下一结点

}T_GUI_FileDlgFPath, *T_GUI_pFileDlgFPath;

typedef struct tagFileDlg
{
	U32						num;					//多选时最多文件(不含文件夹)个数, =0,则不限    !=0 以num来限制多选文件个数
	T_BOOL					bOpenFileDlg;			//= TRUE 打开文件对话框 = FALSE save as 对话框
	T_WORD					dwFlags;				//对话框风格
	U8						attrib ;				// 参照文件fsystem.h一般写 0xFF 
	char*					defualtDir;	//默认路径(不含文件名) 如: "a:\\bb\\cc\\a.txt" 取"a:\\bb\\cc"
	const char*				filter;					//文件扩展名的过滤 如 "*.txt|*.exe|*.mp3||"
	const char*				ext;					//文件扩展名"a:\\bb\\cc\\a.txt" 取"txt"
	const char*				fileName;				//默认文件名如: "a:\\bb\\cc\\a.txt" 取"a.txt"
}T_GUI_FileDlgInf, *T_GUI_pFileDlgInf;

typedef struct tagPopMenuItem
{
	char str[20];		//字串
}PopMenuItem;

typedef struct tagPopuMenuInfo
{
	T_UWORD		    item_num;
	PopMenuItem*	pfirstitem;
	T_GUI_Point point;
	T_BOOL bDownFlag;
	T_WORD style;
	T_WORD Exstyle;
	T_UWORD defitem;
	T_GUI_Rect* pRect;			//指定列表框的区域
	T_WORD listStyle;			//指定列表框的风格
}PopuMenuInfo,*pPopuMenuInfo;


#ifdef	DL_DOWN

#define fnGUI_FileDialog				(*tpDL_GUITable->FileDialog)
#define fnGUI_FDlg_MemFree				(*tpDL_GUITable->FDlg_MemFree)
#define fnGUI_FDlg_GetPathNameLen		(*tpDL_GUITable->FDlg_GetPathNameLen)
#define fnGUI_FDlg_GetPathName			(*tpDL_GUITable->FDlg_GetPathName)
#define fnGUI_FDlg_GetFileName			(*tpDL_GUITable->FDlg_GetFileName)
#define fnGUI_FDlg_GetFileExt			(*tpDL_GUITable->FDlg_GetFileExt)
#define fnGUI_FDlg_GetFileTitle			(*tpDL_GUITable->FDlg_GetFileTitle)
#define fnGUI_FDlg_GetStatPosition		(*tpDL_GUITable->FDlg_GetStatPosition)
#define fnGUI_FDlg_GetNextPathName		(*tpDL_GUITable->FDlg_GetNextPathName)
#define fnGUI_FDlg_GetNextPathNameLen	(*tpDL_GUITable->FDlg_GetNextPathNameLen)
#define fnGUI_FDlg_GetFPathHead			(*tpDL_GUITable->FDlg_GetFPathHead)
#define fnGUI_FileDlgInit				(*tpDL_GUITable->FileDlgInit)
#define fnGUI_Own_PopuMenu				(*tpDL_GUITable->Own_PopuMenu)

#else

/**************************************************************************************
* 名    称: T_WORD fnGUI_FileDialog(const T_GUI_HWND hWHosting , 
							const  T_GUI_pFileDlgInf  pFileDlgInf)
* 功    能: 打开文件获保存文件对话框
* 参    数: T_GUI_HWND hWHosting    消息队列托管窗口句柄
			T_GUI_pFileDlgInf  pFileDlgInf		初始信息
			T_GUI_pFileDlgFPath pFDlgFPathH		选择了的文件链表头,用户要用该链表头来访问下选择了的文件路径
* 返 回 值: ID_OK 
			ID_CANCEL
*
* 修改历史:
*   版本    日期     作者     改动内容和原因
*   ----------------------------------------------------
*   1.0   2005.11.9  龚金华    基本的功能完成
**************************************************************************************/
T_WORD fnGUI_FileDialog(const T_GUI_HWND hWHosting , const  T_GUI_pFileDlgInf  pFileDlgInf);
/**************************************************************************************
* 名    称: void fnGUI_FDlg_MemFree(T_GUI_pFileDlgFPath pHead)
* 功    能: 释放链表
* 参    数: pRecFilePath pHead

* 返 回 值: 
			
*备		注: 
* 修改历史:
*   版本    日期     作者     改动内容和原因
*   ----------------------------------------------------
*   1.0   2005.10.30  龚金华    基本的功能完成
**************************************************************************************/
void  fnGUI_FDlg_MemFree(T_GUI_pFileDlgFPath pHead);
/**************************************************************************************
* 名    称: int fnGUI_FDlg_GetPathNameLen(const T_GUI_FileDlgFPath* pHead)  
* 功    能: 取得文件路径名长度
* 参    数: const T_GUI_FileDlgFPath* pHead			
* 返 回 值: 0  成功
			-1 失败
* 备	注: fname 空间要足够
			多选时返回字串中第一个文件路径名
*
* 修改历史:
*   版本    日期     作者     改动内容和原因
*   ----------------------------------------------------
*   1.0   2005.10.11  龚金华    基本的功能完成
**************************************************************************************/
int fnGUI_FDlg_GetPathNameLen(const T_GUI_FileDlgFPath* pHead) ; 
/**************************************************************************************
* 名    称: fnGUI_FDlg_GetFileName(char* fname, const T_GUI_FileDlgFPath* pHead )  
* 功    能: 取得文件路径名
* 参    数: char* fpath
			const T_GUI_FileDlgFPath* pHead
* 返 回 值: 0  成功
			-1 失败
* 备	注:  fname 空间要足够
			多选时返回字串中第一个文件路径名
*
* 修改历史:
*   版本    日期     作者     改动内容和原因
*   ----------------------------------------------------
*   1.0   2005.10.11  龚金华    基本的功能完成
**************************************************************************************/
int fnGUI_FDlg_GetPathName(char* fpath, const T_GUI_FileDlgFPath* pHead  ) ; 
/**************************************************************************************
* 名    称: fnGUI_FDlg_GetFileName(char*fname, const T_GUI_FileDlgFPath* pHead)
* 功    能: 取得文件名
* 参    数: char* fname
			const T_GUI_FileDlgFPath* pHead
* 返 回 值: 0  成功
			-1 失败
* 备	注:  fname 空间要足够
			多选时返回字串中第一个文件名
*
* 修改历史:
*   版本    日期     作者     改动内容和原因
*   ----------------------------------------------------
*   1.0   2005.10.11  龚金华    基本的功能完成
**************************************************************************************/
int fnGUI_FDlg_GetFileName(char*fname, const T_GUI_FileDlgFPath* pHead);
/**************************************************************************************
* 名    称: int fnGUI_FDlg_GetFileExt(char* ext, const T_GUI_FileDlgFPath* pHead)
* 功    能: 取得文件的后缀名
* 参    数: char* ext
			const T_GUI_FileDlgFPath* pHead
* 返 回 值: 0  成功
			-1 失败
* 备	注:  fname 空间要足够
			多选时返回字串中第一个文件的后缀名
*
* 修改历史:
*   版本    日期     作者     改动内容和原因
*   ----------------------------------------------------
*   1.0   2005.10.11  龚金华    基本的功能完成
**************************************************************************************/
int fnGUI_FDlg_GetFileExt(char* fext, const T_GUI_FileDlgFPath* pHead);
/**************************************************************************************
* 名    称: int fnGUI_FDlg_GetFileTitle(char* ftitle, const T_GUI_FileDlgFPath* pHead)
* 功    能: 取得文件的title
* 参    数: char* ftitle
			const T_GUI_FileDlgFPath* pHead
* 返 回 值: 0  成功
			-1 失败
* 备	注:  fname 空间要足够
			多选时返回字串中第一个文件的后缀名
*
* 修改历史:
*   版本    日期     作者     改动内容和原因
*   ----------------------------------------------------
*   1.0   2005.10.11  龚金华    基本的功能完成
**************************************************************************************/
int fnGUI_FDlg_GetFileTitle(char* ftitle, const T_GUI_FileDlgFPath* pHead);
/**************************************************************************************
* 名    称: int  fnGUI_FDlg_GetStatPosition( const T_GUI_FileDlgFPath* pHead)
* 功    能: 多选时 取文件路径的初始化操作
* 参    数: const T_GUI_FileDlgFPath* pHead			
* 返 回 值: 0  成功
			-1 失败
* 备	注: 要在使用fnGUI_FDlg_GetStatPosition之后			
*
* 修改历史:
*   版本    日期     作者     改动内容和原因
*   ----------------------------------------------------
*   1.0   2005.10.11  龚金华    基本的功能完成
**************************************************************************************/
int  fnGUI_FDlg_GetStatPosition(const T_GUI_FileDlgFPath* pHead);
/**************************************************************************************
* 名    称: int fnGUI_FDlg_GetNextPathName(char* fpath)
* 功    能: 多选时 取文件路径
* 参    数: char* fpath		
* 返 回 值: 0  成功
			-1 失败
* 备	注: 要在使用fnGUI_FDlg_GetStatPosition之后			
*
* 修改历史:
*   版本    日期     作者     改动内容和原因
*   ----------------------------------------------------
*   1.0   2005.10.11  龚金华    基本的功能完成
**************************************************************************************/
int fnGUI_FDlg_GetNextPathName(char* fpath);
/**************************************************************************************
* 名    称: int fnGUI_FDlg_GetNextPathNameLen()
* 功    能: 多选时 取文件路径的长度
* 参    数: const T_GUI_FileDlgFPath* pHead			
* 返 回 值: 0  成功
			-1 失败
* 备	注: 要在使用fnGUI_FDlg_GetStatPosition之后,	fnGUI_FDlg_GetNextPathName之前调用		
*
* 修改历史:
*   版本    日期     作者     改动内容和原因
*   ----------------------------------------------------
*   1.0   2005.10.11  龚金华    基本的功能完成
**************************************************************************************/
int fnGUI_FDlg_GetNextPathNameLen();
/**************************************************************************************
* 名    称: const T_GUI_FileDlgFPath* fnGUI_FDlg_GetFPathHead(void)
* 功    能: 取文件路径链表头
* 参    数: 		
* 返 回 值: const T_GUI_FileDlgFPath* 
			
* 备	注: 使用时判断返回值		
*
* 修改历史:
*   版本    日期     作者     改动内容和原因
*   ----------------------------------------------------
*   1.0   2005.10.11  龚金华    基本的功能完成
**************************************************************************************/
//const T_GUI_FileDlgFPath* fnGUI_FDlg_GetFPathHead(void);
T_GUI_FileDlgFPath* fnGUI_FDlg_GetFPathHead(void);
/**************************************************************************************
* 名    称: const T_GUI_FileDlgFPath* fnGUI_FDlg_GetFPathHead(void)
* 功    能: 文件对话框初始化
* 参    数: 		
* 返 回 值: 
			
* 备	注: 系统调用一次就可以了		
*
* 修改历史:
*   版本    日期     作者     改动内容和原因
*   ----------------------------------------------------
*   1.0   2005.10.11  龚金华    基本的功能完成
**************************************************************************************/
void fnGUI_FileDlgInit(void);



//在mp3 & record 中用到的list类型菜单
T_WORD fnGUI_Own_PopuMenu(PopuMenuInfo *pPMenuInfo ,T_GUI_HWND* hWnd_Own, T_GUI_HWND  hosting);


#endif

/*example:

void example_open(T_GUI_HWND hosting)
{
	T_WORD res;
	const	T_GUI_FileDlgFPath *pFPathHead;	
	T_GUI_FileDlgInf fileDlgInf1;   
	char buf[MAX_PATH*2];			
	memset(&fileDlgInf1,0,sizeof(T_GUI_FileDlgInf));				
	
	fileDlgInf1.bOpenFileDlg = TRUE;				
	fileDlgInf1.dwFlags = T_OFN_ALLOWMULTISELECT;				
	strcpy(fileDlgInf1.defualtDir,"a:\\mp3\\");				
	fileDlgInf1.filter="*.txt|*.mp3||";				
	fileDlgInf1.attrib =  0xff;				
					
	res =fnGUI_FileDialog(hosting,&fileDlgInf1);				
	if(res ==IDOK)				
	{				
		int pos;				
		pFPathHead = fnGUI_FDlg_GetFPathHead();			//本行是是必需调用的语句		
		res = fnGUI_FDlg_GetPathNameLen(pFPathHead);				
		res = fnGUI_FDlg_GetPathName(buf,pFPathHead);				
		res = fnGUI_FDlg_GetFileName(buf,pFPathHead);				
		res = fnGUI_FDlg_GetFileExt(buf,pFPathHead);				
		res = fnGUI_FDlg_GetFileTitle(buf,pFPathHead);				
		
		//单选时这里也是可以的,不过多选时必需用下面的方式
		pos= fnGUI_FDlg_GetStatPosition(pFPathHead);				
		while(!pos)				
		{				
			pos = fnGUI_FDlg_GetNextPathName(buf);				
		}				
		fnGUI_FDlg_MemFree(pFPathHead);					//本行是是必需调用的语句		
	}
	else if(res == IDCANCEL)
	{
		//to do other here
	}
}

void example_save(T_GUI_HWND hosting)
{
	T_WORD res;
	const	T_GUI_FileDlgFPath *pFPathHead;	
	T_GUI_FileDlgInf fileDlgInf1;   
	char buf[MAX_PATH*2];			
	memset(&fileDlgInf1,0,sizeof(T_GUI_FileDlgInf));				
	
	fileDlgInf1.bOpenFileDlg = FALSE;				
	fileDlgInf1.dwFlags = T_OFN_OVERWRITEPROMP;				
	strcpy(fileDlgInf1.defualtDir,"a:\\mp3\\");				
	fileDlgInf1.filter="*.txt|*.mp3||";				
	fileDlgInf1.attrib =  0xff;				
					
	res =fnGUI_FileDialog(hosting,&fileDlgInf1);				
	if(res ==IDOK)				
	{				
		int pos;				
		pFPathHead = fnGUI_FDlg_GetFPathHead();		//本行是必需调用的语句				
		res = fnGUI_FDlg_GetPathNameLen(pFPathHead);				
		res = fnGUI_FDlg_GetPathName(buf,pFPathHead);				
		res = fnGUI_FDlg_GetFileName(buf,pFPathHead);				
		res = fnGUI_FDlg_GetFileExt(buf,pFPathHead);				
		res = fnGUI_FDlg_GetFileTitle(buf,pFPathHead);				

		fnGUI_FDlg_MemFree(pFPathHead);				//本行是是必需调用的语句	
	}
	else if(res == IDCANCEL)
	{
		//to do other here
	}
}
*/

/*
 *	注意问题:
  1. fnGUI_FileDialog 的返回值是IDOK(确定)&IDCANCEL(取消),点了打开||保存是返回IDOK, 点了退出或取消或对话框内部因错误返回
  2. fnGUI_FileDialog 的返回值是IDOK时,一定要调用fnGUI_FDlg_GetFPathHead()(获取文件链表)& fnGUI_FDlg_MemFree()
	(释放文件链表),来释放内部申请的堆,返回IDCANCEL时不必调用内部有处理
  3. 多选文件时 用	fnGUI_FDlg_GetStatPosition & fnGUI_FDlg_GetNextPathName 来取得文件路径名
	fnGUI_FDlg_GetNextPathNameLen  要在使用fnGUI_FDlg_GetStatPosition之后,	fnGUI_FDlg_GetNextPathName之前调用

	fnGUI_FDlg_GetPathNameLen fnGUI_FDlg_GetPathName fnGUI_FDlg_GetFileName  fnGUI_FDlg_GetFileExt fnGUI_FDlg_GetFileTitle 
	只能取得链表中的第一个文件相关属性
 4. 可以设置fileDlgInf1.num 来限制多选文件个数 =0时则不限, 另外多选的文件文件名长度之和超过了单行编辑框长度限制后(3000bytes)
	之后的文件不入选
 5. 暂时不支持 shift &All 多选	
*/

#endif //_FILEOPEN_H_