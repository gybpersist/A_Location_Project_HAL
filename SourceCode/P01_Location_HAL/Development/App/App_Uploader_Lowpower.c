#include "App_Uploader_Lowpower.h"

// 静态函数: 多少秒后 rtc 闹钟唤醒
static void App_Uploader_Lowpower_SetRtcAlarm(uint32_t seconds)
{
    // 1 获取当前时间
    RTC_TimeTypeDef sTime;
    HAL_RTC_GetTime(&hrtc,&sTime,RTC_FORMAT_BIN);

    // 2 设置闹钟时间
    sTime.Seconds += (seconds - 1);
    RTC_AlarmTypeDef sAlarm = {
        sTime,
        1
    };
    HAL_RTC_SetAlarm(&hrtc,&sAlarm,RTC_FORMAT_BIN);
}


void App_Uploader_Lowpower_Enter(uint32_t seconds)
{
    // 0 将进入低功耗模式 seconds 秒后唤醒
    DEBUG_PRINTF("进入低功耗模式 %d 秒后唤醒......",seconds);

    // 1 QS100(NB-IOT)定位模块 进入低功耗模式
    Int_QS100_EnterLowPower();

    // 2 AT6558R定位模块 进入低功耗模式
    Int_AT6558R_EnterLowPower();

    // 3 设置 rtc 闹钟 seconds 秒后唤醒 
    App_Uploader_Lowpower_SetRtcAlarm(seconds);

    // 4 MCU 进入 standby 低功耗模式
    // 4.1 进入前先清除 清除 WUF 标志位
    __HAL_PWR_CLEAR_FLAG(PWR_FLAG_WU);
    // 4.2 进入 standby 低功耗模式
    HAL_PWR_EnterSTANDBYMode();
}

void App_Uploader_Lowpower_Exit(void)
{
    // 0 退出低功耗模式
    DEBUG_PRINTLN("退出低功耗模式......");

    // 1 QS100(NB-IOT)定位模块 退出低功耗模式
    Int_QS100_ExitLowPower();

    // 2 AT6558R定位模块  退出低功耗模式
    Int_AT6558R_ExitLowPower();
}
