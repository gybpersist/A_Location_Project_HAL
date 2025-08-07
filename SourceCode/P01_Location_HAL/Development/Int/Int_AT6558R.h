#ifndef __INT_AT6558R_H__
#define __INT_AT6558R_H__

#include "usart.h"
#include "Com_Debug.h"
#include "Com_Util.h"
#include "Com_Config.h"

// 定义宏 AT6558R定位模块命令
#define AT6558R_CAS02_1HZ "PCAS02,1000"     //定位更新频率 1HZ
#define AT6558R_CAS06_GETINFO "PCAS06,1"    //查询产品信息

// 声明 外部变量
extern uint8_t g_full_gps_info[1024];  //保存接收到的完整的GPS数据
extern uint16_t g_gps_info_len;    //保存接收到的GPS数据长度

/**
 * @brief AT6558R定位模块 初始化
 * 
 */
void Int_AT6558R_Init(void);

/**
 * @brief 获取 GPS 信息
 * 
 * @note 该函数会将获取到的 GPS 信息保存到 g_full_gps_info 数组中
 * @note 长度保存到 g_gps_info_len 变量中
 */
void Int_AT6558R_GetGPSInfo(void);

/**
 * @brief AT6558R定位模块 进入低功耗模式

 * 
 */
void Int_AT6558R_EnterLowPower(void);

/**
 * @brief AT6558R定位模块 退出低功耗模式
 * 
 */
void Int_AT6558R_ExitLowPower(void);


#endif /* __INT_AT6558R_H__ */
