#include "ESP8266.h"
#include "usart.h"
#include "stdio.h"

// ==================== 改成你自己的 ====================
#define WIFI_NAME      "1"
#define WIFI_PASS      "12345678"
#define BMF_UID        "8caaed990e414b6eaf5c472101231408"
#define BMF_TOPIC      "y6m9459ur004"
// ======================================================

void ESP8266_Init(void)
{
    // 1. 复位
    u1_printf("AT+RST\r\n");
    HAL_Delay(2000);  // 延时加长
    
    // 2. 设置为Station模式
    u1_printf("AT+CWMODE=1\r\n");
    HAL_Delay(1000);
    
    // 3. 断开之前的连接
    u1_printf("AT+CWQAP\r\n");
    HAL_Delay(1000);

    // 4. 连接WiFi
    u1_printf("AT+CWJAP=\"%s\",\"%s\"\r\n", WIFI_NAME, WIFI_PASS);
    HAL_Delay(8000);  // 这里给足8秒
    
    // 5. 配置巴法云MQTT
    u1_printf("AT+MQTTUSERCFG=0,1,\"NULL\",\"%s\",\"\",0,0,\"\"\r\n", BMF_UID);
    HAL_Delay(1500);
    
    u1_printf("AT+MQTTCLIENTID=0,\"client123\"\r\n");
    HAL_Delay(1500);
    
    // 6. 连接巴法云服务器
    u1_printf("AT+MQTTCONN=0,\"bemfa.com\",8344,1\r\n");
    HAL_Delay(3000);
}

// 上传垛信息
void ESP8266_UploadStack(int stack_id, int box_num, int ok)
{
    u1_printf("AT+MQTTPUB=0,0,\"%s\",0,0,\"id=%d,num=%d,ok=%d\"\r\n",
              BMF_TOPIC, stack_id, box_num, ok);
    HAL_Delay(100);
}

