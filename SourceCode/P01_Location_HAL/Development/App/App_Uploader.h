#ifndef __APP_UPLOADER_H__
#define __APP_UPLOADER_H__

#include <stdlib.h>
#include "Com_Debug.h"
#include "Com_Util.h"
#include "Int_DS3553.h"
#include "Int_AT6558R.h"
#include "Int_QS100.h"
#include "Int_LLCC68.h"
#include "cJSON.h"
#include "App_Uploader_Lowpower.h"


/**
 * @brief 初始化上传器
 * 
 */
void App_Uploader_Init(void);

/**
 * @brief 上传数据
 * 
 */
void App_Uploader_Upload(void);

#endif /* __APP_UPLOADER_H__ */
