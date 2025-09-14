#include "stm32f10x.h"

void EXTI0_IRQHandler(void) {
    if (EXTI_GetITStatus(EXTI_Line0) != RESET) {
        GPIOC->ODR ^= GPIO_Pin_13;   // Toggle LED PC13
        EXTI_ClearITPendingBit(EXTI_Line0);
    }
}

void TIM2_IRQHandler(void) {
    if (TIM_GetITStatus(TIM2, TIM_IT_Update) != RESET) {
        TIM_ClearITPendingBit(TIM2, TIM_IT_Update);
        GPIOA->ODR ^= GPIO_Pin_5;    // Toggle LED PA5
    }
}

int main(void) {
    // --- Clock ---
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA | RCC_APB2Periph_GPIOC |
                           RCC_APB2Periph_AFIO, ENABLE);
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM2, ENABLE);

    GPIO_InitTypeDef g;

    // --- PA0: input pull-up (button) ---
    g.GPIO_Pin = GPIO_Pin_0;
    g.GPIO_Mode = GPIO_Mode_IPU;   // input pull-up
    GPIO_Init(GPIOA, &g);

    // --- PA5: output push-pull ---
    g.GPIO_Pin = GPIO_Pin_5;
    g.GPIO_Mode = GPIO_Mode_Out_PP;
    g.GPIO_Speed = GPIO_Speed_2MHz;
    GPIO_Init(GPIOA, &g);

    // --- PC13: output push-pull (LED) ---
    g.GPIO_Pin = GPIO_Pin_13;
    g.GPIO_Mode = GPIO_Mode_Out_PP;
    g.GPIO_Speed = GPIO_Speed_2MHz;
    GPIO_Init(GPIOC, &g);
    GPIO_SetBits(GPIOC, GPIO_Pin_13);   // LED off (active low)

    // --- EXTI0 (PA0) ---
    GPIO_EXTILineConfig(GPIO_PortSourceGPIOA, GPIO_PinSource0);
    EXTI_InitTypeDef e;
    e.EXTI_Line = EXTI_Line0;
    e.EXTI_Mode = EXTI_Mode_Interrupt;
    e.EXTI_Trigger = EXTI_Trigger_Falling;  // nhan nut xuong GND
    e.EXTI_LineCmd = ENABLE;
    EXTI_Init(&e);
    NVIC_EnableIRQ(EXTI0_IRQn);

    // --- TIM2 (0.5s toggle PA5) ---
    TIM_TimeBaseInitTypeDef t;
    t.TIM_Prescaler = 7200 - 1;    // 72MHz / 7200 = 10kHz
    t.TIM_CounterMode = TIM_CounterMode_Up;
    t.TIM_Period = 5000 - 1;       // 10kHz / 5000 = 2Hz (0.5s)
    t.TIM_ClockDivision = TIM_CKD_DIV1;
    t.TIM_RepetitionCounter = 0;
    TIM_TimeBaseInit(TIM2, &t);
    TIM_ITConfig(TIM2, TIM_IT_Update, ENABLE);
    TIM_Cmd(TIM2, ENABLE);
    NVIC_EnableIRQ(TIM2_IRQn);

    while(1) {

    }
}