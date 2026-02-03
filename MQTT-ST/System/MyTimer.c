#include "stm32f10x.h"                  // Device header
#include "MyTimer.h"
#include "LED.h"
#include "Delay.h"

int32_t num = 0;

int32_t getNum(void){
		return num;
}
void MyTimer_Init(void){

	//开启定时器时钟
	RCC_APB1PeriphClockCmd (RCC_APB1Periph_TIM2,ENABLE );
	
	//确定定时器外部时钟的来源   配置TIM2的外部时钟来源
	//给定时器2，配置一个外部时钟 配置外部时钟
	
	RCC_APB2PeriphClockCmd (RCC_APB2Periph_GPIOA,ENABLE);
	
	GPIO_InitTypeDef Initgpio;
	Initgpio.GPIO_Mode = GPIO_Mode_IPU;
	Initgpio.GPIO_Pin = GPIO_Pin_0;
	Initgpio.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOA,&Initgpio);
	
	//TIM_ExtTRGPSC_OFF  ： uint16_t TIM_ExtTRGPrescaler 是否需要经过预分频器（PSC）分频 OFF代表不分频
	//TIM_ExtTRGPolarity_NonInverted ： uint16_t TIM_ExtTRGPolarity 需不需极性翻转
	//0x0F ：uint16_t ExtTRGFilter  需不需要滤波 0x0F 代表需要 ；0x00 代表不需要
	
	//使用ETR外部时钟  一般使用PA0
	TIM_ETRClockMode2Config(TIM2 , TIM_ExtTRGPSC_OFF, TIM_ExtTRGPolarity_NonInverted, 0x0F);
	
	//配置TIM2的时基单元
	TIM_TimeBaseInitTypeDef TimeBaseStruct;
	TimeBaseStruct.TIM_ClockDivision = TIM_CKD_DIV1 ;     //进入预分频器之前不分频
	TimeBaseStruct.TIM_CounterMode = TIM_CounterMode_Up;   //向上计数模式
	TimeBaseStruct.TIM_Period  = 5-1 ;      //ARR 自动重装计数器	连接旋转编码器，旋转5次开始重新计数，中断进行一次
	TimeBaseStruct.TIM_Prescaler = 1-1 ;     //PSC预分频器  不进行分频
	TimeBaseStruct.TIM_RepetitionCounter = 0x00;  //定时器重复计数
	TIM_TimeBaseInit(TIM2, &TimeBaseStruct);   
	
	TIM_ClearFlag (TIM2 ,TIM_IT_Update);  //清除标志位，一般在非中断中使用 清除TIM_TimeBaseInit（）运行自动产生的一次中断
	
	//配置定时器中断  定时器更新中断的时候产生中断
	TIM_ITConfig(TIM2,TIM_IT_Update,ENABLE );
	
	//配置中断 内部中断只需要NVIC
	NVIC_InitTypeDef Initnvic;
	Initnvic.NVIC_IRQChannel = TIM2_IRQn;
	Initnvic.NVIC_IRQChannelCmd = ENABLE;
	Initnvic.NVIC_IRQChannelPreemptionPriority = 0; 
	Initnvic.NVIC_IRQChannelSubPriority = 0;
	NVIC_Init(&Initnvic);
	
	
	//启动定时器
	TIM_Cmd(TIM2 ,ENABLE);
	
	
}

//定时器的中断函数
void TIM2_IRQHandler(){
	if(TIM_GetITStatus (TIM2 ,TIM_IT_Update) == SET ){
//			while(1){
//				uint16_t i = 1000/(TIM_GetCounter (TIM2 )+1);
//				LED1_Toggle ();
//				Delay_ms(i);
//				LED2_Toggle ();
//				Delay_ms(i);
//				LED3_Toggle ();
//				Delay_ms(i);
//			}
		num++;
	}
	//清除标志位  这个函数是在中断中使用的
	TIM_ClearITPendingBit (TIM2 ,TIM_IT_Update);
}

