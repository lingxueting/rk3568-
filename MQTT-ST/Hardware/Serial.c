#include "stm32f10x.h"                  // Device header
#include "Serial.h"
#include <stdio.h>
#include "LED.h"
#include <string.h>
#include "Delay.h"

#define RX_BUFFER_SIZE 200 
char USART_RX_BUFFER[RX_BUFFER_SIZE]; 
uint8_t USART_RX_STA = 0; 

// 清空接收缓冲区
void ClearRxBuffer(void) {
    memset(USART_RX_BUFFER, 0, RX_BUFFER_SIZE);
    USART_RX_STA = 0;
}

// 等待模块响应（返回1=收到OK，0=收到ERROR，2=超时）
uint8_t WaitResponse(uint32_t timeout_ms) {
    uint32_t start = 0;
    start = SysTick->VAL; // 替代HAL_GetTick，适配无HAL库场景
    while(1) {
        // 检查是否收到OK
        if(strstr(USART_RX_BUFFER, "OK") != NULL) {
            return 1;
        }
        // 检查是否收到ERROR
        if(strstr(USART_RX_BUFFER, "ERROR") != NULL) {
            return 0;
        }
        // 超时判断（SysTick时钟72MHz，VAL递减）
        if((start - SysTick->VAL) > (72000 * timeout_ms)) {
            return 2;
        }
    }
}

// 增强版AT指令发送：发送+等待响应+打印结果
void SendATCommand_Check(char* cmd) {
    ClearRxBuffer(); // 发送前清空缓冲区
    SendString(cmd);
    SendString("\r\n");
    Delay_ms(20); // 确保指令发送完成
    
    // 等待响应并打印结果
    uint8_t res = WaitResponse(2000); // 最长等待2秒
    SendString("CMD: ");
    SendString(cmd);
    SendString(" | Result: ");
    if(res == 1) {
        SendString("OK\r\n");
        LED1_ON(); // LED亮表示指令成功（可选）
        Delay_ms(100);
        LED1_OFF();
    } else if(res == 0) {
        SendString("ERROR\r\n");
    } else {
        SendString("TIMEOUT\r\n");
    }
    Delay_ms(1000); // 指令间间隔1秒，避免模块处理不过来
}

void Serial_Init(void){
    LED_Init ();
    RCC_APB2PeriphClockCmd (RCC_APB2Periph_USART1 ,ENABLE);
    RCC_APB2PeriphClockCmd (RCC_APB2Periph_GPIOA  ,ENABLE);
    
    GPIO_InitTypeDef GPIOInit;
    GPIOInit.GPIO_Mode = GPIO_Mode_AF_PP ; 
    GPIOInit.GPIO_Pin = GPIO_Pin_9;
    GPIOInit.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOA,&GPIOInit);
    
    GPIOInit.GPIO_Mode = GPIO_Mode_IPU ; 
    GPIOInit.GPIO_Pin = GPIO_Pin_10;
    GPIOInit.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOA,&GPIOInit);
    
    USART_InitTypeDef USARTInit;
    USARTInit.USART_BaudRate = 115200;
    USARTInit.USART_HardwareFlowControl = USART_HardwareFlowControl_None ;
    USARTInit.USART_Mode =USART_Mode_Tx|USART_Mode_Rx  ;
    USARTInit.USART_Parity = USART_Parity_No ;
    USARTInit.USART_StopBits = USART_StopBits_1;
    USARTInit.USART_WordLength =USART_WordLength_8b ;
    USART_Init(USART1,&USARTInit);
    
    USART_ITConfig (USART1,USART_IT_RXNE ,ENABLE );
    
    NVIC_PriorityGroupConfig (NVIC_PriorityGroup_2);
    NVIC_InitTypeDef NVICInit;
    NVICInit.NVIC_IRQChannel = USART1_IRQn ;
    NVICInit.NVIC_IRQChannelCmd = ENABLE ;
    NVICInit.NVIC_IRQChannelPreemptionPriority = 1;
    NVICInit.NVIC_IRQChannelSubPriority = 1;
    NVIC_Init(&NVICInit);
    
    USART_Cmd (USART1,ENABLE );
}

void SendByte(uint8_t data){
    USART_SendData (USART1,data);
    while(USART_GetFlagStatus (USART1,USART_FLAG_TXE )==RESET );
}

void SendArr(uint8_t *arr,uint16_t len){
    for(uint16_t i = 0;i<len;i++){
        SendByte(arr[i]);
    }
}

void SendString(char *str){
    while(*str){
        SendByte(*str++);
    }
}

void SendNum(uint32_t num){
    char arr[11] = {0}; // 初始化数组，避免乱码
    uint8_t i = 9;
    if(num == 0) { // 处理0的情况
        SendByte('0');
        return;
    }
    while(num != 0){
        arr[i--] = num%10 +'0';
        num /= 10;
    }
    SendString(&arr[i+1]);
}

int fputc(int ch,FILE *f){
    SendByte(ch);
    return ch;
}

void USART1_IRQHandler(void) {
    if (USART_GetITStatus(USART1, USART_IT_RXNE) == SET) {
        char data = USART_ReceiveData(USART1);
        // 缓冲区留1位存结束符，避免越界
        if (USART_RX_STA < RX_BUFFER_SIZE - 1) { 
            USART_RX_BUFFER[USART_RX_STA++] = data;
            USART_RX_BUFFER[USART_RX_STA] = '\0'; // 确保字符串结束
        }
        USART_ClearITPendingBit(USART1, USART_IT_RXNE);
    }
}

// 替换Serial.c中的SendATCommand函数
void SendATCommand(char* cmd) {
    // 1. 清空接收缓冲区（避免旧数据干扰）
    memset(USART_RX_BUFFER, 0, RX_BUFFER_SIZE);
    USART_RX_STA = 0;
    
    // 2. 发送指令主体
    SendString(cmd);       
    // 3. 严格按AT指令规范发送CR+LF（\r\n），且增加微小延时确保发送完成
    SendByte('\r');
    Delay_us(100); // 微秒级延时，避免字节连发丢失
    SendByte('\n');
    
    // 4. 等待模块响应（原10ms太短，改为20ms，确保指令被解析）
    Delay_ms(20); 
}

void dealTask(){
    if(strcmp (USART_RX_BUFFER,"LED_ON")==0){ // 改用全局接收缓冲区
        LED1_ON();
        SendString("开灯成功\r\n");
        ClearRxBuffer(); // 清空缓冲区，避免重复触发
    }else if(strcmp (USART_RX_BUFFER,"LED_OFF")==0){
        LED1_OFF();
        SendString ("关灯成功\r\n");
        ClearRxBuffer();
    }
}