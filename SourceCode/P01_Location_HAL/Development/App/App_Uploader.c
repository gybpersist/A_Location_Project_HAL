#include "App_Uploader.h"

// 定义全局变量,用来保存要上传的数据
UploadData_t g_upload_data;

// 定义全局变量,用来保存要上传的 JSON 字符串和长度
uint8_t g_upload_json_str[256];
uint16_t g_upload_json_str_len = 0;

/* 静态函数 **************************************************************************************/ 
/**
 * @brief 把定位信息转换为 cJSON 字符串格式
 * 
 */

static void App_Uploader_LocationInfo2cJSON(void)
{
    cJSON *upload_json = cJSON_CreateObject();
    cJSON_AddNumberToObject(upload_json,"lat",g_upload_data.lat);
    cJSON_AddStringToObject(upload_json,"lat_dir",(char *)g_upload_data.lat_dir);
    cJSON_AddNumberToObject(upload_json,"lon",g_upload_data.lon);
    cJSON_AddStringToObject(upload_json,"lon_dir",(char *)g_upload_data.lon_dir);
    cJSON_AddStringToObject(upload_json,"datetime",(char *)g_upload_data.datetime);

    // 2 把 cJSON 格式的数据 转换为字符串
    // char *upload_json_str = cJSON_Print(upload_json);
    // 2 把 cJSON 格式的数据 转换为紧凑型字符串
    char *upload_json_str = cJSON_PrintUnformatted(upload_json);

    // 3 将 cJSON 字符串保存到 全局变量中
    g_upload_json_str_len = strlen(upload_json_str);
    memcpy(g_upload_json_str,upload_json_str,g_upload_json_str_len);
    g_upload_json_str[g_upload_json_str_len] = '\0';    // 添加结束标记 '\0'

    // 4 释放 cJSON 字符串
    cJSON_Delete(upload_json);
    // 5 释放 cJSON 字符串内存
    free(upload_json_str);
}

/**
 * @brief 获取定位器信息
 * 
 */
static void App_Uploader_GetLocationInfo(void)
{
    uint8_t *gps_rmc = NULL; // 定位信息中的 RMC 部分
    uint8_t status = 0;      // 用来保存GPS信息的状态 A:有效 V:无效

    // 1 保证信息的有效
    do  // 如果 status 不是 'A' ,则一直循环
    {
    Int_AT6558R_GetGPSInfo(); // 获取 GPS 信息 ,存放在 g_full_gps_info 数组中

    // 提取 定位信息中的 RMC 部分
    // gps_rmc = (uint8_t *)strstr((char *)g_full_gps_info, "$GNRMC");
    gps_rmc = "$GNRMC,062405.000,A,3028.10517,N,11423.55259,E,0.00,0.00,020825,,,A,V*02";
    // 提取 RMC 中的定位状态
    // 有效数据：$GNRMC,062405.000,A,3028.10517,N,11423.55259,E,0.00,0.00,020825,,,A,V*02
    // 无效数据：$GNRMC,,V,,,,,,,,,,N,V*37
    sscanf((char *)gps_rmc, "$GNRMC,%*[^,],%c", &status); // %*[^,]: 跳过第一个逗号前的所有字符（时间字段），* 表示不存储该匹配结果
                                                                   // %c: 读取状态字符并存储到 status 变量中
    } while (status != 'A');
    DEBUG_PRINTLN("--------------------------");
    //   DEBUG_PRINTLN("GPS $GNRMC--> info : %s",gps_rmc);
    DEBUG_PRINTLN("GPS status : %c",status);

    // 2 提取有效信息 (提取出 经纬度/方向,时间,日期)
    // 2.1 定义变量 保存提取到的有效信息  
    double lat;         //纬度
    uint8_t lat_dir;    //纬度方向
    double lon;         //经度
    uint8_t lon_dir;    //经度方向
    uint8_t time[7];    //时间 时:分:秒 (UTC 时间)
    uint8_t date[7];    //日期 日-月-年
    // 2.2 从定位信息中提取经纬度、方向、时间和日期
    // $GNRMC,062405.000,A,3028.10517,N,11423.55259,E,0.00,0.00,020825,,,A,V*02
    sscanf((char *)gps_rmc,"$GNRMC,%6c.%*5c,%lf,%c,%lf,%c,%*lf,%*lf,%6c",
                                    time,&lat,&lat_dir,&lon,&lon_dir,date);

    // 3 处理时间和日期信息 datatime
    // 3.1 将信息处理成 YYYY-MM-DD HH:MM:SS 格式 (UTC 时间)
    uint8_t datatime[21] = {0}; 
    sprintf((char *)datatime,"20%c%c-%c%c-%c%c %c%c:%c%c:%c%c",date[4],date[5],date[2],date[3],date[0],date[1],time[0],time[1],time[2],time[3],time[4],time[5]);
    DEBUG_PRINTLN("UTC time : %s",datatime);
    // 3.2 将 UTC时间 转换为本地时间 (北京时间)
    Com_UTC2LocalTime(datatime, datatime);
    //   DEBUG_PRINTLN("local time : %s",datatime);

    // 4 处理经纬度信息 lat lon
    // 4.1 处理纬度信息 ddmm.mmmm 转换为 dd.mmmmmm (3028.10517 -> 30.2810517)
    lat = (uint8_t)(lat / 100) + (lat - (uint8_t)(lat / 100) * 100) / 60;
    // 4.2 处理经度信息 ddmm.mmmm 转换为 dd.mmmmmm
    lon = (uint8_t)(lon / 100) + (lon - (uint8_t)(lon / 100) * 100) / 60;
    // 4.3 打印经纬度信息
    //   DEBUG_PRINTLN("lat : %f,%c",lat,lat_dir);
    //   DEBUG_PRINTLN("lon : %f,%c",lon,lon_dir);
    //   DEBUG_PRINTLN("--------------------------");

    // 5 把获取到的 经纬度,方向,时间,日期 打包传到 UploadData_t 结构体
    g_upload_data.lat = lat;
    g_upload_data.lat_dir[0] = lat_dir;
    g_upload_data.lon = lon;
    g_upload_data.lon_dir[0] = lon_dir;
    strcpy((char *)g_upload_data.datetime,(char *)datatime);

    // 6 把定位信息转换为 cJSON 字符串格式
    App_Uploader_LocationInfo2cJSON();
}
/* 静态函数 **************************************************************************************/ 

void App_Uploader_Init(void)
{
    // 1 初始化计步器模块 DS3553
    Int_DS3553_Init();
    // 2 初始化定位模块 AT6558R
    Int_AT6558R_Init();
    // 3 初始化 NB-IOT 模块 QS100
    Int_QS100_Init();
    // 4 初始化 LORA 模块 LLCC68 (当 NB-IOT 无效时,再初始化 LORA 模块)
    // Int_LLCC68_Init();
}

void App_Uploader_Upload(void)
{
    // 1 获取芯片全球唯一ID 打包传到 UploadData_t 结构体
    sprintf((char *)g_upload_data.uuid,"%08x%08x%08x",HAL_GetUIDw2(),HAL_GetUIDw1(),HAL_GetUIDw0());
    DEBUG_PRINTLN("UUID : %s",g_upload_data.uuid);

    // 2 获取定位信息 打包传到 UploadData_t 结构体 ,并转换为 cJSON 字符串格式
    App_Uploader_GetLocationInfo();
    // 打印 cJSON 字符串
    // DEBUG_PRINTLN("upload_json_str : %s",g_upload_json_str);
    // 打印 cJSON 字符串长度
    // DEBUG_PRINTLN("upload_json_str_len : %d",g_upload_json_str_len);

    // 3 将 cJSON 字符串,通过 NB-IOT 模块上传
    CommonStatus_t  iot_status = Int_QS100_SendSeverData(g_upload_json_str,g_upload_json_str_len);
    if(iot_status == COMMON_OK)
    {
        DEBUG_PRINTLN("NB-IOT 上传成功");
        return;
    }
    else
    {
        DEBUG_PRINTLN("NB-IOT 上传失败!");
    }
    
    // 4 上传失败,再通过 LORA 模块上传
    Int_LLCC68_Init();
    uint8_t lor_status = Int_LLCC68_SendData(g_upload_json_str,g_upload_json_str_len);
    if(lor_status == 0)
    {
        DEBUG_PRINTLN("LORA 上传成功");
        return;
    }
    else
    {
        DEBUG_PRINTLN("LORA 上传失败!");
    }
    DEBUG_PRINTLN("上传服务器失败!!!");
}
