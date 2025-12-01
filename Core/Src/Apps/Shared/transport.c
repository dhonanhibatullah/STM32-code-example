#include "Apps/Shared/transport.h"

SharedTransport *Transport_CreateSharedTransport(osMessageQueueId_t canKernelTrpQ, osMessageQueueId_t sensorKernelTrpQ)
{
    SharedTransport *trp = (SharedTransport *)malloc(sizeof(SharedTransport));
    trp->CanKernelTrpQ = canKernelTrpQ;
    trp->SensorKernelTrpQ = sensorKernelTrpQ;
    return trp;
}

void Transport_CAN_SendSensorData(SharedTransport *trp, uint32_t timestamp, float data)
{
    Transport_Model_SensorData *msg = (Transport_Model_SensorData *)malloc(sizeof(Transport_Model_SensorData));
    msg->timestamp = timestamp;
    msg->data = data;

    Transport_ModelWrapper q;
    q.Type = TRPTYPE_SENSOR_DATA;
    q.DataPtr = msg;

    osMessageQueuePut(trp->CanKernelTrpQ, &q, 0, 0);
}