//
// Created by Echo-RWN on 2026/7/13.
//
#include <stdint.h>  // 加上这一行，用来支持 uint8_t 类型

#ifndef RM_DRONE_DIRECTIONLIGHT_FW_ACTION_H
#define RM_DRONE_DIRECTIONLIGHT_FW_ACTION_H

typedef enum
{
    ACTION_UP,
    ACTION_DOWN,
    ACTION_LEFT,
    ACTION_RIGHT,
    ACTION_FORWARD,
    ACTION_BACKWARD,
    ACTION_SPIN_LEFT,
    ACTION_SPIN_RIGHT,
    ACTION_STOP,
    ACTION_OPEN,
    ACTION_CLOSE
} ActionType;

extern volatile ActionType action;

void Action_Init(void);

void UP_Action(void);
void DOWN_Action(void);
void LEFT_Action(void);
void RIGHT_Action(void);
void FORWARD_Action(void);
void BACKWARD_Action(void);
void SPIN_LEFT_Action(void);
void SPIN_RIGHT_Action(void);
void STOP_Action(void);
void CLOSE_Action(void);

extern void Action(ActionType type);
extern volatile uint8_t Brightness;
void Brightness_UP(void);
void Brightness_DOWN(void);
#endif //RM_DRONE_DIRECTIONLIGHT_FW_ACTION_H