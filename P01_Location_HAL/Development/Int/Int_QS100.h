#ifndef __INT_QS100_H__
#define __INT_QS100_H__

#include "usart.h"
#include "Com_Config.h"
#include "Com_Debug.h"
#include "Com_Util.h"

// 定义宏: 检查网络连接状态尝试次数
#define QS100_NET_CONNECT_TRY 5
// 定义宏：设置QS100发送数据的队列编号
#define QS100_SEQUENCE_ID 1

/**
 * @brief QS100 初始化
 * 
 * @note NB-IoT无线通讯模组 (蜂窝网络)
 */
void Int_QS100_Init(void);

/**
 * @brief QS100 向服务器发送数据
 * 
 * @param data 发送的数据
 * @param len 数据长度
 * @return CommonStatus_t 
 */
CommonStatus_t Int_QS100_SendSeverData(uint8_t *data, uint16_t len);

/**
 * @brief QS100 进入低功耗模式
 * 
 */
void Int_QS100_EnterLowPower(void);

/**
 * @brief QS100 退出低功耗模式
 * 
 */
void Int_QS100_ExitLowPower(void);

#endif /* __INT_QS100_H__ */
