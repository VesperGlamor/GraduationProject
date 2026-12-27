#include "BSP_TB6612FNG.h"
#include "BSP_Usart_Redir.h"

TIM_HandleTypeDef *g_tim = NULL;
uint16_t g_speed = 400;

void BSP_TB6612_Init(TIM_HandleTypeDef *tim)
{
    g_tim = tim;
}

// pwm adr=999, ccr=pwm 预分频系数83
void BSP_TB6612_Set_Pwd(uint16_t pwm)
{
    if (g_tim == NULL)
        return;
    __HAL_TIM_SET_COMPARE(g_tim, TIM_CHANNEL_1, pwm);
}

void BSP_TB6612_Service()
{
    if (HAL_GPIO_ReadPin(GPIOD, GPIO_PIN_6) == GPIO_PIN_RESET)
    {
        printf("GPIO_PIN_6\n");
        HAL_Delay(20);
        if (HAL_GPIO_ReadPin(GPIOD, GPIO_PIN_6) == GPIO_PIN_RESET)
        {
            BSP_Lower_Speed();
        }
        while (HAL_GPIO_ReadPin(GPIOD, GPIO_PIN_6) == GPIO_PIN_RESET);
    }
    if (HAL_GPIO_ReadPin(GPIOD, GPIO_PIN_7) == GPIO_PIN_RESET)
    {
        printf("GPIO_PIN_7\n");
        HAL_Delay(20);
        if (HAL_GPIO_ReadPin(GPIOD, GPIO_PIN_7) == GPIO_PIN_RESET)
        {
            BSP_Uper_Speed();
        }
        while (HAL_GPIO_ReadPin(GPIOD, GPIO_PIN_7) == GPIO_PIN_RESET);
    }
}

void BSP_Lower_Speed()
{
    if (g_speed >= 200)
    {
        g_speed -= 200;
    }
    BSP_TB6612_Set_Pwd(g_speed);
}

void BSP_Uper_Speed()
{
    if (g_speed <= 800)
    {
        g_speed += 200;
    }
    BSP_TB6612_Set_Pwd(g_speed);
}