#ifndef SERIAL_H
#define SERIAL_H

// 声明接收缓冲区和状态变量（与Serial.c中定义一致）
#define RX_BUFFER_SIZE 200
extern char USART_RX_BUFFER[RX_BUFFER_SIZE];  // 外部变量声明
extern uint8_t USART_RX_STA;                  // 外部变量声明

void Serial_Init(void);
void SendByte(uint8_t data);
void SendArr(uint8_t *arr,uint16_t len);
void SendString(char *str);
void SendNum(uint32_t num);
void SendATCommand(char* cmd);
// 新增声明
void SendATCommand_Check(char* cmd);
void ClearRxBuffer(void);
uint8_t WaitResponse(uint32_t timeout_ms);

#endif