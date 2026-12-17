
#include "stm32f091xc.h"
#include "stdbool.h"
#include "buttons.h"

// Knoppen als input initialiseren.
void InitButtons(void)
{
    // Clocks inschakelen.
    RCC->AHBENR |= RCC_AHBENR_GPIOAEN;
    RCC->AHBENR |= RCC_AHBENR_GPIOBEN;
    RCC->AHBENR |= RCC_AHBENR_GPIOCEN;

    // Alle knoppen als input instellen.
    GPIOA->MODER &= ~GPIO_MODER_MODER1;
    GPIOA->MODER &= ~GPIO_MODER_MODER4;
    GPIOB->MODER &= ~GPIO_MODER_MODER0;
    GPIOC->MODER &= ~GPIO_MODER_MODER1;
    GPIOC->MODER &= ~GPIO_MODER_MODER13;

    // Pull-ups inschakelen.
    GPIOA->PUPDR |= GPIO_PUPDR_PUPDR1_0;
    GPIOA->PUPDR |= GPIO_PUPDR_PUPDR4_0;
    GPIOB->PUPDR |= GPIO_PUPDR_PUPDR0_0;
    GPIOC->PUPDR |= GPIO_PUPDR_PUPDR1_0;
}

bool SW1Active(void)
{
    return (GPIOA->IDR & GPIO_IDR_1) == 0;
}

bool SW2Active(void)
{
    return (GPIOA->IDR & GPIO_IDR_4) == 0;
}

bool SW3Active(void)
{
    return (GPIOB->IDR & GPIO_IDR_0) == 0;
}

bool SW4Active(void)
{
    return (GPIOC->IDR & GPIO_IDR_1) == 0;
}

bool UserButtonActive(void)
{
    return (GPIOC->IDR & GPIO_IDR_13) == 0;
}
