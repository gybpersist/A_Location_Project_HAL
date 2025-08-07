#include "Int_DS3553.h"

/* 静态函数 **************************************************************************************/ 
// 向 DS3553计步器 指定寄存器写入一个字节数据
static void DS3553_WriteReg(uint8_t reg_addr, uint8_t reg_data)
{
    // 1 拉低片选信号
    DS3553_CS_LOW;
    Com_Delay_ms(5); // 至少需要3ms

    // 2 向 DS3553计步器 写入数据
    HAL_I2C_Mem_Write(&hi2c1, DS3553_I2C_ADDR, reg_addr, I2C_MEMADD_SIZE_8BIT, &reg_data, 1, HAL_MAX_DELAY);

    // 3 拉高片选信号
    DS3553_CS_HIGH;
    Com_Delay_ms(12); // 至少需要10ms
}

// 从 DS3553计步器 指定寄存器读取一个字节数据
static uint8_t DS3553_ReadReg(uint8_t reg_addr)
{
    uint8_t reg_data = 0; // 用于存储读取到的寄存器数据

    // 1 拉低片选信号
    DS3553_CS_LOW;
    Com_Delay_ms(5); // 至少需要3ms

    // 2 从 DS3553计步器 读取数据
    HAL_I2C_Mem_Read(&hi2c1, DS3553_I2C_ADDR, reg_addr, I2C_MEMADD_SIZE_8BIT, &reg_data, 1, HAL_MAX_DELAY);

    // 3 拉高片选信号
    DS3553_CS_HIGH;
    Com_Delay_ms(12); // 至少需要10ms

    return reg_data;
}
/* 静态函数 **************************************************************************************/ 

void Int_DS3553_Init(void)
{
    // 0 获取芯片ID
    uint8_t chip_id = DS3553_ReadReg(DS3553_CHIP_ID_REG);
    DEBUG_PRINTF("DS3553_CHIP_ID = 0x%02X\n", chip_id);

    // 1 配置用户设置寄存器
    // 1.1 定义用户设置寄存器的默认值
    uint8_t user_set_value = 0x18;
    // 1.2 设置脉冲计数:关闭
    user_set_value &= ~(1 << 4);
    // 1.3 设置计步算法:计步器算法
    user_set_value |= (1 << 1);
    user_set_value &= ~(1 << 0);
    // 1.4 写入用户设置寄存器
    DS3553_WriteReg(DS3553_USER_SET_REG, user_set_value);
}

uint32_t Int_DS3553_GetSteps(void)
{
    // 1 读取步数寄存器的数据
    uint8_t steps_l = DS3553_ReadReg(DS3553_CNT_L_REG);
    uint8_t steps_m = DS3553_ReadReg(DS3553_CNT_M_REG);
	uint8_t steps_h = DS3553_ReadReg(DS3553_CNT_H_REG);

    // 2 合并步数数据
    uint32_t steps = ((uint32_t)steps_h << 16) | ((uint32_t)steps_m << 8) | (uint32_t)steps_l;
    return steps;
}
