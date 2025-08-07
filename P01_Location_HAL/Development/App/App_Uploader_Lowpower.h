#ifndef __APP_UPLOADER_LOWPOWER_H__
#define __APP_UPLOADER_LOWPOWER_H__

#include "rtc.h"
#include "Int_AT6558R.h"
#include "Int_QS100.h"

/**
 * @brief 进入低功耗模式
 * 
 * @note QS100 进入低功耗模式
 * @note AT6558R 进入低功耗模式
 * @note MCU 进入 standby 低功耗模式
 * @note rtc 闹钟唤醒,单位:秒
 * @param seconds 进入低功耗的唤醒时间,单位:秒
 */
void App_Uploader_Lowpower_Enter(uint32_t seconds);


/**
 * @brief 退出低功耗模式
 * 
 * @note QS100 退出低功耗模式
 * @note AT6558R 退出低功耗模式
 */
void App_Uploader_Lowpower_Exit(void);


#endif /* __APP_UPLOADER_LOWPOWER_H__ */
