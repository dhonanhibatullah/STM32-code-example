#ifndef __SHARED_TRANSPORT_H__
#define __SHARED_TRANSPORT_H__

#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include "cmsis_os.h"

#ifdef __cplusplus
extern "C"
{
#endif

    typedef enum __TransportType
    {
        TRPTYPE_NONE,
        TRPTYPE_SENSOR_DATA
    } TransportType;

    typedef struct __Transport_ModelWrapper
    {
        TransportType Type;
        void *DataPtr;
    } Transport_ModelWrapper;

    typedef struct __Transport_Model_SensorData
    {
        uint32_t timestamp;
        float data;
    } Transport_Model_SensorData;

    typedef struct __SharedTransport
    {
        osMessageQueueId_t CanKernelTrpQ;
        osMessageQueueId_t SensorKernelTrpQ;
    } SharedTransport;

    SharedTransport *Transport_CreateSharedTransport(osMessageQueueId_t canKernelTrpQ, osMessageQueueId_t sensorKernelTrpQ);
    void Transport_CAN_SendSensorData(SharedTransport *trp, uint32_t timestamp, float data);

#ifdef __cplusplus
}
#endif

#endif