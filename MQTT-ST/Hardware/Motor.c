#include "stm32f10x.h"                  // Device header
#include "PWM.h"

//初始化电机
void Motor_Init(void){
	PWM_Iint();
	RCC_APB2PeriphClockCmd (RCC_APB2Periph_GPIOB,ENABLE);
	GPIO_InitTypeDef Initgpio;
	Initgpio.GPIO_Mode  = GPIO_Mode_Out_PP;  
	Initgpio.GPIO_Pin = GPIO_Pin_12|GPIO_Pin_13|GPIO_Pin_14|GPIO_Pin_15;
	Initgpio.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOB,&Initgpio);
}

void Left_Forword(void){
	GPIO_SetBits (GPIOB,GPIO_Pin_12);
	GPIO_ResetBits (GPIOB,GPIO_Pin_13);
}

void Left_Backword(void){
	GPIO_ResetBits (GPIOB,GPIO_Pin_12);
	GPIO_SetBits (GPIOB,GPIO_Pin_13);
}

void Left_Stop(void){
	GPIO_ResetBits (GPIOB,GPIO_Pin_12);
	GPIO_ResetBits (GPIOB,GPIO_Pin_13);
}

//设置左轮速度(可以正负)  ARR 0-99
void Left_Speed(int8_t speed){
	if(speed==0){
		Left_Stop();
	}else if(speed>0){
		Left_Forword();
		TIM_SetCompare1 (TIM2,speed );
	}else if(speed<0){
		Left_Backword();
		TIM_SetCompare1 (TIM2,(-speed) );
	}
}

void Right_Forword(void){
	GPIO_SetBits (GPIOB,GPIO_Pin_14);
	GPIO_ResetBits (GPIOB,GPIO_Pin_15);
}

void Right_Backword(void){
	GPIO_ResetBits (GPIOB,GPIO_Pin_14);
	GPIO_SetBits (GPIOB,GPIO_Pin_15);
}

void Right_Stop(void){
	GPIO_ResetBits (GPIOB,GPIO_Pin_14);
	GPIO_ResetBits (GPIOB,GPIO_Pin_15);
}

//设置右轮速度(可以正负)
void Right_Speed(int8_t speed){
	if(speed==0){
		Right_Stop();
	}else if(speed>0){
		Right_Forword();
		TIM_SetCompare2 (TIM2,speed );
	}else if(speed<0){
		Right_Backword();
		TIM_SetCompare2 (TIM2,(-speed) );
	}

}

void Turn_Right(void ){
	Right_Forword();
	Left_Backword();
}

void Turn_Light(void ){
	Right_Backword();
	Left_Backword();
}
