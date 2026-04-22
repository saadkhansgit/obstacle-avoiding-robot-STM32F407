#include "ultrasonic.h"
#include "timer.h"
#include "stm32f407xx.h"

uint32_t HCSR04_Read(void)
{
    uint32_t timeout = 30000;

    /* Ensure trigger is low */
    GPIOA->ODR &= ~(1 << 8);
    delay_ms(2);

    /* Send 10 microsecond trigger pulse */
    GPIOA->ODR |= (1 << 8);
    TIM2->CNT = 0;
    while (TIM2->CNT < 15);   // 10 µs
    GPIOA->ODR &= ~(1 << 8);

    /* Wait for echo HIGH */
    while (!(GPIOA->IDR & (1 << 9)))
    {
        if (--timeout == 0)
            return 0;
    }

    /* Measure echo HIGH time */
    TIM2->CNT = 0;
    timeout = 30000;

    while (GPIOA->IDR & (1 << 9))
    {
        if (--timeout == 0)
            return 0;
    }

    /* Distance in cm */
    return (TIM2->CNT*0.00327);
}


