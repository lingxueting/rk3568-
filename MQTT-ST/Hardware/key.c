#include "stm32f10x.h"                  // Device header
#include "Delay.h"
void key_Init(void){
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB,ENABLE);
	GPIO_InitTypeDef Initstruct;
	Initstruct.GPIO_Pin = GPIO_Pin_1 | GPIO_Pin_11;
	Initstruct.GPIO_Speed = GPIO_Speed_50MHz;
	Initstruct.GPIO_Mode = GPIO_Mode_IPU; //上拉电阻，默认是高电平
	GPIO_Init(GPIOB,&Initstruct);
}

uint8_t getkeyNum(void){
	uint8_t keyNum = 0;
	if(GPIO_ReadInputDataBit(GPIOB,GPIO_Pin_1) == 0){
			Delay_ms(20);
			while(GPIO_ReadInputDataBit(GPIOB,GPIO_Pin_1) == 0);
			Delay_ms(20);
			keyNum = 1;
	}
	if(GPIO_ReadInputDataBit(GPIOB,GPIO_Pin_11) == 0){
			Delay_ms(20);
			while(GPIO_ReadInputDataBit(GPIOB,GPIO_Pin_11) == 0);
			Delay_ms(20);
			keyNum = 2;
	}
	return keyNum ;
}
