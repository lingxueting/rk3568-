#include "stm32f10x.h"                  // Device header
#include "Serial.h"
#include <stdio.h>
#include "LED.h"
#include <string.h>
//初始化串口 USART TX-PA9 RX-PA10

uint8_t c = 0;

void Serial_Init(void){
	LED_Init ();
	//RCC
	RCC_APB2PeriphClockCmd (RCC_APB2Periph_USART1 ,ENABLE);
	RCC_APB2PeriphClockCmd (RCC_APB2Periph_GPIOA  ,ENABLE);
	//GPIO
	GPIO_InitTypeDef GPIOInit;
	GPIOInit.GPIO_Mode = GPIO_Mode_AF_PP ;
	GPIOInit.GPIO_Pin = GPIO_Pin_9;
	GPIOInit.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOA,&GPIOInit);
	
	GPIOInit.GPIO_Mode = GPIO_Mode_IPU ;
	GPIOInit.GPIO_Pin = GPIO_Pin_10;
	GPIOInit.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOA,&GPIOInit);
	
	//结构体
	USART_InitTypeDef USARTInit;
	USARTInit.USART_BaudRate = 9600;
	USARTInit.USART_HardwareFlowControl = USART_HardwareFlowControl_None ; //硬件流控，暂时不需要
	USARTInit.USART_Mode =USART_Mode_Tx|USART_Mode_Rx  ; //发送接收模式
	USARTInit.USART_Parity = USART_Parity_No ;
	USARTInit.USART_StopBits = USART_StopBits_1;
	USARTInit.USART_WordLength =USART_WordLength_8b ;
	USART_Init(USART1,&USARTInit);
	
	//配置接收数据的中断  什么时候产生中断 USART_IT_RXNE:RX not empty
	USART_ITConfig (USART1,USART_IT_RXNE ,ENABLE );
	
	NVIC_PriorityGroupConfig (NVIC_PriorityGroup_2);
	
	NVIC_InitTypeDef NVICInit;
	NVICInit.NVIC_IRQChannel = USART1_IRQn ;
	NVICInit.NVIC_IRQChannelCmd = ENABLE ;
	NVICInit.NVIC_IRQChannelPreemptionPriority = 1;
	NVICInit.NVIC_IRQChannelSubPriority = 1;
	NVIC_Init(&NVICInit);
	
	//启动
	USART_Cmd (USART1,ENABLE );
	
}

//发送一个字节
void SendByte(uint8_t data){
	USART_SendData (USART1,data);
	//USART_FLAG_TXE TXE : TX Empty 发送为空
	while(USART_GetFlagStatus (USART1,USART_FLAG_TXE )==RESET ); //等待发送寄存器（TDR）为空的时候才能执行发送代码
	//执行完数据寄存器（TDR） 一定是空的
	
}

//发送一个字节数组 主动告诉对方数组有多长
void SendArr(uint8_t *arr,uint16_t len){
	
	for(uint16_t i = 0;i<len;i++){
		SendByte(arr[i]);
	}

}
//发送一个字符串
void SendString(char *str){
	while(*str){
		SendByte(*str++);
	}
}

//发送数字 转换成ASC码
void SendNum(uint32_t num){
	uint8_t i = 10;
	char arr[11];
	arr[i] = '\0';
	do{arr[i]= num%10 +'0'; //数字转换成字符串
	}while(num != 0);
	SendString( &arr[i]);
}

//printf底层，默认会找fputc,找到之后，会把要打印的内容，一个个字符的交给fputc的参数ch
int  fputc(int ch,FILE *f){
	SendByte(ch);
	return ch;
}

char arr[100];
void dealTask();
//中断函数 什么时候接收数据
void USART1_IRQHandler(void ){

	if(USART_GetITStatus (USART1,USART_IT_RXNE)==SET ){
		//记录数组的索引位置
		static uint8_t index = 0;//函数中定义的变量如果是static,值在下一次进入函数的时候会保留下来
		//接收数据
		uint8_t data = USART_ReceiveData (USART1);
		//逻辑
		if(data=='@'){
			index = 0;
		}else if(data !='\r' && data !='\n'){
			arr[index++]= data;
		}else if(data == '\n'){
			arr[index]= '\0';
			SendString (arr);
			dealTask();
		}	
			//清除标志位
		USART_ClearITPendingBit (USART1,USART_IT_RXNE);
		
	}	
}

void dealTask(){
	//如果LED_ON,开灯
	if(strcmp (arr,"LED_ON")==0){
		LED1_ON();
		SendString("开灯成功");
	}else if(strcmp (arr,"LED_OFF")==0){
		LED1_OFF();
		SendString ("关灯成功");
	}else{
		SendString ("操作失败");
	}	
}
