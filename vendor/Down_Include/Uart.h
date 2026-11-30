#ifndef		_UART_H_
#define		_UART_H_

/* MSG_COM 的 wParam */
#define		MSG_COM_RECEIVED		0
#define		MSG_COM_SENT			1

/* flag bits */
#define		UART_FLAG_SENT			4
#define		UART_FLAG_RECEIVED		2

/* 错误码 */
#define		UART_ERR_NONE			 0		/* 正常           */
#define		UART_ERR_TIMEOUT		-1		/* 超时           */
#define		UART_ERR_OVERFLOW		-2		/* 接受缓冲区溢出 */
#define		UART_ERR_OVERRUN		-3		/* MCU缓冲区溢出  */
#define		UART_ERR_UNOPENED		-4		/* 没有打开串口   */
#define		UART_ERR_OPENED			-5		/* 已经打开串口   */
#define		UART_ERR_NOTSUPPORT		-6		/* 不支持         */
#define		UART_ERR_RECEIVE		-7		/* 接收错误       */

/* 模式 目前只支持串口通信 */
#define		UART_MODE_RS232			0		/* 通信模式为串口通信 */
#define		UART_MODE_IRDA			1		/* 通信模式为红外通信 */

/* 速率 目前和PC通讯只支持38400 */
#define		UART_BAUD_9600			0
#define		UART_BAUD_19200			1
#define		UART_BAUD_38400			2
#define		UART_BAUD_57600			3
#define		UART_BAUD_115200		4

/* 校验方式 目前无校验 */
#define		UART_PARITY_NONE		0		/* 无奇偶校验 */
#define		UART_PARITY_ODD			1		/* 奇校验     */
#define		UART_PARITY_EVEN		2		/* 偶校验     */
#define		UART_PARITY_RESERVED	3		/* 保留校验位 */

// for my small dev env
#ifdef		_FDBG
#define		T_GUI_HWND				int
#endif

#ifdef		DL_DOWM
#define	UartOpen						(*tpDL_GUITable->_uartopen)
#define	UartClose						(*tpDL_GUITable->_uartclose)
#define	UartRead						(*tpDL_GUITable->_uartread)
#define	UartWrite						(*tpDL_GUITable->_uartwrite)
#define	UartGetReceivedDataSize			(*tpDL_GUITable->_uartgetreceiveddatasize)
#define	UartGetOwner					(*tpDL_GUITable->_uartgetowner)
#else
/**************************************************************************************
* 名    称: UartInit
* 功    能: 初始化
* 参    数: 无
* 返 回 值: 无
* 说    明: 系统调用
**************************************************************************************/
void UartInit(void);

/**************************************************************************************
* 名    称: UartOpen
* 功    能: 打开串口
* 参    数: hWnd    : 接收消息的句柄
*           nMode   : 模式
*           nBaud   : 波特率
*           nParity : 校验方式
* 返 回 值: 错误码
**************************************************************************************/
int UartOpen(T_GUI_HWND hWnd, int nMode, int nBaud, int nParity);

/**************************************************************************************
* 名    称: UartClose
* 功    能: 关闭串口
* 参    数: 无
* 返 回 值: 无
**************************************************************************************/
void UartClose(void);

/**************************************************************************************
* 名    称: UartRead
* 功    能: 从串口接收数据
* 参    数: pBuf         : 接收缓冲区
*           nBytesToRead : 需要接收的字节数
*           pBytesRead   : 实际接收的字节数
* 返 回 值: 错误码
**************************************************************************************/
int UartRead(unsigned char* pBuf, int nBytesToRead, int* pBytesRead);

/**************************************************************************************
* 名    称: UartWrite
* 功    能: 向串口发送数据
* 参    数: pBuf          : 发送缓冲区
*           nBytesToWrite : 需要发送的字节数
*           pBytesWritten : 实际发送的字节数
* 返 回 值: 错误码
**************************************************************************************/
int UartWrite(const unsigned char* pBuf, int nBytesToWrite, int* pBytesWritten);

/**************************************************************************************
* 名    称: UartGetReceivedDataSize
* 功    能: 获得已经接收的数据大小
* 参    数: 无
* 返 回 值: 数据大小
**************************************************************************************/
int UartGetReceivedDataSize(void);

/**************************************************************************************
* 名    称: UartGetOwner
* 功    能: 获得拥有者窗口句柄
* 参    数: 无
* 返 回 值: 窗口句柄
**************************************************************************************/
T_GUI_HWND UartGetOwner(void);

#endif		// DL_DOWN
#endif		/* _UART_H_ */

/**************************************************************************************
                                   END  OF  FILE
**************************************************************************************/