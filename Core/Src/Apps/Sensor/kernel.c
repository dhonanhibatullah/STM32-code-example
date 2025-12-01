#include "Apps/Sensor/kernel.h"

Sensor_KernelHandler *Sensor_CreateKernelHandler(SharedRegistry *reg, SharedTransport *trp, UART_HandleTypeDef *huart, uint8_t sensorType)
{
    Sensor_KernelHandler *kh = (Sensor_KernelHandler *)malloc(sizeof(Sensor_KernelHandler));
    kh->Reg = reg;
    kh->Trp = trp;
    kh->Uart = huart;
    kh->SensorType = sensorType;

    kh->InclinoVal.x = 0.0;
    kh->InclinoVal.y = 0.0;
    kh->InclinoVal.temperature = 28.0;

    kh->CompassVal.pitch = 0.0;
    kh->CompassVal.roll = 0.0;
    kh->CompassVal.yaw = 0.0;
    return kh;
}

void Sensor_KernelSetup(Sensor_KernelHandler *kh)
{
    switch (kh->SensorType)
    {
    case 0x00: // Inclinometer
    {
        osDelay(2000);
        break;
    }

    case 0x01: // Compass
    {
        osDelay(500);
        while (!Sensor_ECB100SetQAMode(kh->Uart))
            osDelay(500);
        break;
    }
    }

    for (uint8_t i = 0; i < 3; ++i)
    {
        HAL_GPIO_WritePin(PWRIND_PIN_GPIO_Port, PWRIND_PIN_Pin, GPIO_PIN_SET);
        HAL_GPIO_WritePin(DATAIND_PIN_GPIO_Port, DATAIND_PIN_Pin, GPIO_PIN_SET);
        HAL_GPIO_WritePin(BUZZER_PIN_GPIO_Port, BUZZER_PIN_Pin, GPIO_PIN_SET);
        HAL_Delay(200);
        HAL_GPIO_WritePin(PWRIND_PIN_GPIO_Port, PWRIND_PIN_Pin, GPIO_PIN_RESET);
        HAL_GPIO_WritePin(DATAIND_PIN_GPIO_Port, DATAIND_PIN_Pin, GPIO_PIN_RESET);
        HAL_GPIO_WritePin(BUZZER_PIN_GPIO_Port, BUZZER_PIN_Pin, GPIO_PIN_RESET);
        HAL_Delay(200);
    }
    HAL_GPIO_WritePin(PWRIND_PIN_GPIO_Port, PWRIND_PIN_Pin, GPIO_PIN_SET);

    Registry_Sensor_SetKernelStatus(kh->Reg, SENSOR_KERSTS_RUNNING);
    Registry_Sensor_SetStartTime(kh->Reg, HAL_GetTick());
}

void Sensor_KernelLoop(Sensor_KernelHandler *kh)
{
    const float cfGain = 0.0;
    const float movementThreshold = 1.0;
    const uint8_t swingDebounceCnt = 7;
    const uint32_t swingDebounceResetTime = 600;

    static uint32_t swingDebouceResetTs = 0;
    static uint8_t errCnt = 0;
    static uint8_t isSwing = 0;
    static uint8_t swingCnt = 0;
    static uint8_t unswingCnt = 0;

    switch (kh->SensorType)
    {
    case 0x00: // Inclinometer
    {
        if (Sensor_INC500GetValue(kh->Uart, &kh->InclinoVal))
        {
            Registry_Sensor_SetInclinometerValue(
                kh->Reg,
                kh->InclinoVal.x,
                kh->InclinoVal.y,
                kh->InclinoVal.temperature);
            Registry_Sensor_SetInclinometerStatus(kh->Reg, 0x01);
            Registry_Sensor_SetLastUpdateTime(kh->Reg, HAL_GetTick());
            errCnt = 0;
        }
        else
        {
            Registry_Sensor_SetInclinometerStatus(kh->Reg, 0x00);
            errCnt += 1;
        }
        break;
    }

    case 0x01: // Compass
    {
        ECB100Value compVal;
        if (Sensor_ECB100GetValue(kh->Uart, &compVal))
        {
            kh->CompassVal.pitch = cfGain * kh->CompassVal.pitch + (1.0 - cfGain) * compVal.pitch;
            kh->CompassVal.roll = cfGain * kh->CompassVal.roll + (1.0 - cfGain) * compVal.roll;
            kh->CompassVal.yaw = cfGain * kh->CompassVal.yaw + (1.0 - cfGain) * compVal.yaw;

            uint8_t tmpSwing = (fabs(compVal.roll - kh->CompassVal.roll) > movementThreshold) ? 0x01 : 0x00;
            uint32_t currentTick = HAL_GetTick();

            if (currentTick - swingDebouceResetTs > swingDebounceResetTime)
            {
                swingCnt = 0;
                unswingCnt = 0;
                swingDebouceResetTs = currentTick;
            }

            if (tmpSwing && (!isSwing))
            {
                swingCnt += 1;
            }
            else if ((!tmpSwing) && isSwing)
            {
                unswingCnt += 1;
            }
            if (swingCnt > swingDebounceCnt)
            {
                swingCnt = 0;
                unswingCnt = 0;
                isSwing = 0x01;
            }
            if (unswingCnt > swingDebounceCnt)
            {
                swingCnt = 0;
                unswingCnt = 0;
                isSwing = 0x00;
            }

            Registry_Sensor_SetCompassValue(
                kh->Reg,
                kh->CompassVal.pitch,
                kh->CompassVal.roll,
                kh->CompassVal.yaw,
                isSwing);
            Registry_Sensor_SetCompassStatus(kh->Reg, 0x01);
            Registry_Sensor_SetLastUpdateTime(kh->Reg, HAL_GetTick());
            errCnt = 0;
        }
        else
        {
            Registry_Sensor_SetCompassStatus(kh->Reg, 0x00);
            errCnt += 1;
        }
        break;
    }
    }

    if (errCnt >= 10)
        HAL_NVIC_SystemReset();
}