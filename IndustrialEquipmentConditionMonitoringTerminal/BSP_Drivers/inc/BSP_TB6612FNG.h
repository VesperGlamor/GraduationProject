#ifndef __BSP_TB6612FNG_H
#define __BSP_TB6612FNG_H

#ifdef __cplusplus
extern "C"{
#endif
#include "stm32f4xx_hal.h"

extern TIM_HandleTypeDef* g_tim;
extern uint16_t g_speed;
void BSP_TB6612_Init(TIM_HandleTypeDef* tim);

void BSP_TB6612_Set_Pwd(uint16_t pwm);

void BSP_TB6612_Service();

void BSP_Lower_Speed();
void BSP_Uper_Speed();

#ifdef __cplusplus
}
#endif


#endif