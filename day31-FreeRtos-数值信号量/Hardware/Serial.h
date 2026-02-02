#ifndef SERIAL_H
#define SERIAL_H
void Serial_Init(void);
void SendByte(uint8_t data);
void SendArr(uint8_t *arr,uint16_t len);
void SendString(char *str);
void SendNum(uint32_t num);

#endif
