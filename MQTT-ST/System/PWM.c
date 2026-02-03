#include "stm32f10x.h"                  // Device header

//Êä³öPWM²¨ÐÎ TIM2µÄCH1¡¢CH2
void PWM_Iint(void){
	RCC_APB1PeriphClockCmd (RCC_APB1Periph_TIM2,ENABLE );
	
	TIM_InternalClockConfig (TIM2 );
	
	TIM_TimeBaseInitTypeDef TimeInitstruct;
	TimeInitstruct.TIM_ClockDivision = TIM_CKD_DIV1 ;
	TimeInitstruct.TIM_CounterMode = TIM_CounterMode_Up ;
	TimeInitstruct.TIM_Period = 100-1;
	TimeInitstruct.TIM_Prescaler = 36-1;
	TimeInitstruct.TIM_RepetitionCounter = 0X00;
	TIM_TimeBaseInit(TIM2,&TimeInitstruct);
	
	
		RCC_APB2PeriphClockCmd (RCC_APB2Periph_GPIOA,ENABLE );
	GPIO_InitTypeDef InitGPIOstruct;
	InitGPIOstruct.GPIO_Mode = GPIO_Mode_AF_PP;
	InitGPIOstruct.GPIO_Pin = GPIO_Pin_0 | GPIO_Pin_1;
	InitGPIOstruct.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOA,&InitGPIOstruct);
	
	TIM_OCInitTypeDef InitOCstruct;
	TIM_OCStructInit (&InitOCstruct);
	InitOCstruct.TIM_OCMode = TIM_OCMode_PWM1;
	InitOCstruct.TIM_OCPolarity = TIM_OCPolarity_High;
	InitOCstruct.TIM_OutputState = TIM_OutputState_Enable ;
	InitOCstruct.TIM_Pulse =0;
	
	TIM_OC1Init(TIM2,&InitOCstruct);
	TIM_OC2Init(TIM2,&InitOCstruct);
	

	TIM_Cmd (TIM2,ENABLE);

}
