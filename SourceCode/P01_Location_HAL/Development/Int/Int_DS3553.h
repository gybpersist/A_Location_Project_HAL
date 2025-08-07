#ifndef __INT_DS3553_H__
#define __INT_DS3553_H__

#include "Com_Debug.h"
#include "Com_Util.h"
#include "i2c.h"

// 定义 DS3553 I2C 地址
#define DS3553_I2C_ADDR 0x4E

// 定义 DS3553 内部寄存器地址
#define DS3553_CHIP_ID_REG 0x01   // 芯片ID寄存器
#define DS3553_USER_SET_REG 0xC3  // 用户设置寄存器
#define DS3553_CNT_L_REG 0xC4     // 低8位步数寄存器
#define DS3553_CNT_M_REG 0xC5     // 中8位步数寄存器
#define DS3553_CNT_H_REG 0xC6     // 高8位步数寄存器

//片选信号的拉高拉低
#define DS3553_CS_HIGH HAL_GPIO_WritePin(DS3553_CS_GPIO_Port, DS3553_CS_Pin, GPIO_PIN_SET)
#define DS3553_CS_LOW HAL_GPIO_WritePin(DS3553_CS_GPIO_Port, DS3553_CS_Pin, GPIO_PIN_RESET)

/**
 * @brief 初始化 DS3553计步器
 * 
 */
void Int_DS3553_Init(void);

/**
 * @brief 获取 DS3553计步器 步数
 * 
 * @return uint32_t 步数
 */
uint32_t Int_DS3553_GetSteps(void);

#endif /* __INT_DS3553_H__ */

// 计步传感器 DS3553 集成了一个高精度、高分辨率的明皜加速度传感器，
// 和一个 8 位低功耗嵌入式微控器的专用架构。由于其低功耗、高精度的性
// 能优势，被广泛的应用于各种智能穿戴式计步产品,包括手环、计步鞋、计步器、运动耳机等。
// 通过I2C与STM32进行通信。
