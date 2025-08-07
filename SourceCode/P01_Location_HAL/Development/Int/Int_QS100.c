#include "Int_QS100.h"

// 定义全局变量 接收总的 AT 指令返回结果
uint8_t g_iot_full_buffer[256];
uint16_t g_iot_full_buffer_len = 0;

// 定义全局变量 接收单次 AT 指令返回结果
uint8_t g_iot_buffer[128];
uint16_t g_iot_buffer_len = 0;

// 定义全局变量 保存发送的 AT 命令
uint8_t g_iot_at_cmd[512];

// 定义全局变量 接收 socket链路号
uint8_t socket_id = 0;

// 定义全局变量 保存 十六 进制 字符串
uint8_t g_iot_hex_str[128];

/* 静态函数 **************************************************************************************/ 
// 静态函数: 发送 AT 指令
static void Int_QS100_SendATCmd(uint8_t *cmd)
{
    // 发送 AT 指令
    HAL_UART_Transmit(&huart3, cmd, strlen((char *)cmd), HAL_MAX_DELAY);

    // 清空总接收缓存
    memset(g_iot_full_buffer, 0, 256);
    g_iot_full_buffer_len = 0;

    do
    {
        // 清空单次接收缓存
        memset(g_iot_buffer, 0, 128);
        g_iot_buffer_len = 0;

        // 接收 AT 指令返回结果
        HAL_UARTEx_ReceiveToIdle(&huart3, g_iot_buffer, 128, &g_iot_buffer_len, HAL_MAX_DELAY);

        // 如果接收到数据
        if (g_iot_buffer_len > 0)
        {
            // 合并到总接收缓存
            memcpy(g_iot_full_buffer + g_iot_full_buffer_len, g_iot_buffer, g_iot_buffer_len);
            g_iot_full_buffer_len += g_iot_buffer_len;
        }

        // 查找是否包含 "OK" 和 "ERROR" 字符串
    } while (strstr((char *)g_iot_full_buffer, "OK") == NULL &&
             strstr((char *)g_iot_full_buffer, "ERROR") == NULL);
    // 打印 AT 指令返回结果
    // DEBUG_PRINTLN("%s长度:%d", g_iot_full_buffer, g_iot_full_buffer_len);
    // DEBUG_PRINTLN("---------------------------");
}

// 静态函数: QS100 软复位
static void Int_QS100_SoftReset(void)
{
    // 发送软复位的AT命令
    HAL_UART_Transmit(&huart3, "AT+RB\r\n", 7, HAL_MAX_DELAY);

    // 清空总接收缓存
    memset(g_iot_full_buffer, 0, 256);
    g_iot_full_buffer_len = 0;

    // 接收响应内容(接收定长数据)
    HAL_UART_Receive(&huart3, g_iot_full_buffer, 64, HAL_MAX_DELAY);

    // 判断是否是复位成功
    if (strstr((char *)g_iot_full_buffer, "SIMST:1") != NULL)
    {
        DEBUG_PRINTLN("QS100 软复位成功...");
    }
    else
    {
        DEBUG_PRINTLN("QS100 软复位失败...");
    }
}

// 静态函数: 检测网络连接状态
static CommonStatus_t Int_QS100_CheckNetworkStatus(void)
{
    // 发送AT指令，获取网络状态(附着)
    Int_QS100_SendATCmd("AT+CGATT=1\r\n");

    // 判断 附着是否成功 (g_iot_full_buffer中是否有OK)
    if (strstr((char *)g_iot_full_buffer, "OK") == NULL)
    {
        return COMMON_ERROR;
    }
    return COMMON_OK;
}

// 静态函数: 创建 TCP socket Client
static CommonStatus_t Int_QS100_CreateSocketClient(void)
{
    // 拼接AT指令
    sprintf((char *)g_iot_at_cmd, "AT+NSOCR=STREAM,6,0\r\n");
    // 发送AT指令，创建TCP socket Client
    Int_QS100_SendATCmd(g_iot_at_cmd);

    // 判断是否创建成功 (g_iot_full_buffer中是否有OK)
    if (strstr((char *)g_iot_full_buffer, "OK") == NULL)
    {
        return COMMON_ERROR;
    }

    // 提取 socket链路号 (+NSOCR:0)
    // 先跳过所有非 ':' 字符 → 匹配':'字符
    sscanf((char *)g_iot_full_buffer, "%*[^:]:%c", &socket_id);
    DEBUG_PRINTLN("socket_id:%c", socket_id);

    return COMMON_OK;
}

// 静态函数: QS100 连接服务器
static CommonStatus_t Int_QS100_ConnectServer(void)
{
    // 拼接AT指令
    sprintf((char *)g_iot_at_cmd, "AT+NSOCO=%c,%s,%d\r\n", socket_id, SERVER_IP, SERVER_PORT);

    // 发送AT指令，连接服务器
    Int_QS100_SendATCmd(g_iot_at_cmd);

    // 判断是否连接成功 (g_iot_full_buffer中是否有OK)
    if (strstr((char *)g_iot_full_buffer, "OK") == NULL)
    {
        return COMMON_ERROR;
    }
    return COMMON_OK;
}

// 静态函数: QS100 发送数据
static CommonStatus_t Int_QS100_SendServer(uint8_t *data, uint16_t len)
{
    // 发送数据 -------------------------------------------------------
    // 清空 十六 进制 字符串
    memset(g_iot_hex_str, 0, 128);

    // 将发送的数据转换为 十六进制 字符串
    for (uint16_t i = 0; i < len; i++)
    {
        sprintf((char *)g_iot_hex_str + (i * 2), "%02X", data[i]);
    }

    // 拼接AT指令 AT+NSOSD=<socket>,<length>,<data>,<flag>,<sequence>
    sprintf((char *)g_iot_at_cmd, "AT+NSOSD=%c,%d,%s,0x200,%d\r\n", socket_id, len, g_iot_hex_str, QS100_SEQUENCE_ID);
    // 发送AT指令，连接服务器
    Int_QS100_SendATCmd(g_iot_at_cmd);

    // 判断是否发送成功 (g_iot_full_buffer中是否有OK)
    if (strstr((char *)g_iot_full_buffer, "OK") == NULL)
    {
        return COMMON_ERROR;
    }
    // 发送数据 -----------------------------------------------------------
    // 检查发送状态 -------------------------------------------------------
    // 拼接AT指令 AT+SEQUENCE=<socket>,<sequence>
    sprintf((char *)g_iot_at_cmd, "AT+SEQUENCE=%c,%d\r\n", socket_id, QS100_SEQUENCE_ID);
    
    // 循环发送 AT 指令 检查发送状态 0:发送失败 1:发送成功 2:发送中
    while (1)
    {
        uint8_t status = 0;
        Int_QS100_SendATCmd(g_iot_at_cmd);
        // 提取发送状态
        sscanf((char *)g_iot_full_buffer, "%*[^\n]\n%c", &status);
        // 打印发送状态
        DEBUG_PRINTLN("发送状态:%c", status);
        if (status == '1')
        {
            break;
        }
        // 延时100ms
        Com_Delay_ms(100);
    }
    // 检查发送状态 -------------------------------------------------------

    return COMMON_OK;
}

// 静态函数: 关闭 socket 连接
static CommonStatus_t Int_QS100_CloseClient(void)
{
    // 拼接AT指令 AT+NSOCL=<socket>
    sprintf((char *)g_iot_at_cmd, "AT+NSOCL=%c\r\n", socket_id);
    // 发送AT指令，关闭 socket
    Int_QS100_SendATCmd(g_iot_at_cmd);
    // 判断是否关闭成功 (g_iot_full_buffer中是否有OK)
    if (strstr((char *)g_iot_full_buffer, "OK") == NULL)
    {
        return COMMON_ERROR;
    }
    return COMMON_OK;
}
/* 静态函数 **************************************************************************************/ 

void Int_QS100_Init(void)
{
    // // 退出低功耗模式 (由App_Uploader_Lowpower_Enter()函数调用统一退出低功耗模式)
    // Int_QS100_ExitLowPower();

    // 软复位
    Int_QS100_SoftReset();
    // 软复位延时,让QS100稳定
    Com_Delay_ms(1000);

    // 重新开启回显
    Int_QS100_SendATCmd("ATE1\r\n");

}

CommonStatus_t Int_QS100_SendSeverData(uint8_t *data, uint16_t len)
{
    // 1 检查网络连接状态
    uint8_t try_count = QS100_NET_CONNECT_TRY;
    while (try_count && Int_QS100_CheckNetworkStatus() != COMMON_OK)
    {
        DEBUG_PRINTLN("QS100 检查网络连接中...");
        try_count--;
        Com_Delay_ms(100);
        if (try_count == 0)
        {
            DEBUG_PRINTLN("QS100 检查网络连接失败...");
            return COMMON_ERROR;
        }
    }
    DEBUG_PRINTLN("QS100 检查网络连接成功...");

    // 2 创建 TCP socket Client
    try_count = QS100_NET_CONNECT_TRY;
    while (try_count && Int_QS100_CreateSocketClient() != COMMON_OK)
    {
        DEBUG_PRINTLN("QS100 创建TCP socket Client中...");
        try_count--;
        Com_Delay_ms(100);
        if (try_count == 0)
        {
            DEBUG_PRINTLN("QS100 创建TCP socket Client失败...");
            return COMMON_ERROR;
        }
    }
    DEBUG_PRINTLN("QS100 创建TCP socket Client成功...");

    // 3 连接服务器
    try_count = QS100_NET_CONNECT_TRY;
    while (try_count && Int_QS100_ConnectServer() != COMMON_OK)
    {
        DEBUG_PRINTLN("QS100 连接服务器中...");
        try_count--;
        Com_Delay_ms(100);
        if (try_count == 0)
        {
            DEBUG_PRINTLN("QS100 连接服务器失败...");
            return COMMON_ERROR;
        }
    }
    DEBUG_PRINTLN("QS100 连接服务器成功...");

    // 4 发送数据
    try_count = QS100_NET_CONNECT_TRY;
    while (try_count && Int_QS100_SendServer(data, len) != COMMON_OK)
    {
        DEBUG_PRINTLN("QS100 发送数据中...");
        try_count--;
        Com_Delay_ms(100);
        if (try_count == 0)
        {
            DEBUG_PRINTLN("QS100 发送数据失败...");
            return COMMON_ERROR;
        }
    }
    DEBUG_PRINTLN("QS100 发送数据成功...");

    // 5 关闭 Socket Client 连接
    try_count = QS100_NET_CONNECT_TRY;
    while (try_count && Int_QS100_CloseClient() != COMMON_OK)
    {
        DEBUG_PRINTLN("QS100 关闭 Socket Client 中...");

        try_count--;
        Com_Delay_ms(100);
        if (try_count == 0)
        {
            DEBUG_PRINTLN("QS100 关闭 Socket Client 失败...");

            return COMMON_ERROR;
        }
    }
    DEBUG_PRINTLN("QS100 关闭 Socket Client 成功...");

    return COMMON_OK;
}

void Int_QS100_EnterLowPower(void)
{
    // 发送低功耗模式的AT命令
    Int_QS100_SendATCmd("AT+FASTOFF=0\r\n");
}

void Int_QS100_ExitLowPower(void)
{
    // 拉高唤醒引脚,让高电平持续 100us~5s
    HAL_GPIO_WritePin(NB_WAKEUP_GPIO_Port, NB_WAKEUP_Pin, GPIO_PIN_SET);
    Com_Delay_ms(1000);

    // 拉低唤醒引脚,让 QS100 检测到高电平
    HAL_GPIO_WritePin(NB_WAKEUP_GPIO_Port, NB_WAKEUP_Pin, GPIO_PIN_RESET);
    Com_Delay_ms(100); // 保存稳定
}
