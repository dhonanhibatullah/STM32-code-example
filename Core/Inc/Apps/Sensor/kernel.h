#ifndef __SENSOR_KERNEL_H__
#define __SENSOR_KERNEL_H__

#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <math.h>
#include "cmsis_os.h"
#include "main.h"
#include "Apps/Shared/shared.h"
#include "Apps/Sensor/inc500.h"
#include "Apps/Sensor/ecb100.h"

#ifdef __cplusplus
extern "C"
{
#endif

    typedef struct __Sensor_KernelHandler
    {
        SharedRegistry *Reg;
        SharedTransport *Trp;

        UART_HandleTypeDef *Uart;

        uint8_t SensorType;
        INC500Value InclinoVal;
        ECB100Value CompassVal;
    } Sensor_KernelHandler;

    Sensor_KernelHandler *Sensor_CreateKernelHandler(SharedRegistry *reg, SharedTransport *trp, UART_HandleTypeDef *huart, uint8_t sensorType);
    void Sensor_KernelSetup(Sensor_KernelHandler *kh);
    void Sensor_KernelLoop(Sensor_KernelHandler *kh);

#ifdef __cplusplus
}
#endif

#endif