//
// Created by RWN on 2026/7/13.
//

#include "key.h"
#include "stm32f0xx_hal.h"
#include <stdint.h>
#include "Action.h"
#include "TIM.h"
void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin)
{
    if (GPIO_Pin == GPIO_PIN_8)
    {
        if (HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_8) == GPIO_PIN_RESET)
        {
            uint32_t press_time = 0;
            while (HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_8) == GPIO_PIN_RESET && press_time < 100)
            {
                HAL_Delay(10);
                press_time++;
            }
            if (press_time >= 100)
            {
                    // 打开所有通道并保持
                    Action(ACTION_OPEN);
                while (HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_8) == GPIO_PIN_RESET)
                {
                    HAL_Delay(10); // 稍微延时，避免 CPU 极速空转
                }
                // 松手关闭所有通道
                Action(ACTION_CLOSE);
            }
            else
            {
                Brightness_UP();
                __HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_1, Brightness);//右上
                __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_1, Brightness);//右下
                __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_2, Brightness);//左下
                __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_3, Brightness);//中间
                __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_4, Brightness);//左上
                HAL_Delay(500);
                __HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_1, 0);//右上
                __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_1, 0);//右下
                __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_2, 0);//左下
                __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_3, 0);//中间
                __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_4, 0);//左上
            }
        }
    }
    else if (GPIO_Pin == GPIO_PIN_9)
    {
        if (HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_9) == GPIO_PIN_RESET)
        {
            Brightness_DOWN();
            __HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_1, Brightness);//右上
            __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_1, Brightness);//右下
            __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_2, Brightness);//左下
            __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_3, Brightness);//中间
            __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_4, Brightness);//左上
            HAL_Delay(500);
            __HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_1, 0);//右上
            __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_1, 0);//右下
            __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_2, 0);//左下
            __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_3, 0);//中间
            __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_4, 0);//左上
        }
    }
}