#include "Apps/Shared/registry.h"

SharedRegistry *Registry_CreateSharedRegistry(osMutexId_t canMutexId, osThreadId_t canThreadId, osMutexId_t sensorMutexId, osThreadId_t sensorThreadId)
{
    SharedRegistry *reg = (SharedRegistry *)malloc(sizeof(SharedRegistry));

    reg->CanKernelReg.MutexId = canMutexId;
    reg->CanKernelReg.ThreadId = canThreadId;
    reg->CanKernelReg.KerSts = CAN_KERSTS_INIT;

    reg->SensorKernelReg.MutexId = sensorMutexId;
    reg->SensorKernelReg.ThreadId = sensorThreadId;
    reg->SensorKernelReg.KerSts = SENSOR_KERSTS_INIT;

    return reg;
}

void Registry_CAN_SuspendKernel(SharedRegistry *reg)
{
    if (osMutexAcquire(reg->CanKernelReg.MutexId, osWaitForever) == osOK)
    {
        if (reg->CanKernelReg.KerSts == CAN_KERSTS_RUNNING)
        {
            osThreadSuspend(reg->CanKernelReg.ThreadId);
            reg->CanKernelReg.KerSts = CAN_KERSTS_SUSPENDED;
        }
        osMutexRelease(reg->CanKernelReg.MutexId);
    }
}

void Registry_CAN_ResumeKernel(SharedRegistry *reg)
{
    if (osMutexAcquire(reg->CanKernelReg.MutexId, osWaitForever) == osOK)
    {
        if (reg->CanKernelReg.KerSts == CAN_KERSTS_SUSPENDED)
        {
            osThreadResume(reg->CanKernelReg.ThreadId);
            reg->CanKernelReg.KerSts = CAN_KERSTS_RUNNING;
        }
        osMutexRelease(reg->CanKernelReg.MutexId);
    }
}

void Registry_CAN_SetKernelStatus(SharedRegistry *reg, CAN_KernelStatus sts)
{
    if (osMutexAcquire(reg->CanKernelReg.MutexId, osWaitForever) == osOK)
    {
        reg->CanKernelReg.KerSts = sts;
        osMutexRelease(reg->CanKernelReg.MutexId);
    }
}

CAN_KernelStatus Registry_CAN_GetKernelStatus(SharedRegistry *reg)
{
    if (osMutexAcquire(reg->CanKernelReg.MutexId, osWaitForever) == osOK)
    {
        CAN_KernelStatus sts = reg->CanKernelReg.KerSts;
        osMutexRelease(reg->CanKernelReg.MutexId);
        return sts;
    }
    return CAN_KERSTS_ERROR;
}

void Registry_Sensor_SuspendKernel(SharedRegistry *reg)
{
    if (osMutexAcquire(reg->SensorKernelReg.MutexId, osWaitForever) == osOK)
    {
        if (reg->SensorKernelReg.KerSts == SENSOR_KERSTS_RUNNING)
        {
            osThreadSuspend(reg->SensorKernelReg.ThreadId);
            reg->SensorKernelReg.KerSts = SENSOR_KERSTS_SUSPENDED;
        }
        osMutexRelease(reg->SensorKernelReg.MutexId);
    }
}

void Registry_Sensor_ResumeKernel(SharedRegistry *reg)
{
    if (osMutexAcquire(reg->SensorKernelReg.MutexId, osWaitForever) == osOK)
    {
        if (reg->SensorKernelReg.KerSts == SENSOR_KERSTS_SUSPENDED)
        {
            osThreadSuspend(reg->SensorKernelReg.ThreadId);
            reg->SensorKernelReg.KerSts = SENSOR_KERSTS_RUNNING;
        }
        osMutexRelease(reg->SensorKernelReg.MutexId);
    }
}

void Registry_Sensor_SetKernelStatus(SharedRegistry *reg, Sensor_KernelStatus sts)
{
    if (osMutexAcquire(reg->SensorKernelReg.MutexId, osWaitForever) == osOK)
    {
        reg->SensorKernelReg.KerSts = sts;
        osMutexRelease(reg->SensorKernelReg.MutexId);
    }
}

Sensor_KernelStatus Registry_Sensor_GetKernelStatus(SharedRegistry *reg)
{
    if (osMutexAcquire(reg->SensorKernelReg.MutexId, osWaitForever) == osOK)
    {
        Sensor_KernelStatus sts = reg->SensorKernelReg.KerSts;
        osMutexRelease(reg->SensorKernelReg.MutexId);
        return sts;
    }
    return SENSOR_KERSTS_ERROR;
}

void Registry_Sensor_SetStartTime(SharedRegistry *reg, uint32_t time)
{
    if (osMutexAcquire(reg->SensorKernelReg.MutexId, osWaitForever) == osOK)
    {
        reg->SensorKernelReg.StartTime = time;
        osMutexRelease(reg->SensorKernelReg.MutexId);
    }
}

uint32_t Registry_Sensor_GetStartTime(SharedRegistry *reg)
{
    if (osMutexAcquire(reg->SensorKernelReg.MutexId, osWaitForever) == osOK)
    {
        uint32_t time = reg->SensorKernelReg.StartTime;
        osMutexRelease(reg->SensorKernelReg.MutexId);
        return time;
    }
    return 0;
}

void Registry_Sensor_SetLastUpdateTime(SharedRegistry *reg, uint32_t time)
{
    if (osMutexAcquire(reg->SensorKernelReg.MutexId, osWaitForever) == osOK)
    {
        reg->SensorKernelReg.LastUpdateTime = time;
        osMutexRelease(reg->SensorKernelReg.MutexId);
    }
}

uint32_t Registry_Sensor_GetLastUpdateTime(SharedRegistry *reg)
{
    if (osMutexAcquire(reg->SensorKernelReg.MutexId, osWaitForever) == osOK)
    {
        uint32_t time = reg->SensorKernelReg.LastUpdateTime;
        osMutexRelease(reg->SensorKernelReg.MutexId);
        return time;
    }
    return 0;
}

void Registry_Sensor_SetInclinometerValue(SharedRegistry *reg, float x, float y, float temp)
{
    if (osMutexAcquire(reg->SensorKernelReg.MutexId, osWaitForever) == osOK)
    {
        reg->SensorKernelReg.InclinoX = x;
        reg->SensorKernelReg.InclinoY = y;
        reg->SensorKernelReg.InclinoTemp = temp;
        osMutexRelease(reg->SensorKernelReg.MutexId);
    }
}

void Registry_Sensor_GetInclinometerValue(SharedRegistry *reg, float *x, float *y, float *temp)
{
    if (osMutexAcquire(reg->SensorKernelReg.MutexId, osWaitForever) == osOK)
    {
        *x = reg->SensorKernelReg.InclinoX;
        *y = reg->SensorKernelReg.InclinoY;
        *temp = reg->SensorKernelReg.InclinoTemp;
        osMutexRelease(reg->SensorKernelReg.MutexId);
    }
}

void Registry_Sensor_SetInclinometerStatus(SharedRegistry *reg, uint8_t sts)
{
    if (osMutexAcquire(reg->SensorKernelReg.MutexId, osWaitForever) == osOK)
    {
        reg->SensorKernelReg.InclinoSts = sts;
        osMutexRelease(reg->SensorKernelReg.MutexId);
    }
}

uint8_t Registry_Sensor_GetInclinometerStatus(SharedRegistry *reg)
{
    if (osMutexAcquire(reg->SensorKernelReg.MutexId, osWaitForever) == osOK)
    {
        uint8_t sts = reg->SensorKernelReg.InclinoSts;
        osMutexRelease(reg->SensorKernelReg.MutexId);
        return sts;
    }
    return 0xFF;
}

void Registry_Sensor_SetCompassValue(SharedRegistry *reg, float p, float r, float y, uint8_t isSwing)
{
    if (osMutexAcquire(reg->SensorKernelReg.MutexId, osWaitForever) == osOK)
    {
        reg->SensorKernelReg.CompassPitch = p;
        reg->SensorKernelReg.CompassRoll = r;
        reg->SensorKernelReg.CompassYaw = y;
        reg->SensorKernelReg.CompassSwing = isSwing;
        osMutexRelease(reg->SensorKernelReg.MutexId);
    }
}

void Registry_Sensor_GetCompassValue(SharedRegistry *reg, float *p, float *r, float *y, uint8_t *isSwing)
{
    if (osMutexAcquire(reg->SensorKernelReg.MutexId, osWaitForever) == osOK)
    {
        *p = reg->SensorKernelReg.CompassPitch;
        *r = reg->SensorKernelReg.CompassRoll;
        *y = reg->SensorKernelReg.CompassYaw;
        *isSwing = reg->SensorKernelReg.CompassSwing;
        osMutexRelease(reg->SensorKernelReg.MutexId);
    }
}

void Registry_Sensor_SetCompassStatus(SharedRegistry *reg, uint8_t sts)
{
    if (osMutexAcquire(reg->SensorKernelReg.MutexId, osWaitForever) == osOK)
    {
        reg->SensorKernelReg.CompassSts = sts;
        osMutexRelease(reg->SensorKernelReg.MutexId);
    }
}

uint8_t Registry_Sensor_GetCompassStatus(SharedRegistry *reg)
{
    if (osMutexAcquire(reg->SensorKernelReg.MutexId, osWaitForever) == osOK)
    {
        uint8_t sts = reg->SensorKernelReg.CompassSts;
        osMutexRelease(reg->SensorKernelReg.MutexId);
        return sts;
    }
    return 0xFF;
}
