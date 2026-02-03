#include "stm32f10x.h"                  // Device header
#include "Delay.h"
#include "OLED.h"
#include "LED.h"
#include "key.h"
#include "PWM.h"
#include "Motor.h"
#include "Serial.h"
#include <stdio.h>
#include <string.h>

int main(){
	OLED_Init();
	Serial_Init();
	Delay_ms(2000); // 延长初始化延时，确保ESP8266上电就绪
    SendString("System Start...\r\n");
	
	// Step 1: 测试AT指令（基础通信验证）
    SendString("Step 1: Testing AT...\r\n");
    SendATCommand("AT");
    Delay_ms(1000); // 等待"OK"响应
	
    // Step 2: 设置WiFi模式为STA
    SendString("Step 2: Set WiFi Mode to STA...\r\n");
    SendATCommand("AT+CWMODE=1");
    Delay_ms(2000); // 模式切换需要更长延时
	
    // Step 3: 关闭多连接（单连接模式）
    SendString("Step 3: Disable MultiConn...\r\n");
    SendATCommand("AT+CIPMUX=0");
    Delay_ms(1000);
	
    // Step 4: 连接WiFi（延长到5秒，确保稳定获取IP）
    SendString("Step 4: Connect WiFi...\r\n");
    SendATCommand("AT+CWJAP=\"srcn\",\"2001215zxcvbnm\""); 
    Delay_ms(5000); 
	
    // Step 5: MQTT用户配置（使用串口调试工具验证过的指令）
    SendString("Step 5: MQTT User Config...\r\n");
    // 重点：替换为你串口工具验证的指令，注意引号转义
    SendATCommand("AT+MQTTUSERCFG=0,1,\"NULL\",\"lingxueting\",\"2001215zxcvbnm\",0,0,\"\"");
    Delay_ms(2000); // MQTT配置需等待模块解析
	
	// Step 6: 设置MQTT Client ID（串口工具验证的指令）
    SendString("Step 6: Set MQTT Client ID...\r\n");
    SendATCommand("AT+MQTTCLIENTID=0,\"ling02\"");   
    Delay_ms(2000);	
	
    // Step 7: 连接MQTT服务器
    SendString("Step 7: MQTT Connect...\r\n");
    SendATCommand("AT+MQTTCONN=0,\"broker.emqx.io\",1883,1");
    Delay_ms(3000); // 连接服务器需要更长时间	
	
    // Step 8: 订阅主题
    SendString("Step 8: Subscribe Topic...\r\n");
    SendATCommand("AT+MQTTSUB=0,\"Send\",1");
    Delay_ms(1000);
	
	// 循环发布消息
	while(1){	
		SendString("Publishing...\r\n");
		// 发布指令保持和串口工具一致
		SendATCommand("AT+MQTTPUB=0,\"Send\",\"{\\\"msg\\\":\\\"Hello STM32\\\"}\",1,0");
		Delay_ms(5000); // 每5秒发布一次		
		
		// 可选：打印模块响应，排查问题
		if(USART_RX_STA > 0) {
			SendString("Module Response: ");
			SendString(USART_RX_BUFFER);
			SendString("\r\n");
			// 清空缓冲区
			memset(USART_RX_BUFFER, 0, RX_BUFFER_SIZE);
			USART_RX_STA = 0;
		}
	}
}