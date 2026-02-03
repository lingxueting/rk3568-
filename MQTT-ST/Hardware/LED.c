#include "stm32f10x.h"                  // Device header
#include "LED.h"
void LED_Init (){
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA,ENABLE);
	GPIO_InitTypeDef Initstruct;
	Initstruct.GPIO_Mode = GPIO_Mode_Out_PP;
	Initstruct.GPIO_Pin = Led1|Led2|Led3;
	Initstruct.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOA,&Initstruct);
	GPIO_SetBits(GPIOA,Led1|Led2);
}

void LED1_ON (void){
	GPIO_ResetBits(GPIOA,Led1);
}

void LED1_OFF (void){
	GPIO_SetBits(GPIOA,Led1);
}

void LED1_Toggle (void){
	//读取当前PA1的引脚
	if(GPIO_ReadOutputDataBit(GPIOA,Led1) == 0){
		LED1_OFF();
	}else{
		LED1_ON();
	}
}
	
void LED2_ON (void){
	GPIO_ResetBits(GPIOA,Led2);
}

void LED2_OFF (void){
	GPIO_SetBits(GPIOA,Led2);
}

void LED2_Toggle (void){
	if(GPIO_ReadOutputDataBit(GPIOA,Led2) == 0){
		LED2_OFF();
	}else{
		LED2_ON();
	}
}

void LED3_ON (void){
	GPIO_ResetBits(GPIOA,Led3);
}

void LED3_OFF (void){
	GPIO_SetBits(GPIOA,Led3);
}

void LED3_Toggle (void){
	if(GPIO_ReadOutputDataBit(GPIOA,Led3) == 0){
		LED3_OFF();
	}else{
		LED3_ON();
	}
}


