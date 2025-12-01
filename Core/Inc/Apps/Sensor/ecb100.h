#ifndef __SENSOR_ECB100_H__
#define __SENSOR_ECB100_H__

#include <string.h>
#include "main.h"

typedef struct __ECB100Value
{
    float pitch;
    float roll;
    float yaw;
} ECB100Value;

uint8_t Sensor_ECB100ValidateChecksum(uint8_t *frame, size_t size);
float Sensor_ECB100UnitToFloat(uint8_t *val);
uint8_t Sensor_ECB100SetQAMode(UART_HandleTypeDef *huart);
uint8_t Sensor_ECB100GetValue(UART_HandleTypeDef *huart, ECB100Value *buf);

#endif