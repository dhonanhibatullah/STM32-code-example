#ifndef __CAN_KERNEL_H__
#define __CAN_KERNEL_H__

#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include "cmsis_os.h"
#include "main.h"
#include "Apps/Shared/shared.h"

#ifdef __cplusplus
extern "C"
{
#endif
    typedef enum __CAN_KernelEvent
    {
        CAN_KEREV_IDLE,
        CAN_KEREV_TX_TIMESTAMP,
        CAN_KEREV_TX_INCLINOMETER,
        CAN_KEREV_TX_COMPASS,
        CAN_KEREV_TX_CMD,
        CAN_KEREV_TX_DATA
    } CAN_KernelEvent;

    typedef struct __CAN_KernelHandler
    {
        SharedRegistry *Reg;
        SharedTransport *Trp;

        CAN_HandleTypeDef *Can;
        CAN_RxHeaderTypeDef CanRxHeader;
        CAN_TxHeaderTypeDef CanTxHeader;
        uint8_t CanRxBuffer[8];
        uint8_t CanTxBuffer[8];
        uint32_t CanTxMailbox;

        UART_HandleTypeDef *Uart;
        uint8_t UartRxBuffer[15];
        uint8_t UartTxBuffer[15];
        uint8_t UartTxBusy;

        uint8_t DeviceID;
        CAN_KernelEvent Event;
    } CAN_KernelHandler;

    CAN_KernelHandler *CAN_CreateKernelHandler(SharedRegistry *reg, SharedTransport *trp, CAN_HandleTypeDef *hcan, UART_HandleTypeDef *huart, uint8_t deviceId);
    void CAN_KernelSetup(CAN_KernelHandler *kh);
    void CAN_KernelLoop(CAN_KernelHandler *kh);
    void CAN_CanRxCallback(CAN_KernelHandler *kh);
    void CAN_UartRxCallback(CAN_KernelHandler *kh);
    void CAN_UartTxCallback(CAN_KernelHandler *kh);

#ifdef __cplusplus
}
#endif

#endif