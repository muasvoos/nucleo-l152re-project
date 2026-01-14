/**
 * STM32L1xx Register Definitions (Minimal)
 * For Nucleo-L152RE Development Board
 */

#ifndef STM32L1XX_H
#define STM32L1XX_H

#include <stdint.h>

/* Base addresses */
#define PERIPH_BASE       0x40000000UL
#define APB1PERIPH_BASE   PERIPH_BASE
#define APB2PERIPH_BASE   (PERIPH_BASE + 0x00010000UL)
#define AHBPERIPH_BASE    (PERIPH_BASE + 0x00020000UL)

/* GPIO base addresses */
#define GPIOA_BASE        (AHBPERIPH_BASE + 0x00000000UL)
#define GPIOB_BASE        (AHBPERIPH_BASE + 0x00000400UL)
#define GPIOC_BASE        (AHBPERIPH_BASE + 0x00000800UL)

/* RCC base address */
#define RCC_BASE          (AHBPERIPH_BASE + 0x00003800UL)

/**
 * GPIO Register Structure
 */
typedef struct {
    volatile uint32_t MODER;    /* Mode register */
    volatile uint32_t OTYPER;   /* Output type register */
    volatile uint32_t OSPEEDR;  /* Output speed register */
    volatile uint32_t PUPDR;    /* Pull-up/pull-down register */
    volatile uint32_t IDR;      /* Input data register */
    volatile uint32_t ODR;      /* Output data register */
    volatile uint32_t BSRR;     /* Bit set/reset register */
    volatile uint32_t LCKR;     /* Configuration lock register */
    volatile uint32_t AFR[2];   /* Alternate function registers */
} GPIO_TypeDef;

/**
 * RCC Register Structure
 */
typedef struct {
    volatile uint32_t CR;         /* Clock control register */
    volatile uint32_t ICSCR;      /* Internal clock sources calibration register */
    volatile uint32_t CFGR;       /* Clock configuration register */
    volatile uint32_t CIR;        /* Clock interrupt register */
    volatile uint32_t AHBRSTR;    /* AHB peripheral reset register */
    volatile uint32_t APB2RSTR;   /* APB2 peripheral reset register */
    volatile uint32_t APB1RSTR;   /* APB1 peripheral reset register */
    volatile uint32_t AHBENR;     /* AHB peripheral clock enable register */
    volatile uint32_t APB2ENR;    /* APB2 peripheral clock enable register */
    volatile uint32_t APB1ENR;    /* APB1 peripheral clock enable register */
    volatile uint32_t AHBLPENR;   /* AHB peripheral clock enable in low power mode */
    volatile uint32_t APB2LPENR;  /* APB2 peripheral clock enable in low power mode */
    volatile uint32_t APB1LPENR;  /* APB1 peripheral clock enable in low power mode */
    volatile uint32_t CSR;        /* Control/status register */
} RCC_TypeDef;

/* Peripheral declarations */
#define GPIOA   ((GPIO_TypeDef *) GPIOA_BASE)
#define GPIOB   ((GPIO_TypeDef *) GPIOB_BASE)
#define GPIOC   ((GPIO_TypeDef *) GPIOC_BASE)
#define RCC     ((RCC_TypeDef *) RCC_BASE)

/* RCC AHB Enable Register bits */
#define RCC_AHBENR_GPIOAEN    (1U << 0)
#define RCC_AHBENR_GPIOBEN    (1U << 1)
#define RCC_AHBENR_GPIOCEN    (1U << 2)

/* GPIO Mode definitions */
#define GPIO_MODE_INPUT       0x00U
#define GPIO_MODE_OUTPUT      0x01U
#define GPIO_MODE_AF          0x02U
#define GPIO_MODE_ANALOG      0x03U

/* GPIO Output Type definitions */
#define GPIO_OTYPE_PP         0x00U  /* Push-pull */
#define GPIO_OTYPE_OD         0x01U  /* Open-drain */

/* GPIO Speed definitions */
#define GPIO_SPEED_LOW        0x00U
#define GPIO_SPEED_MEDIUM     0x01U
#define GPIO_SPEED_HIGH       0x02U
#define GPIO_SPEED_VERY_HIGH  0x03U

/* GPIO Pull-up/Pull-down definitions */
#define GPIO_PUPD_NONE        0x00U
#define GPIO_PUPD_UP          0x01U
#define GPIO_PUPD_DOWN        0x02U

#endif /* STM32L1XX_H */
