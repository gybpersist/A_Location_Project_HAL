#include "Int_AT6558R.h"

uint8_t g_full_gps_info[1024];  //保存接收到的完整的GPS数据
uint16_t g_gps_info_len = 0;    //保存接收到的GPS数据长度

/* 静态函数 **************************************************************************************/ 
/**
 * @brief 向 AT6558R定位模块 发送NMEA格式命令 [$cmd*checksum] 
 * 
 * @param cmd 要发送的NMEA格式命令
 * @note 该函数会自动计算校验和,并在命令前添加 $ 符号,并在命令后添加 校验和
 */
static void Int_AT6558R_SendCmd(const uint8_t *cmd)
{
    // 1 计算校验和
    uint8_t checksum = cmd[0];
    for (uint8_t i = 1; cmd[i] != '\0'; i++) {
        checksum ^= cmd[i];
    }

    // 2 拼接 NMEA格式命令
    uint8_t nmea_cmd[64];
    sprintf((char *)nmea_cmd, "$%s*%02X\r\n", cmd, checksum);

    // 3 发送 NMEA格式命令
    HAL_UART_Transmit(&huart2,nmea_cmd, strlen((char *)nmea_cmd), HAL_MAX_DELAY);
}
/* 静态函数 **************************************************************************************/ 

void Int_AT6558R_Init(void){
    // 退出低功耗模式 (由App_Uploader_Lowpower_Enter()函数调用统一退出低功耗模式)
    // Int_AT6558R_ExitLowPower();

    // 发送命令,设置 AT6558R定位更新频率:1HZ
    Int_AT6558R_SendCmd(AT6558R_CAS02_1HZ);

    // // 接收 GPS 数据
    // HAL_UARTEx_ReceiveToIdle(&huart2, g_full_gps_info, 1024,&g_gps_info_len,HAL_MAX_DELAY);
    // DEBUG_PRINTLN("\nGPS INFO: %s\n", g_full_gps_info);       // 打印接收到的GPS数据
    // DEBUG_PRINTLN("\nGPS INFO LEN: %d\n", g_gps_info_len);    // 打印GPS数据长度
}

void Int_AT6558R_GetGPSInfo(void)
{
    // 清空保存GPS信息的数组,并将长度设置为0
    memset(g_full_gps_info, 0, 1024);
    g_gps_info_len = 0;

    // 接收 GPS 数据
    HAL_UARTEx_ReceiveToIdle(&huart2, g_full_gps_info, 1024,&g_gps_info_len,HAL_MAX_DELAY);
}   

void Int_AT6558R_EnterLowPower(void){
    // 拉低 低功耗模式使能引脚
    HAL_GPIO_WritePin(GPS_EN_GPIO_Port, GPS_EN_Pin, GPIO_PIN_RESET);
}

void Int_AT6558R_ExitLowPower(void){
    // 拉高 低功耗模式使能引脚
    HAL_GPIO_WritePin(GPS_EN_GPIO_Port, GPS_EN_Pin, GPIO_PIN_SET);  
    Com_Delay_ms(2000);    // 延时至少1s
}
