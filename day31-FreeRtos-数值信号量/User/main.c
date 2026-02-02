#include "stm32f10x.h"
#include "Delay.h" 
#include "FreeRTOS.h" //使用FreeRTOS必须导入的头文件
#include "task.h" //管理任务
#include "LED.h"
#include "Serial.h"
#include "string.h"
#include "stdio.h"
#include "queue.h"
#include "semphr.h"  //引入信号量的头文件
/**
	数值信号量
*/

//定义信号量的句柄
SemaphoreHandle_t xCounting;

void task1(void *arg){
	
	while(1){
			vTaskDelay (1000);
			uxSemaphoreGetCount (xCounting);//还剩多少信号量 
		//获取信号量
		if(xSemaphoreTake(xCounting,portMAX_DELAY ) == pdTRUE  ){
			printf("task1 take remain:%ld",	uxSemaphoreGetCount (xCounting));
		}
	}
	
}

void task2(void *arg){
	
	while(1){
		vTaskDelay (5000);
	//释放信号量
		for(uint8_t i =0;i<3;i++){
			if(xSemaphoreGive (xCounting) == pdTRUE  ){
				printf ("give  remain:%ld",	uxSemaphoreGetCount (xCounting));
			}
		}
		
	}

}

int main()
{
	Serial_Init ();
	
	//创建信号量，最大是三个，初始值是3
	xCounting = xSemaphoreCreateCounting  (3,3);
	if(xCounting == NULL){
		SendString("fail");
		while(1);
	}
	
	xTaskCreate (task1,"task1",256,NULL,2,NULL);
	xTaskCreate (task2,"task2",256,NULL,1,NULL);
	//启动 就绪状态
	vTaskStartScheduler ();
	
	
 	while(1){	
		
	}
	
}
