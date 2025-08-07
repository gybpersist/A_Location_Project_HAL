### C语言函数

##### #include \<stdio>

###### ①`重定义 fputc 函数`

```c
// (寄存器)重定义 fputc 函数
int fputc(int ch,FILE *stream){
    // 使用串口将 ch 发送出去
    Dri_USART1_TransmitByte(ch);
    // 返回 ch
    return ch;
}

// (HAL)重定义 fputc 函数
int fputc(int ch, FILE *f)
{
    HAL_UART_Transmit(&huart1, (uint8_t *)&ch, 1, 0xFFFF);
    return ch;
}
```

###### ②`DEBUG_PRINTF (调试打印)`

```c
#include <stdio.h>
#include <string.h>
#include "usart.h"

// 定义一个宏，用于开启或关闭调试模式 (通过定义或注释掉这行来开启或关闭调试模式)
#define DEBUG_MODE  

#ifdef DEBUG_MODE
// 定义一个宏，用于获取文件名（不包含路径）
#define __FILE_NAME_PER__ (strrchr(__FILE__, '/') ? strrchr(__FILE__, '/') + 1 : __FILE__)
#define __FILE_NAME__ (strrchr(__FILE_NAME_PER__, '\\') ? strrchr(__FILE_NAME_PER__, '\\') + 1 : __FILE_NAME_PER__)
// 例如:  DEBUG_PRINTF("hello world!\n");  -->  [main.c:93]hello world!
#define DEBUG_PRINTF(format,...) printf("[%s:%d]" format,__FILE_NAME__,__LINE__,##__VA_ARGS__)
#define DEBUG_PRINTLN(format,...) printf("[%s:%d]" format "\n",__FILE_NAME__,__LINE__,##__VA_ARGS__)
#else
#define DEBUG_PRINTF(format,...)
#endif // DEBUG_MODE
```

###### ③`ssprintf`

```c
int sprintf(char *str, const char *format, ...); //将格式化的数据写入字符串缓冲区
字符数量 sprintf(存储格式化后的结果字符串,"要保存%s的字%d符串",ABC,66);
结果:
数量 :12
保存的地方 = "要保存ABC的字66符串"
```

```c
#include <stdio.h>

int main() {
    char str[20] = {0};
    int year = 2025;
    int month = 8;
    int day = 3;
    int hour = 16;
    int minute = 30;
    int second = 45;
    int count;

    // 正确格式化日期时间字符串
    count = sprintf(str, "%d-%02d-%02d %02d:%02d:%02d",
                  year, month, day,
                  hour, minute, second);

    // 输出结果
    printf("str:%s ,count:%d\n", str, count);
    return 0;
}

结果:
str:2025-08-03 16:30:45 ,count:6
```

###### ④`sscanf`

```c
int sscanf(const char *str, const char *format, ...);	//从str中提取特定的字符串
字符数量 sscanf(从str提取,"要保存%s的字%d符串",要存放的地址,要存放的地址);
```

```c
#include <stdio.h>

int main() {
    char str[] = "name: Alice, id: 1001";
    char name[20];
    int id;
    
    sscanf(str, "name: %s, id: %d", name, &id);
    printf("name: %s, id: %d\n", name, id); // 输出：name: Alice, id: 1001
    return 0;
}

结果:
name: Alice, id: 1001
```

##### #include \<time.h>

```c
// 定义结构体:保存时间戳转换的时间
typedef struct
{
   uint16_t year;   // 年 
   uint8_t month;   // 月
   uint8_t day;     // 日
   uint8_t hour;    // 时
   uint8_t minute;  // 分
   uint8_t second;  // 秒
} DataTime_t;
```

###### ①`mktime() `

```c
time_t mktime(struct tm *timeptr);           // [将时间结构体转换为时间戳]
```

```c
// 将日期时间处理为时间戳
struct tm tm_datatime;
tm_datatime.tm_year = datatime.year - 1900;
tm_datatime.tm_mon = datatime.month - 1;
tm_datatime.tm_mday = datatime.day;
tm_datatime.tm_hour = datatime.hour;
tm_datatime.tm_min = datatime.minute;
tm_datatime.tm_sec = datatime.second;
tm_datatime.tm_isdst = 0;
time_t timestamp = mktime(&tm_datatime);    // 将时间结构体转换为时间戳
```

###### ②`localtime()`

```c
struct tm *localtime(const time_t *timer);   // 将时间戳转换为时间结构体
```

```c
// 将时间戳转换为时间结构体
struct tm *tm_datatime = localtime(&timestamp);

// 将时间戳转换为本地时间结构体
datatime = localtime(&timestamp);
// 从时间结构体中提取日期时间信息
DataTime_t datatime;
datatime.year = tm_datatime->tm_year + 1900;
datatime.month = tm_datatime->tm_mon + 1;
datatime.day = tm_datatime->tm_mday;
datatime.hour = tm_datatime->tm_hour;
datatime.minute = tm_datatime->tm_min;
datatime.second = tm_datatime->tm_sec;
```

```c
/**
 * @brief 将 UTC 时间转换为本地时间(北京时间)
 * 
 * @param utc_time 要转换的 UTC 时间
 * @param local_time 转换好的本地时间(北京时间)
 * @note 输入的 utc_time 格式为 "YYYY-MM-DD hh:mm:ss"
 * @note 输出的 local_time 格式为 "YYYY-MM-DD hh:mm:ss"
 */
void Com_UTC2LocalTime(uint8_t *utc_time, uint8_t *local_time)
{
    struct tm utc_tm;       //定义 UTC 时间结构体 ,保存 UTC 时间
    struct tm *local_tm;     //定义本地时间结构体指针 ,保存本地时间

    // 将 UTC 时间字符串转换为 UTC 时间结构体
    sscanf((char *)utc_time, "%04d-%02d-%02d %02d:%02d:%02d", &utc_tm.tm_year, &utc_tm.tm_mon, &utc_tm.tm_mday, &utc_tm.tm_hour, &utc_tm.tm_min, &utc_tm.tm_sec);
    // 调整年份和月份
    utc_tm.tm_year -= 1900;
    utc_tm.tm_mon -= 1;
    // 将 UTC 时间结构体转换为时间戳
    time_t timestamp = mktime(&utc_tm);
    // 将时间戳加上 8 小时 ,变成本地时间的时间戳
    timestamp += 8 * 60 * 60;
    // 将时间戳转换为本地时间结构体
    local_tm = localtime(&timestamp);
    // 将本地时间结构体转换为字符串  YYYY-MM-DD HH:MM:SS 格式
    sprintf((char *)local_time, "%04d-%02d-%02d %02d:%02d:%02d", local_tm->tm_year + 1900, local_tm->tm_mon + 1, local_tm->tm_mday, local_tm->tm_hour, local_tm->tm_min, local_tm->tm_sec);
}
```

##### #include \< string.h >

###### ①`strstr`

```c
//字符串查找函数，用于在一个字符串中查找另一个字符串的首次出现位置
char *strstr(const char *haystack, const char *needle); 
// 在字符串haystack中找字符串needle,若找到 needle，返回指向 haystack 中首次出现 needle 的起始位置的指针
```

```c
#include <stdio.h>
#include <string.h>

int main() {
    const char *str = "hello world, hello qs100";
    printf("%s\n", strstr(str,"wo")); // 指向首次出现的"wo",一直输出到字符串结束符 \0
    return 0;
}

结果:
world, hello qs100
```

###### ②`memset`

```c
// 将一块内存区域的每个字节都设置为指定的值
void *memset(void *ptr, int value, size_t num);		//可用于清空字符串
memset("要设置的字符串",0,字符串长度)	//可用于清空字符串
```

```c
uint8_t buffer[256] = "hello"
memset(buffer, 0, 256);				//可用于清空字符串
```

###### ③ `memcpy`  

```c
// 将一块内存区域的内容复制到另一块内存区域
void *memcpy(void *dest, const void *src, size_t n);	//
memcpy(复制的目的地,要复制的内容,要复制的字节数);
```

```c
int src_arr[] = {1, 2, 3, 4, 5};
int dest_arr[5];
    
// 复制整数数组
memcpy(dest_arr, src_arr, sizeof(src_arr));
```

```c
memset(g_iot_full_buffer, 0, 256);
g_iot_full_buffer_len = 0;

// 把 g_iot_buffer 按顺序放到 g_iot_full_buffer 上
memcpy(g_iot_full_buffer + g_iot_full_buffer_len, g_iot_buffer, g_iot_buffer_len);
g_iot_full_buffer_len += g_iot_buffer_len;
g_iot_full_buffer[g_iot_full_buffer_len] = '\0';	//memcpy 不会主动添加'\0'
```





