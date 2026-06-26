/*
 * File:   can_application.c
 * Author: A72705
 *
 * Created on March 24, 2026, 3:39 PM
 */

#include <xc.h>
#include <stdbool.h>
#include "can/can1.h"
#include "can_application.h"

#define CAN_TX_DATA_SIZE 3U     //1U
int received;

struct CAN_MSG_OBJ canTxMsg; 
struct CAN_MSG_OBJ canRxMsg; 
uint8_t canTxData[CAN_TX_DATA_SIZE];
uint8_t canRxData[CAN_TX_DATA_SIZE];

void CAN_TXSample()
{
    canTxData[0] = 0x1;
    canTxData[1] = 0x2;
    canTxData[2] = 0x3;
    canTxData[3] = 0x4;
    canTxData[4] = 0x5;
    canTxData[5] = 0x6;
    canTxData[6] = 0x7;
    // CAN TX object
    canTxMsg.msgId = 0xF1;                                  //  CAN_MSG_ID;
    canTxMsg.field.idType = CAN_FRAME_STD;                  //  CAN_FRAME_STD;
    canTxMsg.field.frameType = CAN_FRAME_DATA;              //  CAN_FRAME_DATA;
    canTxMsg.field.dlc = DLC_7;
    canTxMsg.field.formatType = CAN_2_0_FORMAT;             //  CAN_FD_FORMAT, CAN_2_0_FORMAT = 0, CAN_FD_FORMAT       = 1;
    canTxMsg.field.brs = CAN_BRS_MODE;                      //  CAN_BRS_MODE;
    canTxMsg.data = canTxData;                              //  canTxData;
    
    CAN1_Transmit(TX_FIFO, &canTxMsg);
}

void CAN_FunctionSample()
{
    if (true == CAN1_Receive(&canRxMsg))
        {
            if (DLC_2 == canRxMsg.field.dlc) 
            {
                received = canRxMsg.data[1];
                if (received == 0x22)
                { 
                    CAN_TXSample();
                }
            }
        }
}