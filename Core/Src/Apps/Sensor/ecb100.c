#include "Apps/Sensor/ecb100.h"

uint8_t Sensor_ECB100ValidateChecksum(uint8_t *frame, size_t size)
{
    if (!frame || (size < 2))
        return 0;

    uint8_t frameCs = frame[size - 1];
    uint8_t calcCs = 0;

    for (size_t i = 1; i < size - 1; ++i)
        calcCs += frame[i];

    if (frameCs != calcCs)
        return 0;

    return 1;
}

float Sensor_ECB100UnitToFloat(uint8_t *val)
{
    if (!val)
        return 0.0;

    uint8_t sgn = val[0] >> 4,
            x1 = val[0] & 0x0F,
            x2 = val[1] >> 4,
            x3 = val[1] & 0x0F,
            y1 = val[2] >> 4,
            y2 = val[2] & 0x0F;

    float res = ((float)x1) * 100.0 +
                ((float)x2) * 10.0 +
                ((float)x3) * 1.0 +
                ((float)y1) * 0.1 +
                ((float)y2) * 0.01;
    res *= ((sgn) ? -1.0 : 1.0);

    return res;
}

uint8_t Sensor_ECB100SetQAMode(UART_HandleTypeDef *huart)
{
    if (!huart)
        return 0;

    static uint8_t cmdFrame[] = {0x68, 0x05, 0x00, 0x0C, 0x00, 0x11};
    static uint8_t resFrame[6];

    HAL_StatusTypeDef res = HAL_UART_Transmit(huart, cmdFrame, sizeof(cmdFrame), 100);
    if (res != HAL_OK)
        return 0;

    res = HAL_UART_Receive(huart, resFrame, sizeof(resFrame), 500);
    if (res != HAL_OK)
        return 0;

    if (resFrame[4] != 0x00)
        return 0;

    return 1;
}

uint8_t Sensor_ECB100GetValue(UART_HandleTypeDef *huart, ECB100Value *buf)
{
    if ((!huart) || (!buf))
        return 0;

    static uint8_t cmdFrame[] = {0x68, 0x04, 0x00, 0x04, 0x08};
    static uint8_t resFrame[14];

    HAL_StatusTypeDef res = HAL_UART_Transmit(huart, cmdFrame, sizeof(cmdFrame), 100);
    if (res != HAL_OK)
        return 0;

    res = HAL_UART_Receive(huart, resFrame, sizeof(resFrame), 500);
    if (res != HAL_OK)
        return 0;

    if (!Sensor_ECB100ValidateChecksum(resFrame, sizeof(resFrame)))
        return 0;

    buf->pitch = Sensor_ECB100UnitToFloat(resFrame + 4);
    buf->roll = Sensor_ECB100UnitToFloat(resFrame + 7);
    buf->yaw = Sensor_ECB100UnitToFloat(resFrame + 10);
    return 1;
}
