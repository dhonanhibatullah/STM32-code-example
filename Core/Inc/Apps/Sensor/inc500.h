#ifndef __SENSOR_INC500_H__
#define __SENSOR_INC500_H__

#include <string.h>
#include "main.h"

typedef struct __INC500Value
{
    float x;
    float y;
    float temperature;
} INC500Value;

void RS485ModeTX();
void RS485ModeRX();
float Sensor_INC500FUnitToFloat(uint8_t *val);
uint8_t Sensor_INC500CValidateChecksum(uint8_t *frame, size_t size);
uint8_t Sensor_INC500GetValue(UART_HandleTypeDef *huart, INC500Value *buf);

#endif