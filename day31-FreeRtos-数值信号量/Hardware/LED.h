#ifndef LED_H
#define LED_H

#define Led1 GPIO_Pin_1
#define Led2 GPIO_Pin_2

void LED_Init (void);
void LED1_ON (void);
void LED1_OFF (void);
void LED1_Toggle (void);

void LED2_ON (void);
void LED2_OFF (void);
void LED2_Toggle (void);


#endif
