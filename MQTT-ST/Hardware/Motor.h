#ifndef MOTOR_H
#define MOTOR_H

//初始化电机
void Motor_Init(void);

void Left_Forword(void);

void Left_Backword(void);

void Left_Stop(void);

//设置左轮速度(可以正负)
void Left_Speed(int8_t speed);

void Right_Forword(void);

void Right_Backword(void);

void Right_Stop(void);

//设置左轮速度(可以正负)
void Right_Speed(int8_t speed);

void Turn_Right(void );

void Turn_Light(void );

#endif
