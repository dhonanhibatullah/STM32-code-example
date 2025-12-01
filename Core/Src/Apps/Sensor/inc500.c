#include "Apps/Sensor/inc500.h"

void RS485ModeTX()
{
    HAL_GPIO_WritePin(SENSOR_FC_GPIO_Port, SENSOR_FC_Pin, GPIO_PIN_SET);
}

void RS485ModeRX()
{
    HAL_GPIO_WritePin(SENSOR_FC_GPIO_Port, SENSOR_FC_Pin, GPIO_PIN_RESET);
}

float Sensor_INC500FUnitToFloat(uint8_t *val)
{
    float res;
    uint8_t *resptr = (uint8_t *)&res;

    resptr[0] = val[3];
    resptr[1] = val[2];
    resptr[2] = val[1];
    resptr[3] = val[0];

    return res;
}

uint8_t Sensor_INC500CValidateChecksum(uint8_t *frame, size_t size)
{
    if (!frame || (size < 2))
        return 0;

    uint16_t frameCs = (frame[size - 2] << 8) | frame[size - 1];
    uint16_t calcCs = 0;

    for (size_t i = 0; i < size - 2; ++i)
        calcCs += (uint16_t)frame[i];

    if (frameCs != calcCs)
        return 0;

    return 1;
}

uint8_t Sensor_INC500GetValue(UART_HandleTypeDef *huart, INC500Value *buf)
{
    if ((!huart) || (!buf))
        return 0;

    static uint8_t cmdFrame[] = {0x4E, 0x4A, 0x00, 0x00, 0x02, 0x41, 0x00, 0x00, 0xDB};
    static uint8_t resFrame[20];

    RS485ModeTX();
    HAL_StatusTypeDef res = HAL_UART_Transmit(huart, cmdFrame, sizeof(cmdFrame), 100);
    if (res != HAL_OK)
        return 0;

    RS485ModeRX();
    res = HAL_UART_Receive(huart, resFrame, sizeof(resFrame), 100);
    if (res != HAL_OK)
        return 0;

    if (!Sensor_INC500CValidateChecksum(resFrame, sizeof(resFrame)))
        return 0;

    buf->x = Sensor_INC500FUnitToFloat(resFrame + 6);
    buf->y = Sensor_INC500FUnitToFloat(resFrame + 10);
    buf->temperature = Sensor_INC500FUnitToFloat(resFrame + 14);
    return 1;
}