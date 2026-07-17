//
// Created by Echo-RWN on 2026/7/13.
//

#include "Action.h"
#include "tim.h"

#define Brightness_max 7
#define Brightness_min 0

volatile uint8_t Brightness = Brightness_max;
volatile ActionType action = ACTION_CLOSE;

void Action_Init(void)
{
    __HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_1, Brightness);
    __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_1, Brightness);
    __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_2, Brightness);
    __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_3, Brightness);
    __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_4, Brightness);
    HAL_TIM_PWM_Start(&htim2, TIM_CHANNEL_1);
    HAL_TIM_PWM_Start(&htim3, TIM_CHANNEL_1);
    HAL_TIM_PWM_Start(&htim3, TIM_CHANNEL_2);
    HAL_TIM_PWM_Start(&htim3, TIM_CHANNEL_3);
    HAL_TIM_PWM_Start(&htim3, TIM_CHANNEL_4);
}

void UP_Action(void)
{
    __HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_1, Brightness);//右上
    __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_1, 0);//右下
    __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_2, 0);//左下
    __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_3, 0);//中间
    __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_4, Brightness);//左上
}

void DOWN_Action(void)
{
    __HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_1, 0);//右上
    __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_1, Brightness);//右下
    __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_2, Brightness);//左下
    __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_3, 0);//中间
    __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_4, 0);//左上
}

void LEFT_Action(void)
{
    __HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_1, 0);//右上
    __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_1, 0);//右下
    __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_2, Brightness);//左下
    __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_3, 0);//中间
    __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_4, Brightness);//左上
}

void RIGHT_Action(void)
{
    __HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_1, Brightness);//右上
    __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_1, Brightness);//右下
    __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_2, 0);//左下
    __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_3, 0);//中间
    __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_4, 0);//左上
}

void FORWARD_Action(void)
{
    __HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_1, Brightness);//右上
    __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_1, 0);//右下
    __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_2, 0);//左下
    __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_3, Brightness);//中间
    __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_4, Brightness);//左上
}

void BACKWARD_Action(void)
{
    __HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_1, 0);//右上
    __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_1, Brightness);//右下
    __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_2, Brightness);//左下
    __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_3, Brightness);//中间
    __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_4, 0);//左上
}

void SPIN_LEFT_Action(void)
{
    __HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_1, 0);//右上
    __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_1, 0);//右下
    __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_2, Brightness);//左下
    __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_3, Brightness);//中间
    __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_4, Brightness);//左上
}

void SPIN_RIGHT_Action(void)
{
    __HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_1, Brightness);//右上
    __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_1, Brightness);//右下
    __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_2, 0);//左下
    __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_3, Brightness);//中间
    __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_4, 0);//左上
}

void STOP_Action(void)
{
    __HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_1, 0);//右上
    __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_1, 0);//右下
    __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_2, 0);//左下
    __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_3, Brightness);//中间
    __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_4, 0);//左上
}

void OPEN_Action(void)
{
    __HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_1, Brightness);//右上
    __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_1, Brightness);//右下
    __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_2, Brightness);//左下
    __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_3, Brightness);//中间
    __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_4, Brightness);//左上
}
void CLOSE_Action(void)
{
    __HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_1, 0);//右上
    __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_1, 0);//右下
    __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_2, 0);//左下
    __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_3, 0);//中间
    __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_4, 0);//左上
}

void Action(ActionType type)
{
    switch (type)
    {
        case ACTION_UP:
            UP_Action();
            break;
        case ACTION_DOWN:
            DOWN_Action();
            break;
        case ACTION_LEFT:
            LEFT_Action();
            break;
        case ACTION_RIGHT:
            RIGHT_Action();
            break;
        case ACTION_FORWARD:
            FORWARD_Action();
            break;
        case ACTION_BACKWARD:
            BACKWARD_Action();
            break;
        case ACTION_SPIN_LEFT:
            SPIN_LEFT_Action();
            break;
        case ACTION_SPIN_RIGHT:
            SPIN_RIGHT_Action();
            break;
        case ACTION_STOP:
            STOP_Action();
            break;
        case ACTION_OPEN:
            OPEN_Action();
            break;
        case ACTION_CLOSE:
            CLOSE_Action();
            break;
    }
}

void Brightness_UP(void)
{
    if (Brightness < Brightness_max )
    {
        Brightness++;
    }
}

void Brightness_DOWN(void)
{
    if (Brightness > Brightness_min)
    {
        Brightness--;
    }
}