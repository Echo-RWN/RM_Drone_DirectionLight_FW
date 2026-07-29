//
// Created by Echo-RWN on 2026/7/12.
//

#include "can_driver.h"
#include "can.h"
#include "main.h"
#include "stm32f0xx_hal_can.h"
#include "Action.h"
#include "TIM.h"
CAN_FilterTypeDef sFilterConfig;

#define Light_Can_ID 0x120
#define CAN_STD_ID_HIGH(id)   ((id) << 5)
CAN_RxHeaderTypeDef can_rx_header;
uint8_t can_rx_data[8];
extern CAN_HandleTypeDef hcan;

//初始化函数
void Can_Driver_Init(void)
{
    sFilterConfig.FilterBank = 0;                                // 使用过滤器组 0（F0共14个过滤器组，范围0~13）
    sFilterConfig.FilterMode = CAN_FILTERMODE_IDMASK;            // 标识符掩码模式
    sFilterConfig.FilterScale = CAN_FILTERSCALE_32BIT;           // 过滤器位宽为 32 位
    sFilterConfig.FilterIdHigh = CAN_STD_ID_HIGH(Light_Can_ID);  // 目标 ID 高 16 位
    sFilterConfig.FilterIdLow = 0x0000;                          // 目标 ID 低 16 位
    sFilterConfig.FilterMaskIdHigh = CAN_STD_ID_HIGH(0x7FF);     // 过滤器掩码高 16 位（0代表放行当前位ID，1代表严格匹配）
    sFilterConfig.FilterMaskIdLow = 0x0000;                      // 过滤器掩码低 16 位（全0）
    sFilterConfig.FilterFIFOAssignment = CAN_FILTER_FIFO0;       // 匹配到的报文放入接收 FIFO 0
    sFilterConfig.FilterActivation = CAN_FILTER_ENABLE;          // 使能该过滤器
    sFilterConfig.SlaveStartFilterBank = 14;                     // 共28个过滤器，将前14个分给can1

    //调用配置函数并进行失败处理
    if (HAL_CAN_ConfigFilter(&hcan, &sFilterConfig) != HAL_OK)
    {
        Error_Handler();
    }

    //开启can的接收中断
    HAL_CAN_ActivateNotification(&hcan, CAN_IT_RX_FIFO0_MSG_PENDING);
    //启动can外设
    HAL_CAN_Start(&hcan);

}

//中断回调函数
void HAL_CAN_RxFifo0MsgPendingCallback(CAN_HandleTypeDef * hcan)
{
    if (hcan->Instance == CAN)
    {
        HAL_CAN_GetRxMessage(hcan,CAN_RX_FIFO0,&can_rx_header,can_rx_data);
        if (can_rx_header.StdId == 0x120)
        {
            if (can_rx_header.DLC >= 1)
            {
                if (can_rx_data[0] <= 10)
                {
                    action = (ActionType)can_rx_data[0];
                }
                else
                {
                    action = ACTION_CLOSE;
                }
            }
        }
    }
}