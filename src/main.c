/**
 * Nucleo-L152RE LED Blink Example
 *
 * This program blinks the onboard LED (LD2) connected to PA5.
 */

#include "stm32l1xx.h"

/* LED pin definition - LD2 is on PA5 */
#define LED_PIN     5
#define LED_PORT    GPIOA

/**
 * Simple delay function
 */
void delay(volatile uint32_t count) {
    while (count--) {
        __asm__("nop");
    }
}

/**
 * Initialize the LED GPIO pin
 */
void LED_Init(void) {
    /* Enable GPIOA clock */
    RCC->AHBENR |= RCC_AHBENR_GPIOAEN;

    /* Configure PA5 as output */
    LED_PORT->MODER &= ~(0x3U << (LED_PIN * 2));  /* Clear mode bits */
    LED_PORT->MODER |= (GPIO_MODE_OUTPUT << (LED_PIN * 2));  /* Set as output */

    /* Set output type to push-pull */
    LED_PORT->OTYPER &= ~(1U << LED_PIN);

    /* Set speed to low */
    LED_PORT->OSPEEDR &= ~(0x3U << (LED_PIN * 2));
    LED_PORT->OSPEEDR |= (GPIO_SPEED_LOW << (LED_PIN * 2));

    /* No pull-up/pull-down */
    LED_PORT->PUPDR &= ~(0x3U << (LED_PIN * 2));
}

/**
 * Turn LED on
 */
void LED_On(void) {
    LED_PORT->BSRR = (1U << LED_PIN);
}

/**
 * Turn LED off
 */
void LED_Off(void) {
    LED_PORT->BSRR = (1U << (LED_PIN + 16));
}

/**
 * Toggle LED
 */
void LED_Toggle(void) {
    LED_PORT->ODR ^= (1U << LED_PIN);
}

/**
 * System initialization (called from startup)
 */
void SystemInit(void) {
    /* Default system clock is MSI at 2.097 MHz */
    /* No additional configuration needed for basic LED blink */
}

/**
 * Main program
 */
int main(void) {
    /* Initialize LED */
    LED_Init();

    /* Infinite loop - blink LED */
    while (1) {
        LED_On();
        delay(200000);

        LED_Off();
        delay(200000);
    }

    return 0;
}
