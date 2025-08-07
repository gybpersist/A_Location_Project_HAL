#ifndef __COM_CONFIG_H__
#define __COM_CONFIG_H__

#include <stdint.h>

// 定义服务器信息
#define SERVER_IP "192.168.1.100"
#define SERVER_PORT 8080

// 自定义枚举类型,表示成功或失败的状态
typedef enum {
    COMMON_ERROR = 0,   //失败
    COMMON_OK = 1,      //成功
} CommonStatus_t;

// 自定义结构体类型 ,表示定位器要上传的数据
typedef struct {
    uint8_t uuid[25];  //使用STM32单片机全球芯片唯一代码,96位

    uint32_t steps;    //步数信息

    float lat;         //纬度信息
    uint8_t lat_dir;   //纬度方向   北纬 N   南纬 S
    float lon;         //经度信息
    uint8_t lon_dir;   //经度方向   东经 E   西经 W
} UploadData_t;

#endif /* __COM_CONFIG_H__ */
