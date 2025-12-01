#ifndef __SHARED_REGISTRY_H__
#define __SHARED_REGISTRY_H__

#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include "cmsis_os.h"

#ifdef __cplusplus
extern "C"
{
#endif

    typedef enum __CAN_KernelStatus
    {
        CAN_KERSTS_INIT,
        CAN_KERSTS_RUNNING,
        CAN_KERSTS_SUSPENDED,
        CAN_KERSTS_ERROR
    } CAN_KernelStatus;

    typedef enum __Sensor_KernelStatus
    {
        SENSOR_KERSTS_INIT,
        SENSOR_KERSTS_RUNNING,
        SENSOR_KERSTS_SUSPENDED,
        SENSOR_KERSTS_ERROR
    } Sensor_KernelStatus;

    typedef struct __CAN_KernelRegistry
    {
        osMutexId_t MutexId;
        osThreadId_t ThreadId;
        CAN_KernelStatus KerSts;
    } CAN_KernelRegistry;

    typedef struct __Sensor_KernelRegistry
    {
        osMutexId_t MutexId;
        osThreadId_t ThreadId;
        Sensor_KernelStatus KerSts;

        uint32_t StartTime;
        uint32_t LastUpdateTime;

        uint8_t InclinoSts;
        float InclinoX;
        float InclinoY;
        float InclinoTemp;

        uint8_t CompassSts;
        float CompassPitch;
        float CompassRoll;
        float CompassYaw;
        uint8_t CompassSwing;
    } Sensor_KernelRegistry;

    typedef struct __SharedRegistry
    {
        CAN_KernelRegistry CanKernelReg;
        Sensor_KernelRegistry SensorKernelReg;
    } SharedRegistry;

    SharedRegistry *Registry_CreateSharedRegistry(osMutexId_t canMutexId, osThreadId_t canThreadId, osMutexId_t sensorMutexId, osThreadId_t sensorThreadId);

    void Registry_CAN_SuspendKernel(SharedRegistry *reg);
    void Registry_CAN_ResumeKernel(SharedRegistry *reg);
    void Registry_CAN_SetKernelStatus(SharedRegistry *reg, CAN_KernelStatus sts);
    CAN_KernelStatus Registry_CAN_GetKernelStatus(SharedRegistry *reg);

    void Registry_Sensor_SuspendKernel(SharedRegistry *reg);
    void Registry_Sensor_ResumeKernel(SharedRegistry *reg);
    void Registry_Sensor_SetKernelStatus(SharedRegistry *reg, Sensor_KernelStatus sts);
    Sensor_KernelStatus Registry_Sensor_GetKernelStatus(SharedRegistry *reg);

    void Registry_Sensor_SetStartTime(SharedRegistry *reg, uint32_t time);
    uint32_t Registry_Sensor_GetStartTime(SharedRegistry *reg);
    void Registry_Sensor_SetLastUpdateTime(SharedRegistry *reg, uint32_t time);
    uint32_t Registry_Sensor_GetLastUpdateTime(SharedRegistry *reg);

    void Registry_Sensor_SetInclinometerValue(SharedRegistry *reg, float x, float y, float temp);
    void Registry_Sensor_GetInclinometerValue(SharedRegistry *reg, float *x, float *y, float *temp);
    void Registry_Sensor_SetInclinometerStatus(SharedRegistry *reg, uint8_t sts);
    uint8_t Registry_Sensor_GetInclinometerStatus(SharedRegistry *reg);

    void Registry_Sensor_SetCompassValue(SharedRegistry *reg, float p, float r, float y, uint8_t isSwing);
    void Registry_Sensor_GetCompassValue(SharedRegistry *reg, float *p, float *r, float *y, uint8_t *isSwing);
    void Registry_Sensor_SetCompassStatus(SharedRegistry *reg, uint8_t sts);
    uint8_t Registry_Sensor_GetCompassStatus(SharedRegistry *reg);

#ifdef __cplusplus
}
#endif

#endif