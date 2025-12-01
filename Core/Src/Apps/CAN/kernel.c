#include "Apps/CAN/kernel.h"

CAN_KernelHandler *CAN_CreateKernelHandler(SharedRegistry *reg, SharedTransport *trp, CAN_HandleTypeDef *hcan, UART_HandleTypeDef *huart, uint8_t deviceId)
{
    CAN_KernelHandler *kh = (CAN_KernelHandler *)malloc(sizeof(CAN_KernelHandler));
    kh->Reg = reg;
    kh->Trp = trp;
    kh->Can = hcan;
    kh->Uart = huart;
    kh->DeviceID = deviceId;
    return kh;
}

void CAN_KernelSetup(CAN_KernelHandler *kh)
{
    memset(kh->UartRxBuffer, 0x00, 15);
    memset(kh->UartTxBuffer, 0x00, 15);
    kh->UartTxBuffer[0] = 0xAB;
    kh->UartTxBuffer[14] = 0xBA;
    kh->UartTxBusy = 0x00;
    HAL_UART_Receive_DMA(kh->Uart, kh->UartRxBuffer, 1);

    kh->Event = CAN_KEREV_IDLE;
    Registry_CAN_SetKernelStatus(kh->Reg, CAN_KERSTS_RUNNING);
}

void CAN_KernelLoop(CAN_KernelHandler *kh)
{
    static uint32_t lastTxTick;

    switch (kh->Event)
    {
    case CAN_KEREV_IDLE:
        if (HAL_GetTick() - lastTxTick > 200)
        {
            HAL_GPIO_WritePin(DATAIND_PIN_GPIO_Port, DATAIND_PIN_Pin, GPIO_PIN_RESET);
        }
        break;

    case CAN_KEREV_TX_TIMESTAMP:
    {
        if (Registry_Sensor_GetKernelStatus(kh->Reg) != SENSOR_KERSTS_RUNNING)
        {
            kh->Event = CAN_KEREV_IDLE;
            return;
        }

        uint32_t startTime = Registry_Sensor_GetStartTime(kh->Reg);
        uint32_t lastUpdateTime = Registry_Sensor_GetLastUpdateTime(kh->Reg);
        memcpy(kh->CanTxBuffer, &startTime, 4);
        memcpy(kh->CanTxBuffer + 4, &lastUpdateTime, 4);

        kh->CanTxHeader.IDE = CAN_ID_STD;
        kh->CanTxHeader.RTR = CAN_RTR_DATA;
        kh->CanTxHeader.DLC = 8;
        kh->CanTxHeader.ExtId = 0x00000000;
        kh->CanTxHeader.StdId = (kh->DeviceID << 8) | 0x01;

        HAL_CAN_AddTxMessage(kh->Can, &kh->CanTxHeader, kh->CanTxBuffer, &kh->CanTxMailbox);
        lastTxTick = HAL_GetTick();
        kh->Event = CAN_KEREV_IDLE;
        break;
    }

    case CAN_KEREV_TX_INCLINOMETER:
    {
        if (Registry_Sensor_GetKernelStatus(kh->Reg) != SENSOR_KERSTS_RUNNING)
        {
            kh->Event = CAN_KEREV_IDLE;
            return;
        }

        uint8_t inclinoSts = Registry_Sensor_GetInclinometerStatus(kh->Reg);
        float x, y, temp;

        Registry_Sensor_GetInclinometerValue(kh->Reg, &x, &y, &temp);

        memcpy(kh->CanTxBuffer, &inclinoSts, 1);
        memcpy(kh->CanTxBuffer + 4, &y, 4);

        kh->CanTxHeader.IDE = CAN_ID_STD;
        kh->CanTxHeader.RTR = CAN_RTR_DATA;
        kh->CanTxHeader.DLC = 8;
        kh->CanTxHeader.ExtId = 0x00000000;
        kh->CanTxHeader.StdId = (kh->DeviceID << 8) | 0x03;

        HAL_CAN_AddTxMessage(kh->Can, &kh->CanTxHeader, kh->CanTxBuffer, &kh->CanTxMailbox);
        lastTxTick = HAL_GetTick();
        kh->Event = CAN_KEREV_IDLE;
        break;
    }

    case CAN_KEREV_TX_COMPASS:
    {
        if (Registry_Sensor_GetKernelStatus(kh->Reg) != SENSOR_KERSTS_RUNNING)
        {
            kh->Event = CAN_KEREV_IDLE;
            return;
        }

        uint8_t compassSts = Registry_Sensor_GetCompassStatus(kh->Reg);
        uint8_t isSwing;
        float p, r, y;

        Registry_Sensor_GetCompassValue(kh->Reg, &p, &r, &y, &isSwing);

        memcpy(kh->CanTxBuffer, &compassSts, 1);
        memcpy(kh->CanTxBuffer + 1, &isSwing, 1);
        memcpy(kh->CanTxBuffer + 4, &y, 4);

        kh->CanTxHeader.IDE = CAN_ID_STD;
        kh->CanTxHeader.RTR = CAN_RTR_DATA;
        kh->CanTxHeader.DLC = 8;
        kh->CanTxHeader.ExtId = 0x00000000;
        kh->CanTxHeader.StdId = (kh->DeviceID << 8) | 0x05;

        HAL_CAN_AddTxMessage(kh->Can, &kh->CanTxHeader, kh->CanTxBuffer, &kh->CanTxMailbox);
        lastTxTick = HAL_GetTick();
        kh->Event = CAN_KEREV_IDLE;
        break;
    }

    case CAN_KEREV_TX_CMD:
    {
        if ((kh->UartRxBuffer[1] >> 5) & 0x01)
        {
            kh->CanTxHeader.IDE = CAN_ID_EXT;
            kh->CanTxHeader.StdId = 0x00000000;
            kh->CanTxHeader.ExtId = (kh->UartRxBuffer[2] |
                                     (kh->UartRxBuffer[3] << 8) |
                                     (kh->UartRxBuffer[4] << 16) |
                                     (kh->UartRxBuffer[5] << 24));
        }
        else
        {
            kh->CanTxHeader.IDE = CAN_ID_STD;
            kh->CanTxHeader.ExtId = 0x00000000;
            kh->CanTxHeader.StdId = (kh->UartRxBuffer[2] |
                                     (kh->UartRxBuffer[3] << 8) |
                                     (kh->UartRxBuffer[4] << 16) |
                                     (kh->UartRxBuffer[5] << 24));
        }

        if ((kh->UartRxBuffer[1] >> 4) & 0x01)
            kh->CanTxHeader.RTR = CAN_RTR_REMOTE;
        else
            kh->CanTxHeader.RTR = CAN_RTR_DATA;

        kh->CanTxHeader.DLC = kh->UartRxBuffer[1] & 0x0F;
        memcpy(kh->CanTxBuffer, kh->UartRxBuffer + 6, 8);

        HAL_CAN_AddTxMessage(kh->Can, &kh->CanTxHeader, kh->CanTxBuffer, &kh->CanTxMailbox);

        kh->Event = CAN_KEREV_IDLE;
        break;
    }

    case CAN_KEREV_TX_DATA:
    {
        if (kh->UartTxBusy)
            break;

        if (kh->CanRxHeader.IDE == CAN_ID_EXT)
        {
            kh->UartTxBuffer[1] = 0xC0 | (0x01 << 5);
            kh->UartTxBuffer[2] = (kh->CanRxHeader.ExtId & 0xFF);
            kh->UartTxBuffer[3] = (kh->CanRxHeader.ExtId >> 8) & 0xFF;
            kh->UartTxBuffer[4] = (kh->CanRxHeader.ExtId >> 16) & 0xFF;
            kh->UartTxBuffer[5] = (kh->CanRxHeader.ExtId >> 24) & 0xFF;
        }
        else
        {
            kh->UartTxBuffer[1] = 0xC0;
            kh->UartTxBuffer[2] = (kh->CanRxHeader.StdId & 0xFF);
            kh->UartTxBuffer[3] = (kh->CanRxHeader.StdId >> 8) & 0xFF;
            kh->UartTxBuffer[4] = 0x00;
            kh->UartTxBuffer[5] = 0x00;
        }

        if (kh->CanRxHeader.RTR == CAN_RTR_REMOTE)
            kh->UartTxBuffer[1] |= (0x01 << 4);

        kh->UartTxBuffer[1] |= (kh->CanRxHeader.DLC & 0x0F);
        memset(kh->UartTxBuffer + 6, 0x00, 8);
        memcpy(kh->UartTxBuffer + 6, kh->CanRxBuffer, kh->CanRxHeader.DLC);

        kh->UartTxBusy = 0x01;
        HAL_UART_Transmit_DMA(kh->Uart, kh->UartTxBuffer, 15);

        kh->Event = CAN_KEREV_IDLE;
        break;
    }
    }
}

void CAN_CanRxCallback(CAN_KernelHandler *kh)
{
    if (HAL_CAN_GetRxMessage(kh->Can, CAN_RX_FIFO0, &kh->CanRxHeader, kh->CanRxBuffer) == HAL_OK)
    {
        if (kh->DeviceID != 0x00)
        {
            HAL_GPIO_WritePin(DATAIND_PIN_GPIO_Port, DATAIND_PIN_Pin, GPIO_PIN_SET);

            if (kh->CanRxHeader.IDE != CAN_ID_STD || kh->CanRxHeader.RTR != CAN_RTR_REMOTE || kh->CanRxHeader.DLC != 0)
                return;

            if ((kh->CanRxHeader.StdId & 0xFF) == 0x00)
                kh->Event = CAN_KEREV_TX_TIMESTAMP;

            else if ((kh->CanRxHeader.StdId & 0xFF) == 0x02)
                kh->Event = CAN_KEREV_TX_INCLINOMETER;

            else if ((kh->CanRxHeader.StdId & 0xFF) == 0x04)
                kh->Event = CAN_KEREV_TX_COMPASS;
        }
        else
            kh->Event = CAN_KEREV_TX_DATA;
    }
}

void CAN_UartRxCallback(CAN_KernelHandler *kh)
{
    static uint8_t rxSt = 0x00;
    switch (rxSt)
    {
    case 0x00: // header
    {
        if (kh->UartRxBuffer[0] == 0xAB)
        {
            rxSt = 0x01;
            HAL_UART_Receive_DMA(kh->Uart, kh->UartRxBuffer + 1, 14);
            break;
        }

        HAL_UART_Receive_DMA(kh->Uart, kh->UartRxBuffer, 1);
        break;
    }

    case 0x01: // the rest
    {
        if (((kh->UartRxBuffer[1] & 0xC0) == 0xC0) && (kh->UartRxBuffer[14] == 0xBA))
            kh->Event = CAN_KEREV_TX_CMD;

        rxSt = 0x00;
        HAL_UART_Receive_DMA(kh->Uart, kh->UartRxBuffer, 1);
        break;
    }
    }
}

void CAN_UartTxCallback(CAN_KernelHandler *kh)
{
    kh->UartTxBusy = 0x00;
}
